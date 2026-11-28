"""EH funclet mapping (tools/eh.py) on a small hand-assembled image: no game needed."""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import eh  # noqa: E402

PARENT, STUB, FUNCINFO = 0x401000, 0x500000, 0x600000
UNWIND, TRY, HANDLERS, TYPE = 0x600100, 0x600200, 0x600300, 0x600400
DTOR_FUNCLET, CATCH_FUNCLET, THROW_FUNCLET = 0x500100, 0x500200, 0x500300
IAT_HANDLER, IAT_THROW = 0x700000, 0x700004
IMPORT_STUB, THROW_STUB = 0x500400, 0x500410


def u32(v):
    return struct.pack("<I", v & 0xFFFFFFFF)


def rel(src_next, target):
    return u32(target - src_next)


class FakeImage:
    """read() over a few byte blocks, like binfmt.PEImage."""

    def __init__(self, blocks, imports):
        self.blocks = blocks
        self._imports = imports

    def read(self, va, n):
        for base, data in self.blocks.items():
            if base <= va and va + n <= base + len(data):
                return data[va - base:va - base + n]
        raise ValueError(f"0x{va:x}+{n} unreadable")

    def imports(self):
        return self._imports


def image(prologue="push_first"):
    if prologue == "push_first":    # push -1 / push stub / mov eax, fs:[0] / push eax / mov fs:[0], esp
        parent = (b"\x6a\xff" + b"\x68" + u32(STUB) + b"\x64\xa1\x00\x00\x00\x00" + b"\x50"
                  + b"\x64\x89\x25\x00\x00\x00\x00")
    else:                           # mov eax, fs:[0] / push -1 / push stub / push eax / mov fs:[0], esp
        parent = (b"\x64\xa1\x00\x00\x00\x00" + b"\x6a\xff" + b"\x68" + u32(STUB) + b"\x50"
                  + b"\x64\x89\x25\x00\x00\x00\x00")
    parent += b"\xc3" + b"\xcc" * 40

    stub = b"\xb8" + u32(FUNCINFO) + b"\xe9" + rel(STUB + 10, IMPORT_STUB)
    funclets = bytearray(b"\xcc" * 0x500)
    funclets[0:len(stub)] = stub
    dtor = b"\x8d\x4d\xf0" + b"\xe9" + rel(DTOR_FUNCLET + 8, 0x401200)   # lea ecx,[ebp-0x10] / jmp dtor
    funclets[0x100:0x100 + len(dtor)] = dtor
    catch = b"\xb8" + u32(PARENT + 0x10) + b"\xc3"                       # mov eax, continuation / ret
    funclets[0x200:0x200 + len(catch)] = catch
    throw = (b"\x6a\x00\x6a\x00" + b"\xe8" + rel(THROW_FUNCLET + 9, THROW_STUB)   # push 0 / push 0 / call _CxxThrowException
             + b"\x8b\x45\xf0")                                             # code that follows, not this funclet's
    funclets[0x300:0x300 + len(throw)] = throw
    funclets[0x400:0x406] = b"\xff\x25" + u32(IAT_HANDLER)
    funclets[0x410:0x416] = b"\xff\x25" + u32(IAT_THROW)

    data = bytearray(0x500)
    data[0:36] = (u32(0x19930522) + u32(3) + u32(UNWIND) + u32(1) + u32(TRY)
                  + u32(0) + u32(0) + u32(0) + u32(1))
    data[0x100:0x118] = (u32(-1) + u32(DTOR_FUNCLET) + u32(0) + u32(0) + u32(0) + u32(THROW_FUNCLET))
    data[0x200:0x214] = u32(1) + u32(1) + u32(2) + u32(1) + u32(HANDLERS)
    data[0x300:0x310] = u32(8) + u32(TYPE) + u32(-0x18) + u32(CATCH_FUNCLET)
    data[0x408:0x408 + 20] = b".?AVexception@std@@\0"
    return FakeImage({PARENT: bytes(parent), STUB: bytes(funclets), FUNCINFO: bytes(data)},
                     {IAT_HANDLER: "msvcr90.dll!__CxxFrameHandler3",
                      IAT_THROW: "msvcr90.dll!_CxxThrowException"})


def test_stub_ref_both_prologue_orders():
    for order in ("push_first", "fs_first"):
        img = image(order)
        assert eh.stub_ref(img.read(PARENT, 32)) == STUB


