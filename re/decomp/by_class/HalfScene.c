// ==== .__ct__9HalfSceneFv @ 10004c60 ====

int * .debug::___ct__9HalfSceneFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__11SpriteSceneFv();
  *param_1 = (int)(ppuVar1 + -0xe12);
  *(undefined2 *)(param_1 + 1) = 0x85;
  param_1[0xb] = 0;
  *(undefined1 *)(param_1 + 8) = 1;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  *(undefined1 *)(param_1 + 0x17) = 0;
  *(undefined1 *)((int)param_1 + 0x5d) = 0;
  *(undefined1 *)((int)param_1 + 0x5e) = 0;
  *(undefined1 *)((int)param_1 + 0x5f) = 1;
  .glue::SetPt(param_1 + 0x19,0,0);
  .glue::SetRect(param_1 + 0x15,0,0,0,0);
  *(undefined1 *)(param_1 + 0x18) = 0;
  *(undefined1 *)((int)param_1 + 0x62) = 0;
  *(undefined1 *)((int)param_1 + 0x61) = 0;
  *(undefined1 *)((int)param_1 + 99) = 0;
  *(undefined2 *)(param_1 + 0x1a) = 3;
  *(undefined2 *)((int)param_1 + 0x6a) = 0;
  return param_1;
}


// ==== .__dt__9HalfSceneFv @ 10004d50 ====

undefined4 * .debug::___dt__9HalfSceneFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aeb88;
    ___dt__11SpriteSceneFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .UseWindow__9HalfSceneFP6Windowss @ 10004de0 ====

void .debug::_UseWindow__9HalfSceneFP6Windowss
               (int param_1,undefined4 param_2,short param_3,short param_4)

{
  ulonglong uVar1;
  short local_20;
  short local_1e;
  short local_1c;
  
  *(undefined4 *)(param_1 + 0x10) = param_2;
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200();
  if (*(int *)(param_1 + 0x10) != 0) {
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
    FUN_100a3200();
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x10),&local_20);
    .glue::OffsetRect(&local_20,-local_1e,-local_20);
    local_1c = local_20 + param_4;
    if (*(char *)(param_1 + 0x5f) != '\0') {
      uVar1 = FUN_1009c350(0x96);
      if (uVar1 != 0) {
        ___ct__8OffWorldFv();
      }
      *(int *)(param_1 + 0x1c) = (int)uVar1;
      if ((uVar1 & 0xffffffff) != 0) {
        _IOffScreen__9OffScreenFP4Rect(uVar1,&local_20);
      }
      local_1c = local_1c + 0x50;
    }
    uVar1 = FUN_1009c350(0xa8);
    if (uVar1 != 0) {
      ___ct__10AlignWorldFv();
    }
    *(int *)(param_1 + 0x14) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      _IOffScreen__9OffScreenFP4Rect(uVar1,&local_20);
    }
    if (*(char *)(param_1 + 0x5f) != '\0') {
      local_1c = local_1c + -0x50;
    }
    *(short *)(param_1 + 0x22) = local_20;
    *(short *)(param_1 + 0x24) = local_1e;
    *(short *)(param_1 + 0x26) = local_1c;
    *(short *)(param_1 + 0x28) = local_1e + param_3;
    *(short *)(param_1 + 0x3c) = local_20;
    *(short *)(param_1 + 0x3e) = local_1e;
    *(short *)(param_1 + 0x40) = local_1c;
    *(short *)(param_1 + 0x42) = local_1e + param_3;
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
    FUN_100a3200(param_1,0,0,4);
  }
  return;
}


// ==== .Render__9HalfSceneFP6Camera @ 10004fd0 ====

void .debug::_Render__9HalfSceneFP6Camera(int param_1,undefined8 param_2)

