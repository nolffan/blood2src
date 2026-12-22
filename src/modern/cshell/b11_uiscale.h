// ----------------------------------------------------------------------- //
//
// MODULE  : b11_uiscale.h
//
// PURPOSE : B-11 (docs/MODERN.md): the HUD and the menus of Blood II
//           scaled to the screen. The code is shogosrc's (M-22,
//           src/engine/client/m22_uiscale.h, compiled into the client
//           shell, not into the engine). This file is Blood II's part.
//
//           At start-up the client shell puts wrappers into the 2D
//           functions of the ClientDE table (M22_Install). In a "space"
//           (CM22Space, a scope) the screen surface has the size of the
//           space (480 lines high with the automatic value), and each
//           draw onto the screen is scaled up to the real screen.
//
//           The spaces in Blood II:
//
//           M22_SPACE_HUD   ("HUDScale")  in play: the status bar
//                           (CNewStatusBar), the comm link
//                           (CCommLink), the messages and the chat line
//                           (CMessageMgr), the frag counts (CFragInfo)
//                           and the crosshair.
//           M22_SPACE_MENU  ("MenuScale") the menus (CMainMenus: the
//                           640x480 work surface and the version text),
//                           the message box of the client shell, the
//                           loading and Chapter screens, and the
//                           loading picture of the multiplayer start.
//
//           0 (the default) is automatic: the height of the screen / 480.
//           1 is the retail size. Another value is the factor. The
//           factor is never less than 1, and the space is never smaller
//           than 640x480.
//
//           BloodClientShell.cpp defines M22_UISCALE_IMPLEMENTATION
//           before it includes this file, and so holds the code. The
//           other files include it for the declarations.
//
//           Modern build only (BLOOD2SRC_MODERN).
//
// ----------------------------------------------------------------------- //

#ifndef __B11_UISCALE_H__
#define __B11_UISCALE_H__

#include "..\..\engine\client\m22_uiscale.h"

#endif // __B11_UISCALE_H__
