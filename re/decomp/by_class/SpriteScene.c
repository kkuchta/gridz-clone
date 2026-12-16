// ==== .__ct__11SpriteSceneFv @ 100041f0 ====

int * .debug::___ct__11SpriteSceneFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__5SceneFv();
  *param_1 = (int)(ppuVar1 + -0xe3b);
  *(undefined2 *)(param_1 + 1) = 0x84;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[4] = 0;
  *(undefined2 *)((int)param_1 + 0x2a) = 0x11;
  *(undefined1 *)(param_1 + 8) = 0;
  return param_1;
}


// ==== .__dt__11SpriteSceneFv @ 10004280 ====

undefined4 * .debug::___dt__11SpriteSceneFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aeae4;
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200();
    ___dt__5SceneFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .IScene__11SpriteSceneFv @ 10004320 ====

void .debug::_IScene__11SpriteSceneFv(void)

{
  return;
}


// ==== .Render__11SpriteSceneFP6Camera @ 10004350 ====

void .debug::_Render__11SpriteSceneFP6Camera(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  if (*(int *)(param_1 + 0x10) != 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    uVar1 = FUN_100a3200();
    if (*(char *)(param_1 + 0x20) == '\0') {
      if (*(int *)(param_1 + 0x18) != 0) {
        uVar1 = .glue::GetWindowPort();
        _CopyTo__9OffScreenFP13OpaqueGrafPtrUc(*(undefined4 *)(param_1 + 0x18),uVar1,0);
        *(undefined1 *)(param_1 + 0x20) = 1;
      }
    }
    else if (*(int *)(param_1 + 0x14) != 0) {
      _RotateView__11SpriteSceneFP6Camera(param_1,param_2);
      uVar1 = .glue::GetWindowPort(uVar1);
      _CopyTo__9OffScreenFP13OpaqueGrafPtrUc
                (*(undefined4 *)(param_1 + 0x1c),uVar1,*(undefined1 *)(param_1 + 0x20));
      *(undefined1 *)(param_1 + 0x20) = 0;
    }
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
    FUN_100a3200(param_1);
  }
  return;
}


// ==== .PickClump__11SpriteSceneF5PointPv @ 10004480 ====

undefined8 .debug::_PickClump__11SpriteSceneF5PointPv(void)

{
  _DebugBreak();
  return 0;
}


// ==== .GetScene__11SpriteSceneFv @ 100044e0 ====

void .debug::_GetScene__11SpriteSceneFv(void)

{
  return;
}


// ==== .UseWindow__11SpriteSceneFP6Windowss @ 10004510 ====

void .debug::_UseWindow__11SpriteSceneFP6Windowss(int param_1,undefined4 param_2)

{
  ulonglong uVar1;
  int local_4c;
  short local_20;
  short local_1e;
  short local_1c;
  undefined2 local_1a;
  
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
    if (*(char *)(local_4c + 0x5348) != '\0') {
      local_1c = (short)((int)(((longlong)local_1c & 0xffffffffU) >> 0x1f) + (int)local_1c >> 1);
    }
    *(short *)(param_1 + 0x22) = local_20;
    *(short *)(param_1 + 0x24) = local_1e;
    *(short *)(param_1 + 0x26) = local_1c;
    *(undefined2 *)(param_1 + 0x28) = local_1a;
    uVar1 = FUN_1009c350(0x8a);
    if (uVar1 != 0) {
      ___ct__9OffScreenFv();
    }
    *(int *)(param_1 + 0x14) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      _IOffScreen__9OffScreenFP4Rect(uVar1,&local_20);
    }
    uVar1 = FUN_1009c350(0x8a);
    if (uVar1 != 0) {
      ___ct__9OffScreenFv();
    }
    *(int *)(param_1 + 0x18) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      _IOffScreen__9OffScreenFP4Rect(uVar1,&local_20);
    }
    uVar1 = FUN_1009c350(0x8a);
    if (uVar1 != 0) {
      ___ct__9OffScreenFv();
    }
    *(int *)(param_1 + 0x1c) = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      _IOffScreen__9OffScreenFP4Rect(uVar1,&local_20);
    }
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
    FUN_100a3200(param_1);
  }
  return;
}


// ==== .RenderImage__11SpriteSceneFP9OffScreensssP4RectUc @ 100046f0 ====

void .debug::_RenderImage__11SpriteSceneFP9OffScreensssP4RectUc
               (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,short param_5,
               undefined8 param_6,undefined8 param_7)

