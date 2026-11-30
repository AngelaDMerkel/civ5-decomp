// c5d-cflags: +/Oy-
// src: GUESS (confidence: high) [0x0041a160]
struct TreeNode_0041a160 {
    TreeNode_0041a160* _Left;
    TreeNode_0041a160* _Parent;
    TreeNode_0041a160* _Right;
    unsigned char _Pad[0x39];
    bool _Isnil;

    void _Rrotate(TreeNode_0041a160** _Myhead_ptr);
};

// src: LIB (confidence: high) [0x0041a160]
void TreeNode_0041a160::_Rrotate(TreeNode_0041a160** _Myhead_ptr) {
    TreeNode_0041a160* _Pnode = this->_Left;
    this->_Left = _Pnode->_Right;
    if (!_Pnode->_Right->_Isnil) {
        _Pnode->_Right->_Parent = this;
    }
    _Pnode->_Parent = this->_Parent;
    if (this == _Myhead_ptr[1]->_Parent) {
        _Myhead_ptr[1]->_Parent = _Pnode;
    } else if (this == this->_Parent->_Right) {
        this->_Parent->_Right = _Pnode;
    } else {
        this->_Parent->_Left = _Pnode;
    }
    _Pnode->_Right = this;
    this->_Parent = _Pnode;
}
