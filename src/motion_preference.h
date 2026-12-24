#ifndef SDIO_MOTION_PREFERENCE_H
#define SDIO_MOTION_PREFERENCE_H
#ifdef Q_OS_WIN
#include <windows.h>
#endif
namespace MotionPreference {
inline bool resolve(bool remoteSession,bool windowsAnimates){return remoteSession || !windowsAnimates;}
inline bool systemReduced(){
#ifdef Q_OS_WIN
    // 0x1042 is SPI_GETCLIENTAREAANIMATION. XP does not know it: the call fails and motion stays on.
    BOOL animates=TRUE;if(!SystemParametersInfoW(0x1042,0,&animates,0))animates=TRUE;
    return resolve(GetSystemMetrics(SM_REMOTESESSION)!=0,animates!=FALSE);
#else
    return false;
#endif
}
}
#endif