{
  char cVar3;
  undefined8 uVar1;
  undefined8 uVar2;
  
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
  if ((*(int *)(param_1 + 0x10) != 0) && (cVar3 = FUN_100a3200(), cVar3 != '\0')) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    uVar1 = FUN_100a3200();
    if (*(char *)(param_1 + 0x5c) != '\0') {
      if (*(char *)(param_1 + 0x5f) == '\0') {
        if (*(int *)(param_1 + 0x14) != 0) {
          uVar2 = .glue::GetWindowPort();
          _DuplicateToWindow__9OffScreenFP13OpaqueGrafPtrP4Rect
                    (*(undefined4 *)(param_1 + 0x14),uVar2,param_1 + 0x3c);
        }
      }
      else if (*(int *)(param_1 + 0x1c) != 0) {
        _RotateView__11SpriteSceneFP6Camera(param_1,param_2);
        uVar2 = .glue::GetWindowPort(uVar1);
        _CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rect
                  (*(undefined4 *)(param_1 + 0x1c),uVar2,0,param_1 + 0x3c);
      }
    }
    *(undefined1 *)(param_1 + 0x20) = 1;
    if ((*(char *)(param_1 + 0x5d) != '\0') && (*(int *)(param_1 + 0x34) != 0)) {
      uVar2 = .glue::GetWindowPort(uVar1);
      _DuplicateToWindow__9OffScreenFP13OpaqueGrafPtrP4Rect
                (*(undefined4 *)(param_1 + 0x34),uVar2,param_1 + 0x44);
    }
    if ((*(char *)(param_1 + 0x5e) != '\0') && (*(int *)(param_1 + 0x38) != 0)) {
      uVar1 = .glue::GetWindowPort(uVar1);
      _DuplicateToWindowHFlip__9OffScreenFP13OpaqueGrafPtrP4Rect
                (*(undefined4 *)(param_1 + 0x38),uVar1,param_1 + 0x4c);
    }
  }
  _CheckMouseState__9HalfSceneFv(param_1);
  return;
}


// ==== .ChangeBackground__9HalfSceneFPc @ 10005180 ====

void .debug::_ChangeBackground__9HalfSceneFPc(int param_1,longlong param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  *(undefined4 *)(param_1 + 0x2c) = 0;
  if ((param_2 != 0) && (iVar1 = FUN_100a06e0(param_2), iVar1 != 0)) {
    uVar2 = _GetAnimWorld__9AnimWorldFPc(param_2);
    *(undefined4 *)(param_1 + 0x2c) = uVar2;
  }
  return;
}


// ==== .RenderBackground__9HalfSceneFv @ 10005220 ====

void .debug::_RenderBackground__9HalfSceneFv(int param_1)

{
  undefined8 uVar1;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  if (*(int *)(param_1 + 0x2c) == 0) {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
    FUN_100a3200();
  }
  else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    uVar1 = FUN_100a3200();
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x2c),&local_20);
    if (((int)local_1a - (int)local_1e ==
         (int)*(short *)(param_1 + 0x5a) - (int)*(short *)(param_1 + 0x56)) &&
       ((int)local_1c - (int)local_20 ==
        (int)*(short *)(param_1 + 0x58) - (int)*(short *)(param_1 + 0x54))) {
      uVar1 = .glue::GetWindowPort(uVar1);
      _DuplicateToWindow__9OffScreenFP13OpaqueGrafPtrP4Rect
                (*(undefined4 *)(param_1 + 0x2c),uVar1,param_1 + 0x54);
      return;
    }
    uVar1 = .glue::GetWindowPort(uVar1);
    _CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rect(*(undefined4 *)(param_1 + 0x2c),uVar1,0,&local_20);
  }
  return;
}


// ==== .RemovePorts__9HalfSceneFv @ 10005390 ====

void .debug::_RemovePorts__9HalfSceneFv(int param_1)

{
  _RemovePorts__11SpriteSceneFv();
  if (*(int *)(param_1 + 0x34) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x34),1);
    *(undefined4 *)(param_1 + 0x34) = 0;
  }
  if (*(int *)(param_1 + 0x38) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x38),1);
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  return;
}


// ==== .CreateRadar__9HalfSceneFss @ 10005450 ====

void .debug::_CreateRadar__9HalfSceneFss(int param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  
  if (*(int *)(param_1 + 0x34) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x34),1);
    *(undefined4 *)(param_1 + 0x34) = 0;
  }
  if (*(int *)(param_1 + 0x34) == 0) {
    .glue::SetRect(param_1 + 0x44,0,0,param_2,param_3);
    uVar1 = FUN_1009c350(0xa8);
    if (uVar1 != 0) {
      ___ct__10AlignWorldFv();
    }
    *(int *)(param_1 + 0x34) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      _IOffScreen__9OffScreenFP4Rect(uVar1,param_1 + 0x44);
    }
  }
  return;
}


