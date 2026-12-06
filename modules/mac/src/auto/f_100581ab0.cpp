#include "Civ5App.h"
#include "CvDLLUtility.h"

// src: EXE 0x100581ab0
CvDLLInterfaceIFaceBase* CvDLLUtility::getInterfaceIFace()
{
    return gCiv5App->interface();
}
