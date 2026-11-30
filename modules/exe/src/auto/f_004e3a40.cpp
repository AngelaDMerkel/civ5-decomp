// src: GUESS (confidence: high) [0x004e3a40]
struct TreeNode_004e3a40 {
    TreeNode_004e3a40* _Left;
    TreeNode_004e3a40* _Parent;
    TreeNode_004e3a40* _Right;
    unsigned char _Pad[0x09];
    bool _Isnil;
};

// src: GUESS (confidence: high) [0x004e3a40]
struct Tree_004e3a40 {
    void* _Pad[4];
    TreeNode_004e3a40* _Myhead;

    void _Rrotate(TreeNode_004e3a40* _Wherenode);
};

// src: LIB (confidence: high) [0x004e3a40]
void Tree_004e3a40::_Rrotate(TreeNode_004e3a40* _Wherenode) {
    TreeNode_004e3a40* _Pnode = _Wherenode->_Left;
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