// ==== .ErasePorts__9HalfSceneFv @ 10005550 ====

void .debug::_ErasePorts__9HalfSceneFv(int param_1)

{
  if (*(int *)(param_1 + 0x14) != 0) {
    _Erase__9OffScreenFv();
  }
  return;
}


// ==== .RenderImage__9HalfSceneFP9OffScreensssP4RectUc @ 100055b0 ====

void .debug::_RenderImage__9HalfSceneFP9OffScreensssP4RectUc
               (int param_1,longlong param_2,undefined8 param_3,undefined8 param_4,short param_5,
               undefined8 param_6,undefined8 param_7)

{
  undefined8 uVar1;
  
  if (param_2 != 0) {
    switch(param_5) {
    case 0:
      if (*(short *)(param_1 + 0x6a) == 0) {
        _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                  (param_2,*(undefined4 *)(param_1 + 0x14),param_3,param_6,param_4,param_7,
                   *(undefined4 *)(param_1 + 0x14));
      }
      else if (*(short *)(param_1 + 0x6a) == 8) {
        _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                  (param_2,*(undefined4 *)(param_1 + 0x38),param_3,param_6,param_4,param_7,
                   *(undefined4 *)(param_1 + 0x38));
      }
      break;
    case 3:
    case 5:
    case 6:
    case 7:
      if (param_5 == *(short *)(param_1 + 0x68)) {
        _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                  (param_2,*(undefined4 *)(param_1 + 0x34),param_3,param_6,param_4,param_7,
                   *(undefined4 *)(param_1 + 0x14));
      }
      break;
    case 4:
      FUN_100a3200();
      uVar1 = .glue::GetWindowPort();
      _CopyTo__9OffScreenFP13OpaqueGrafPtrsP4Rects(param_2,uVar1,param_3,param_6,param_4);
      break;
    case 8:
      _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                (param_2,*(undefined4 *)(param_1 + 0x38),param_3,param_6,param_4,param_7,
                 *(undefined4 *)(param_1 + 0x38));
      break;
    case 9:
      if (*(short *)(param_1 + 0x6a) == 0) {
        _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                  (param_2,*(undefined4 *)(param_1 + 0x14),param_3,param_6,param_4,param_7,
                   *(undefined4 *)(param_1 + 0x14));
      }
      break;
    case 10:
      if (*(short *)(param_1 + 0x6a) == 8) {
        _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                  (param_2,*(undefined4 *)(param_1 + 0x38),param_3,param_6,param_4,param_7,
                   *(undefined4 *)(param_1 + 0x38));
      }
    }
  }
  return;
}


// ==== .IsPointInView__9HalfSceneFP5Point @ 100057b0 ====

bool .debug::_IsPointInView__9HalfSceneFP5Point(int param_1,short *param_2)

{
  char cVar1;
  
  cVar1 = .glue::PtInRect(*(undefined4 *)param_2,param_1 + 0x3c);
  if (cVar1 != '\0') {
    param_2[1] = param_2[1] - *(short *)(param_1 + 0x3e);
    *param_2 = *param_2 - *(short *)(param_1 + 0x3c);
  }
  return cVar1 != '\0';
}


// ==== .SetRadarState__9HalfSceneFUc @ 10005870 ====

void .debug::_SetRadarState__9HalfSceneFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x5d) = param_2;
  return;
}


// ==== .SetSceneState__9HalfSceneFUc @ 100058b0 ====

void .debug::_SetSceneState__9HalfSceneFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x5c) = param_2;
  return;
}


// ==== .SetBackgroundOffset__9HalfSceneFss @ 100058f0 ====

void .debug::_SetBackgroundOffset__9HalfSceneFss(longlong param_1)

{
  .glue::SetPt(param_1 + 100);
  return;
}


// ==== .SetViewRotation__9HalfSceneFUc @ 10005950 ====

void .debug::_SetViewRotation__9HalfSceneFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x5f) = param_2;
  return;
}


