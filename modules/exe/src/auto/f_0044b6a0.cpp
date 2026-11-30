// src: GUESS (confidence: high) [0x0044b6a0]
struct TreeNode_0044b6a0 {
    TreeNode_0044b6a0* _Left;
    TreeNode_0044b6a0* _Parent;
    TreeNode_0044b6a0* _Right;
    unsigned char _Pad[0x1d];
    bool _Isnil;

    void _Lrotate(TreeNode_0044b6a0** _Myhead_ptr);
};

// src: LIB (confidence: high) [0x0044b6a0]
void TreeNode_0044b6a0::_Lrotate(TreeNode_0044b6a0** _Myhead_ptr) {
    TreeNode_0044b6a0* _Pnode = this->_Right;
    this->_Right = _Pnode->_Left;
    if (!_Pnode->_Left->_Isnil) {
        _Pnode->_Left->_Parent = this;
    }
    _Pnode->_Parent = this->_Parent;
    if (this == _Myhead_ptr[1]->_Parent) {
        _Myhead_ptr[1]->_Parent = _Pnode;
    } else if (this == this->_Parent->_Left) {
        this->_Parent->_Left = _Pnode;
    } else {
        this->_Parent->_Right = _Pnode;
    }
    _Pnode->_Left = this;
    this->_Parent = _Pnode;
}