def test_stub_ref_ignores_plain_pushes():
    code = b"\x68" + u32(STUB) + b"\xe8" + u32(0) + b"\xc3"     # push imm / call: no frame registration
    assert eh.stub_ref(code) is None


def test_parse_stub_and_funcinfo():
    img = image()
    assert eh.parse_stub(img.read, STUB) == (FUNCINFO, 10)
    shape, uses = eh.parse_funcinfo(img.read, FUNCINFO)
    assert shape["magic"] == "0x19930522"
    assert shape["states"] == [[-1, True], [0, False], [0, True]]
    assert shape["tries"] == [[1, 1, 2, [[8, ".?AVexception@std@@", -0x18]]]]
    assert shape["flags"] == 1
    assert uses == [("unwind 0", DTOR_FUNCLET), ("unwind 2", THROW_FUNCLET), ("catch 0.0", CATCH_FUNCLET)]


def test_gs_stub():
    """A /GS stub checks the cookie before loading FuncInfo."""
    img = image()
    gs = (b"\x8b\x54\x24\x08" + b"\x8d\x42\x0c" + b"\x8b\x4a\xec" + b"\x33\xc8"
          + b"\xe8" + u32(0) + b"\xb8" + u32(FUNCINFO) + b"\xe9" + u32(0))
    img.blocks[0x800000] = gs + b"\xcc" * 64
    assert eh.parse_stub(img.read, 0x800000) == (FUNCINFO, len(gs))


def test_code_lengths():
    img = image()
    imports = img.imports()
    assert eh.code_length(img.read, imports, DTOR_FUNCLET) == 8
    assert eh.code_length(img.read, imports, CATCH_FUNCLET) == 6
    # ends at the call to _CxxThrowException, not at the code after it
    assert eh.code_length(img.read, imports, THROW_FUNCLET) == 9


def test_parent_model():
    img = image()
    m = eh.parent_model(img.read, img.imports(), PARENT, img.read(PARENT, 32))
    assert m["stub"] == STUB and m["funcinfo"] == FUNCINFO
    assert m["code"] == {STUB: 10, DTOR_FUNCLET: 8, CATCH_FUNCLET: 6, THROW_FUNCLET: 9}
    assert eh.funclet_owners({PARENT: m, PARENT + 0x100: m})[STUB] == [PARENT, PARENT + 0x100]


def test_no_handler():
    img = image()
    assert eh.parent_model(img.read, img.imports(), PARENT, b"\x8b\xc1\xc3") is None


def test_shape_diff():
    img = image()
    shape, _ = eh.parse_funcinfo(img.read, FUNCINFO)
    assert eh._shape_diff(shape, shape) is None
    other = dict(shape, states=shape["states"][:2])
    assert eh._shape_diff(shape, other) == "states: ours 2, original 3"
    other = dict(shape, states=[[-1, True], [-1, False], [0, True]])
    assert eh._shape_diff(shape, other).startswith("state 1: ours unwinds to -1")
    other = dict(shape, tries=[[1, 1, 2, [[8, ".?AVbad_alloc@std@@", -0x18]]]])
    assert "catch 0.0" in eh._shape_diff(shape, other)


def test_check_reports_missing_handler():
    img = image()
    m = eh.parent_model(img.read, img.imports(), PARENT, img.read(PARENT, 32))
    assert eh.check(None, None, None, None, {}, None, False) == []
    assert eh.check(m, None, None, None, {}, None, False)[0]["state"] == "BAD"
    assert eh.check(None, m, None, None, {}, None, False)[0]["state"] == "BAD"


def test_merge_status():
    ok = [{"state": "ok"}]
    bad = [{"state": "ok"}, {"state": "BAD"}]
    unknown = [{"state": "?"}]
    assert eh.merge_status("MATCH", ok, False) == "MATCH"
    assert eh.merge_status("MATCH", bad, False) == "DIFF"
    assert eh.merge_status("MATCH", unknown, False) == "MATCH?"
    assert eh.merge_status("MATCH", unknown, True) == "UNVERIFIED"
    assert eh.merge_status("DIFF", ok, False) == "DIFF"
    assert eh.merge_status("MATCH", [], True) == "MATCH"


def test_stub_refs():
    assert eh.stub_refs(None, {"stub": 1}) == {}
    assert eh.stub_refs({"stub": 2}, {"stub": 1}) == {1: ("EH handler stub", 2)}