// ==== .SetCheckMouse__9HalfSceneFUc @ 10005990 ====

void .debug::_SetCheckMouse__9HalfSceneFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x60) = param_2;
  return;
}


// ==== .ChangeRadarBackground__9HalfSceneFPc @ 100059d0 ====

void .debug::_ChangeRadarBackground__9HalfSceneFPc(int param_1,longlong param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  *(undefined4 *)(param_1 + 0x30) = 0;
  if ((param_2 != 0) && (iVar1 = FUN_100a06e0(param_2), iVar1 != 0)) {
    uVar2 = _GetAnimWorld__9AnimWorldFPc(param_2);
    *(undefined4 *)(param_1 + 0x30) = uVar2;
  }
  return;
}


// ==== .SetViewOffset__9HalfSceneFsss @ 10005a70 ====

void .debug::_SetViewOffset__9HalfSceneFsss(int param_1,short param_2,short param_3,short param_4)

{
  uint uVar1;
  uint uVar2;
  ulonglong uVar3;
  int iVar4;
  ulonglong uVar5;
  short sVar6;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  .glue::SetRect(param_1 + 0x54,0,0,(longlong)(short)(param_4 * 0xa0),
                 (longlong)(short)(param_4 * 0x78));
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x10),&local_30);
  uVar5 = (longlong)(short)(local_2a - local_2e) - (longlong)(short)(param_4 * 0xa0);
  uVar3 = (longlong)(short)((local_2c - local_30) + 0x14) - (longlong)(short)(param_4 * 0x78);
  .glue::OffsetRect(param_1 + 0x54,(short)((int)((uVar5 & 0xffffffff) >> 0x1f) + (int)uVar5 >> 1),
                    (short)((int)((uVar3 & 0xffffffff) >> 0x1f) + (int)uVar3 >> 1));
  iVar4 = (int)param_4;
  uVar2 = iVar4 * param_2;
  sVar6 = *(short *)(param_1 + 0x54) + (short)(iVar4 * 0x14 >> 2);
  *(short *)(param_1 + 0x54) = sVar6;
  uVar1 = iVar4 * param_3;
  .glue::OffsetRect(param_1 + 0x3c,
                    (*(short *)(param_1 + 0x56) +
                    (short)((int)uVar2 >> 2) + (ushort)((int)uVar2 < 0 && (uVar2 & 3) != 0)) -
                    *(short *)(param_1 + 0x3e),
                    (sVar6 + (short)((int)uVar1 >> 2) + (ushort)((int)uVar1 < 0 && (uVar1 & 3) != 0)
                    ) - *(short *)(param_1 + 0x3c));
  return;
}


// ==== .SelectPort__9HalfSceneFs @ 10005bf0 ====

ulonglong .debug::_SelectPort__9HalfSceneFs(int param_1,short param_2)

{
  short sVar1;
  ulonglong uVar2;
  
  uVar2 = 0;
  switch(param_2) {
  case 0:
    sVar1 = *(short *)(param_1 + 0x6a);
    if (sVar1 == 0) {
      uVar2 = (ulonglong)*(uint *)(param_1 + 0x14);
    }
    else if (sVar1 == 8) {
      uVar2 = (ulonglong)*(uint *)(param_1 + 0x38);
    }
    else {
      _ErrorTerminate(sVar1,&DAT_100aebf4);
    }
    break;
  case 3:
  case 5:
  case 6:
  case 7:
    if (param_2 == *(short *)(param_1 + 0x68)) {
      uVar2 = (ulonglong)*(uint *)(param_1 + 0x34);
    }
    break;
  case 4:
    uVar2 = FUN_100a3200();
    break;
  case 8:
    uVar2 = (ulonglong)*(uint *)(param_1 + 0x38);
    break;
  case 9:
    if (*(short *)(param_1 + 0x6a) == 0) {
      uVar2 = (ulonglong)*(uint *)(param_1 + 0x14);
    }
    break;
  case 10:
    if (*(short *)(param_1 + 0x6a) == 8) {
      uVar2 = (ulonglong)*(uint *)(param_1 + 0x38);
    }
  }
  return uVar2;
}


// ==== .SetConsoleState__9HalfSceneFs @ 10005d00 ====

