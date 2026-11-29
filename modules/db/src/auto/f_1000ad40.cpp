// c5d-cflags: -/GL

// src: GUESS (confidence: low)
struct TreeNode_1000aa30 {
    // src: GUESS (confidence: low)
    char m_pad0[0x18];
    // src: GUESS (confidence: low)
    TreeNode_1000aa30* m_firstChild;
    // src: GUESS (confidence: low)
    char m_pad1[0x10];
    // src: GUESS (confidence: low)
    TreeNode_1000aa30* m_nextSibling;
};

// src: GUESS 0x1000aa30 (confidence: high)
int CountDescendants_1000aa30(const TreeNode_1000aa30* node, int depth);

// src: GUESS (confidence: low)
class Tree_1000ad40 {
public:
    // src: GUESS 0x1000ad40 (confidence: medium)
    int CountNodes(int depth) const;

private:
    // src: GUESS (confidence: low)
    int m_field00;
    // src: GUESS (confidence: low)
    TreeNode_1000aa30* m_root;  // +4
};

int Tree_1000ad40::CountNodes(int depth) const {
    if (m_root) {
        return CountDescendants_1000aa30(m_root, depth);
    }
    return -1;
}
