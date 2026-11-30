// c5d-cflags: -/GL
#include <windows.h>
#include <commdlg.h>
#include <string.h>

// src: GUESS (confidence: low)
class FileBrowser_004bb760
{
public:
    // src: GUESS (confidence: low) [0x004bb760]
    bool BrowseForFile(char* pszPath);

    char m_pad00[0x18];
    const char* m_pszInitialDir;
};

bool FileBrowser_004bb760::BrowseForFile(char* pszPath)
{
    OPENFILENAMEA ofn;
    memset(&ofn, 0, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.Flags = OFN_DONTADDTORECENT | OFN_LONGNAMES | OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    ofn.lpstrFile = pszPath;
    ofn.nMaxFile = 1000;
    ofn.lpstrInitialDir = m_pszInitialDir;
    return GetOpenFileNameA(&ofn) != 0;
}