void .debug::_SetConsoleState__9HalfSceneFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x68) = param_2;
  return;
}


// ==== .SetRadarOffset__9HalfSceneFss @ 10005d40 ====

void .debug::_SetRadarOffset__9HalfSceneFss(int param_1,undefined2 param_2,undefined2 param_3)

{
  undefined1 local_20 [4];
  undefined1 local_1c [28];
  
  .glue::OffsetRect(param_1 + 0x44,-*(short *)(param_1 + 0x46),-*(short *)(param_1 + 0x44));
  _ScaleAndOffsetToView__9HalfSceneFPlPl(param_1,local_20,local_1c);
  .glue::OffsetRect(param_1 + 0x44,param_2,param_3);
  return;
}


// ==== .IsPointInRadar__9HalfSceneFP5Point @ 10005e00 ====

bool .debug::_IsPointInRadar__9HalfSceneFP5Point(int param_1,short *param_2)

{
  char cVar1;
  
  cVar1 = .glue::PtInRect(*(undefined4 *)param_2,param_1 + 0x44);
  if (cVar1 != '\0') {
    param_2[1] = param_2[1] - *(short *)(param_1 + 0x46);
    *param_2 = *param_2 - *(short *)(param_1 + 0x44);
  }
  return cVar1 != '\0';
}


// ==== .ScaleToView__9HalfSceneFPlPl @ 10005ec0 ====

void .debug::_ScaleToView__9HalfSceneFPlPl(undefined8 param_1,int *param_2,int *param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  short sVar5;
  
  sVar5 = 4;
  iVar1 = *param_2;
  iVar2 = *param_3;
  if (DAT_100b76b8 != 0) {
    sVar5 = _GetScreenMode__8GDCPrefsFv();
  }
  uVar3 = sVar5 * iVar1;
  uVar4 = sVar5 * iVar2;
  *param_2 = ((int)uVar3 >> 2) + (uint)((int)uVar3 < 0 && (uVar3 & 3) != 0);
  *param_3 = ((int)uVar4 >> 2) + (uint)((int)uVar4 < 0 && (uVar4 & 3) != 0);
  return;
}


// ==== .ScaleAndOffsetToView__9HalfSceneFPlPl @ 10005f80 ====

void .debug::_ScaleAndOffsetToView__9HalfSceneFPlPl(int param_1,int *param_2,int *param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  short sVar6;
  
  sVar6 = 4;
  iVar2 = *param_2;
  iVar3 = *param_3;
  if (DAT_100b76b8 != 0) {
    sVar6 = _GetScreenMode__8GDCPrefsFv(DAT_100b76b8);
  }
  uVar4 = sVar6 * iVar2;
  sVar1 = *(short *)(param_1 + 0x54);
  uVar5 = sVar6 * iVar3;
  *param_2 = (int)*(short *)(param_1 + 0x56) +
             ((int)uVar4 >> 2) + (uint)((int)uVar4 < 0 && (uVar4 & 3) != 0);
  *param_3 = (int)sVar1 + ((int)uVar5 >> 2) + (uint)((int)uVar5 < 0 && (uVar5 & 3) != 0);
  return;
}


// ==== .OffsetToView__9HalfSceneFPlPl @ 10006050 ====

void .debug::_OffsetToView__9HalfSceneFPlPl(int param_1,int *param_2,int *param_3)

{
  *param_2 = *param_2 + (int)*(short *)(param_1 + 0x56);
  *param_3 = *param_3 + (int)*(short *)(param_1 + 0x54);
  return;
}


// ==== .SetMainField__9HalfSceneFs @ 100060b0 ====

void .debug::_SetMainField__9HalfSceneFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x6a) = param_2;
  return;
}


// ==== .CreateExtraPort__9HalfSceneFss @ 100060f0 ====

void .debug::_CreateExtraPort__9HalfSceneFss(int param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  
  if (*(int *)(param_1 + 0x38) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x38),1);
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  if (*(int *)(param_1 + 0x38) == 0) {
    .glue::SetRect(param_1 + 0x4c,0,0,param_2,param_3);
    uVar1 = FUN_1009c350(0xa8);
    if (uVar1 != 0) {
      ___ct__10AlignWorldFv();
    }
    *(int *)(param_1 + 0x38) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      _IOffScreen__9OffScreenFP4Rect(uVar1,param_1 + 0x4c);
    }
  }
  return;
}


