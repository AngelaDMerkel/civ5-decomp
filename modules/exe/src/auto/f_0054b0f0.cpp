struct PathRecord_0054b0f0;

// src: GUESS (confidence: low)
struct PathNode_0054b0f0
{
    int m_00;
    // src: GUESS (confidence: low)
    int m_visited;                   // +0x04
    // src: GUESS (confidence: low)
    PathRecord_0054b0f0* m_leftPath;  // +0x08
    // src: GUESS (confidence: low)
    PathRecord_0054b0f0* m_rightPath; // +0x0c
    int m_10;
    int m_14;
    // src: GUESS (confidence: low)
    PathNode_0054b0f0* m_left;       // +0x18
    // src: GUESS (confidence: low)
    PathNode_0054b0f0* m_right;      // +0x1c
};

// src: GUESS (confidence: low)
struct PathRecord_0054b0f0
{
    char m_pad0[0x10];
    // src: GUESS (confidence: low)
    int m_length;                    // +0x10
    // src: GUESS (confidence: low)
    PathNode_0054b0f0** m_nodes;     // +0x14
};

// Depth-first search from node to target; on the way back records each node of the
// path and unlinks the edge it used.
// src: GUESS (confidence: low)
bool __cdecl FindPath_0054b0f0(PathNode_0054b0f0* target, PathNode_0054b0f0* node, PathRecord_0054b0f0* path,
                               PathNode_0054b0f0** out)
{
    if (target == node)
    {
        path->m_length = out - path->m_nodes;
        return true;
    }
    if (node->m_visited != 0)
        return false;
    bool found = false;
    node->m_visited = 1;
    if (node->m_left != 0 && FindPath_0054b0f0(target, node->m_left, path, out + 1))
    {
        *out = node;
        node->m_leftPath = path;
        found = true;
        node->m_left = 0;
    }
    else if (node->m_right != 0 && FindPath_0054b0f0(target, node->m_right, path, out + 1))
    {
        *out = node;
        node->m_right = 0;
        node->m_rightPath = path;
        found = true;
    }
    node->m_visited = 0;
    return found;
}
