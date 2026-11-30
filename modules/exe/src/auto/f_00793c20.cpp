// src: GUESS (confidence: high) [0x00793c20]
struct TreeNode_00793c20 {
    TreeNode_00793c20* _Left;
    TreeNode_00793c20* _Parent;
    TreeNode_00793c20* _Right;
    unsigned char _Pad[0x11];
    bool _Isnil;
};

// src: GUESS (confidence: high) [0x00793c20]
struct Tree_00793c20 {
    void* _Pad;
    TreeNode_00793c20* _Myhead;

    void _Rrotate(TreeNode_00793c20* _Wherenode);
};

// src: LIB (confidence: high) [0x00793c20]
void Tree_00793c20::_Rrotate(TreeNode_00793c20* _Wherenode) {
    TreeNode_00793c20* _Pnode = _Wherenode->_Left;
    _Wherenode->_Left = _Pnode->_Right;
    if (!_Pnode->_Right->_Isnil) {
        _Pnode->_Right->_Parent = _Wherenode;
    }
    _Pnode->_Parent = _Wherenode->_Parent;
    if (_Wherenode == _Myhead->_Parent) {
        _Myhead->_Parent = _Pnode;
    } else if (_Wherenode == _Wherenode->_Parent->_Right) {
        _Wherenode->_Parent->_Right = _Pnode;
    } else {
        _Wherenode->_Parent->_Left = _Pnode;
    }
    _Pnode->_Right = _Wherenode;
    _Wherenode->_Parent = _Pnode;
}