{
  if (param_5 == 1) {
    if (*(char *)(param_1 + 0x20) == '\0') {
      _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                (param_2,*(undefined4 *)(param_1 + 0x18),param_3,param_6,param_4,param_7,
                 *(undefined4 *)(param_1 + 0x18));
    }
  }
  else if (param_5 < 1) {
    if ((-1 < param_5) && (*(char *)(param_1 + 0x20) != '\0')) {
      _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                (param_2,*(undefined4 *)(param_1 + 0x14),param_3,param_6,param_4,param_7,
                 *(undefined4 *)(param_1 + 0x14));
    }
  }
  else if (param_5 < 3) {
    if (*(char *)(param_1 + 0x20) == '\0') {
      _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                (param_2,*(undefined4 *)(param_1 + 0x18),param_3,param_6,param_4,param_7,
                 *(undefined4 *)(param_1 + 0x18));
    }
    else {
      _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
                (param_2,*(undefined4 *)(param_1 + 0x14),param_3,param_6,param_4,param_7,
                 *(undefined4 *)(param_1 + 0x14));
    }
  }
  return;
}


// ==== .GetBounds__11SpriteSceneFP4Rect @ 10004830 ====

void .debug::_GetBounds__11SpriteSceneFP4Rect(int param_1,undefined2 *param_2)

{
  *param_2 = *(undefined2 *)(param_1 + 0x22);
  param_2[1] = *(undefined2 *)(param_1 + 0x24);
  param_2[2] = *(undefined2 *)(param_1 + 0x26);
  param_2[3] = *(undefined2 *)(param_1 + 0x28);
  return;
}


// ==== .ErasePorts__11SpriteSceneFv @ 10004890 ====

void .debug::_ErasePorts__11SpriteSceneFv(int param_1)

{
  undefined1 local_20 [8];
  undefined1 local_18 [24];
  
  if (*(int *)(param_1 + 0x14) != 0) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(*(int *)(param_1 + 0x14),local_20);
  }
  if (*(int *)(param_1 + 0x18) != 0) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(*(int *)(param_1 + 0x18),local_18);
  }
  if (*(int *)(param_1 + 0x1c) != 0) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(*(int *)(param_1 + 0x1c),local_20);
  }
  return;
}


// ==== .RemovePorts__11SpriteSceneFv @ 10004970 ====

void .debug::_RemovePorts__11SpriteSceneFv(int param_1)

{
  if (*(int *)(param_1 + 0x14) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x14),1);
    *(undefined4 *)(param_1 + 0x14) = 0;
  }
  if (*(int *)(param_1 + 0x18) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x18),1);
    *(undefined4 *)(param_1 + 0x18) = 0;
  }
  if (*(int *)(param_1 + 0x1c) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x1c),1);
    *(undefined4 *)(param_1 + 0x1c) = 0;
  }
  return;
}


// ==== .RotateView__11SpriteSceneFP6Camera @ 10004a50 ====

void .debug::_RotateView__11SpriteSceneFP6Camera(int param_1,undefined8 param_2)

{
  undefined1 auStack_30 [8];
  float local_28;
  
  _GetRotation__5ThingFP5RwV3d(param_2,auStack_30);
  _CopyTo__9OffScreenFP9OffScreensl
            (*(undefined4 *)(param_1 + 0x14),*(undefined4 *)(param_1 + 0x1c),0x100,(int)local_28);
  return;
}


// ==== .GetRegistrationPoint__11SpriteSceneFP5Point @ 10004af0 ====

void .debug::_GetRegistrationPoint__11SpriteSceneFP5Point(int param_1,short *param_2)

{
  short sVar1;
  
  sVar1 = *(short *)(param_1 + 0x2a);
  if (sVar1 == 0x11) {
    param_2[1] = *(short *)(param_1 + 0x24) +
                 (short)(((int)*(short *)(param_1 + 0x28) - (int)*(short *)(param_1 + 0x24)) / 2);
    *param_2 = *(short *)(param_1 + 0x22) +
               (short)(((int)*(short *)(param_1 + 0x26) - (int)*(short *)(param_1 + 0x22)) / 2);
    return;
  }
  if (0x10 < sVar1) {
    return;
  }
  if (sVar1 == 1) {
    param_2[1] = *(short *)(param_1 + 0x24) +
                 (short)(((int)*(short *)(param_1 + 0x28) - (int)*(short *)(param_1 + 0x24)) / 2);
    *param_2 = *(short *)(param_1 + 0x22);
    return;
  }
  return;
}


// ==== .SetPositioningMode__11SpriteSceneFs @ 10004bc0 ====

void .debug::_SetPositioningMode__11SpriteSceneFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x2a) = param_2;
  return;
}


// ==== .SelectPort__11SpriteSceneFs @ 10004c00 ====

undefined8 .debug::_SelectPort__11SpriteSceneFs(void)

{
  _DebugBreak();
  return 0;
}
