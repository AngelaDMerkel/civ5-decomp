// src: GUESS (confidence: high) [0x00493320]
struct TreeNode_00493320 {
    TreeNode_00493320* _Left;
    TreeNode_00493320* _Parent;
    TreeNode_00493320* _Right;
    unsigned char _Pad[0x0d];
    bool _Isnil;
};

// src: GUESS (confidence: high) [0x00493320]
struct Tree_00493320 {
    void* _Pad[4];
    TreeNode_00493320* _Myhead;

    void _Rrotate(TreeNode_00493320* _Wherenode);
};

// src: LIB (confidence: high) [0x00493320]
void Tree_00493320::_Rrotate(TreeNode_00493320* _Wherenode) {
    TreeNode_00493320* _Pnode = _Wherenode->_Left;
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
