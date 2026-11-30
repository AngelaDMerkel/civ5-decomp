// Clears the "active" flag of an entry in each of two 1024-slot handle tables.

// src: GUESS (confidence: low) [0x00c11b98]
extern int g_handlesA_00c11b98[0x400];
// src: GUESS (confidence: low) [0x00c12b98]
extern int g_handlesB_00c12b98[0x400];
// src: GUESS (confidence: low) [0x00c15b98]
extern unsigned char g_activeA_00c15b98[0x400];
// src: GUESS (confidence: low) [0x00c15f98]
extern unsigned char g_activeB_00c15f98[0x400];

// src: GUESS (confidence: low) [0x00536380]
void __fastcall Deactivate_00536380(int handleA, int handleB)
{
    if (handleA != 0)
    {
        for (int i = 0; i < 0x400; ++i)
        {
            if (g_handlesA_00c11b98[i] == handleA)
            {
                g_activeA_00c15b98[i] = 0;
                break;
            }
        }
    }
    if (handleB != 0)
    {
        for (int i = 0; i < 0x400; ++i)
        {
            if (g_handlesB_00c12b98[i] == handleB)
            {
                g_activeB_00c15f98[i] = 0;
                break;
            }
        }
    }
}