// ==== .SetExtraPortOffset__9HalfSceneFss @ 100061f0 ====

void .debug::_SetExtraPortOffset__9HalfSceneFss(int param_1,undefined2 param_2,undefined2 param_3)

{
  undefined1 local_20 [4];
  undefined1 local_1c [28];
  
  .glue::OffsetRect(param_1 + 0x4c,-*(short *)(param_1 + 0x4e),-*(short *)(param_1 + 0x4c));
  _ScaleAndOffsetToView__9HalfSceneFPlPl(param_1,local_20,local_1c);
  .glue::OffsetRect(param_1 + 0x4c,param_2,param_3);
  return;
}


// ==== .SetExtraPortState__9HalfSceneFUc @ 100062b0 ====

void .debug::_SetExtraPortState__9HalfSceneFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x5e) = param_2;
  return;
}


// ==== .GetBounds__9HalfSceneFP4Rect @ 100062f0 ====

void .debug::_GetBounds__9HalfSceneFP4Rect(int param_1)

{
  if (*(short *)(param_1 + 0x6a) == 0) {
    if (*(int *)(param_1 + 0x14) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200();
    }
  }
  else if (*(int *)(param_1 + 0x38) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
  }
  return;
}


// ==== .GetRegistrationPoint__9HalfSceneFP5Point @ 10006390 ====

void .debug::_GetRegistrationPoint__9HalfSceneFP5Point(int param_1,short *param_2)

{
  short sVar1;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  
  if (*(short *)(param_1 + 0x6a) == 0) {
    local_30 = *(short *)(param_1 + 0x22);
    local_2e = *(short *)(param_1 + 0x24);
    local_2c = *(short *)(param_1 + 0x26);
    local_2a = *(short *)(param_1 + 0x28);
  }
  else {
    local_30 = *(short *)(param_1 + 0x4c);
    local_2e = *(short *)(param_1 + 0x4e);
    local_2c = *(short *)(param_1 + 0x50);
    local_2a = *(short *)(param_1 + 0x52);
    .glue::OffsetRect(&local_30,-*(short *)(param_1 + 0x4e),-*(short *)(param_1 + 0x4c));
  }
  sVar1 = *(short *)(param_1 + 0x2a);
  if (sVar1 == 0x11) {
    param_2[1] = local_2e + (short)(((int)local_2a - (int)local_2e) / 2);
    *param_2 = local_30 + (short)(((int)local_2c - (int)local_30) / 2);
  }
  else if ((sVar1 < 0x11) && (sVar1 == 1)) {
    param_2[1] = local_2e + (short)(((int)local_2a - (int)local_2e) / 2);
    *param_2 = local_30;
  }
  return;
}


// ==== .HideTheMouse__9HalfSceneFv @ 10006510 ====

void .debug::_HideTheMouse__9HalfSceneFv(int param_1)

{
  *(undefined1 *)(param_1 + 0x62) = 1;
  return;
}


// ==== .CheckMouseState__9HalfSceneFv @ 10006550 ====

void .debug::_CheckMouseState__9HalfSceneFv(int param_1)

{
  char cVar1;
  bool bVar2;
  int local_4c;
  undefined1 auStack_20 [32];
  
  bVar2 = true;
  if (*(char *)(param_1 + 0x60) != '\0') {
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
    FUN_100a3200(DAT_100b7720,auStack_20);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
    FUN_100a3200(*(undefined4 *)(local_4c + 0x59c0),auStack_20);
    _MakePointScreenRelative(auStack_20);
    cVar1 = _IsPointInView__9HalfSceneFP5Point(param_1,auStack_20);
    bVar2 = cVar1 == '\0';
  }
  if (*(char *)(param_1 + 0x62) != '\0') {
    *(undefined1 *)(param_1 + 0x62) = 0;
    bVar2 = false;
  }
  if (bVar2 != (bool)*(char *)(param_1 + 0x61)) {
    *(bool *)(param_1 + 0x61) = bVar2;
    _SetCursorVisible__4GameFUc(DAT_100b7720);
  }
  return;
}
