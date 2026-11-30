// src: GUESS (confidence: high) [0x005650d0]
struct TreeNode_005650d0 {
    TreeNode_005650d0* _Left;
    TreeNode_005650d0* _Parent;
    TreeNode_005650d0* _Right;
    unsigned char _Pad[0x45];
    bool _Isnil;
};

// src: GUESS (confidence: high) [0x005650d0]
struct Tree_005650d0 {
    void* _Pad;
    TreeNode_005650d0* _Myhead;

    void _Rrotate(TreeNode_005650d0* _Wherenode);
};

// src: LIB (confidence: high) [0x005650d0]
void Tree_005650d0::_Rrotate(TreeNode_005650d0* _Wherenode) {
    TreeNode_005650d0* _Pnode = _Wherenode->_Left;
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
