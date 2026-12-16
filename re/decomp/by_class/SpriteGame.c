// ==== .__ct__10SpriteGameFv @ 10028270 ====

int * .debug::___ct__10SpriteGameFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__4GameFv();
  *param_1 = (int)(ppuVar1 + -0x8cd);
  *(undefined2 *)(param_1 + 1) = 0x68;
  param_1[0x96] = 0;
  param_1[0x97] = 0;
  param_1[0x98] = 0;
  *(undefined1 *)(param_1 + 0x9a) = 0;
  *(undefined1 *)((int)param_1 + 0x269) = 0;
  *(undefined1 *)((int)param_1 + 0x26a) = 1;
  return param_1;
}


// ==== .__dt__10SpriteGameFv @ 10028300 ====

undefined4 * .debug::___dt__10SpriteGameFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b009c;
    _DisposePixOffsets__Fv();
    ___dt__4GameFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Setup__10SpriteGameFv @ 100283a0 ====

undefined8 .debug::_Setup__10SpriteGameFv(int param_1)

{
  undefined *puVar1;
  longlong lVar2;
  ulonglong uVar3;
  undefined2 uVar4;
  undefined8 uVar5;
  
  puVar1 = PTR_DAT_100ab174;
  uVar5 = 0;
  _InitPreferences__4GameFv();
  _SetScale((double)*(float *)puVar1,(double)*(float *)(puVar1 + 4),(double)*(float *)(puVar1 + 8));
  _InitThings__5ThingFv();
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
  FUN_100a3200(param_1);
                    /* VCALL slot 0xa8: RestoreFontInfo | SelectCell | SetFilePaths */
  FUN_100a3200(param_1);
                    /* VCALL slot 0xfc: InitPages */
  FUN_100a3200(param_1);
  _AddStateResources__10ControllerFPc(*(undefined4 *)(param_1 + 0x2c),s_Game_Control_100b01a0);
  lVar2 = FUN_1009c350(0x70);
  if (lVar2 != 0) {
    ___ct__7PGSceneFv();
  }
  *(int *)(param_1 + 0x16) = (int)lVar2;
  lVar2 = FUN_1009c350(0x3c);
  if (lVar2 != 0) {
    ___ct__9MacWindowFv();
  }
  *(int *)(param_1 + 0x1a) = (int)lVar2;
  lVar2 = FUN_1009c350(0x128);
  if (lVar2 != 0) {
    ___ct__12SpriteCameraFv();
  }
  *(int *)(param_1 + 0x12) = (int)lVar2;
  if (((*(int *)(param_1 + 0x16) != 0) && (*(int *)(param_1 + 0x1a) != 0)) &&
     (*(int *)(param_1 + 0x12) != 0)) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x12),*(undefined4 *)(param_1 + 0x16));
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x12),*(undefined4 *)(param_1 + 0x1a));
    _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0x12),0);
    _SetViewRotation__9HalfSceneFUc(*(undefined4 *)(param_1 + 0x16),0);
                    /* VCALL slot 0xc4: SetupScene */
    FUN_100a3200(param_1);
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x12),1);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x16),s_Presents_PICR_100b01ad);
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x16),0,0);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    FUN_100a3200();
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
    FUN_100a3200(param_1);
    if (*(char *)(param_1 + 0x26a) != '\0') {
      uVar3 = FUN_1009c350(0x128);
      if (uVar3 != 0) {
        ___ct__12SpriteCameraFv();
      }
      *(int *)(param_1 + 0x25c) = (int)uVar3;
      if ((uVar3 & 0xffffffff) == 0) {
        uVar4 = .glue::MemError();
        _ErrorTerminate(uVar4,s_Could_Not_Allocate_Mirror_Camera_100b01bb);
      }
      else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(uVar3);
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x25c),*(undefined4 *)(param_1 + 0x16));
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x25c),*(undefined4 *)(param_1 + 0x1a));
        _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0x25c),0);
        uVar5 = 1;
      }
    }
  }
  return uVar5;
}


// ==== .PrivateUpdate__10SpriteGameFUl @ 100286d0 ====

void .debug::_PrivateUpdate__10SpriteGameFUl(int param_1,undefined8 param_2)

{
  int iVar1;
  undefined8 uVar2;
  int local_3c;
  
  if (*(int *)(param_1 + 0x25c) == 0) {
    _NoCameraUpdate__10SpriteGameFUl();
  }
  else {
    .glue::TickCount();
    if (*(int *)(param_1 + 0x3a) != 0) {
      _CheckNetGame__7NetGameFv();
    }
    .glue::TickCount();
    .glue::TickCount();
    iVar1 = local_3c;
    _UpdateThings__5ThingFUl(param_2);
    _NilCurrentThing__4GameFv(*(undefined4 *)(iVar1 + 0x5350));
    .glue::TickCount();
    .glue::TickCount();
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
    _CheckForCollisions__5ThingFv();
    .glue::TickCount();
    _SetMainField__9HalfSceneFs(*(undefined4 *)(param_1 + 0x16),8);
    _BuildScene__5ThingFP6Camera(*(undefined4 *)(param_1 + 0x25c));
    _RenderThings__5ThingFP6CameraUc(*(undefined4 *)(param_1 + 0x25c),0);
    _SetMainField__9HalfSceneFs(*(undefined4 *)(param_1 + 0x16),0);
    .glue::TickCount();
    _BuildScene__5ThingFP6Camera(*(undefined4 *)(param_1 + 0x12));
    .glue::TickCount();
    .glue::TickCount();
    _RenderThings__5ThingFP6CameraUc(*(undefined4 *)(param_1 + 0x12),1);
    .glue::TickCount();
    .glue::TickCount();
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x12),0);
    .glue::TickCount();
    if (*(char *)(local_3c + 0x5349) != '\0') {
      _ComputeAndDisplayFrameRate__10SpriteGameFv(param_1);
      _ShowRaveDebugInfo__10SpriteGameFv(param_1);
      uVar2 = .glue::FreeMem();
      _DrawNumber__6WindowFUlPc
                (*(undefined4 *)(param_1 + 0x1a),uVar2,
                 s_Could_Not_Allocate_Mirror_Camera_100b01bb + 0x21);
      uVar2 = .glue::MaxBlock();
      _DrawNumber__6WindowFUlPc(*(undefined4 *)(param_1 + 0x1a),uVar2,s_Max_Block__bytes__100b01f0);
      _DrawDebugThingInfo__6WindowFv(*(undefined4 *)(param_1 + 0x1a));
    }
    *(undefined1 *)(param_1 + 0xc) = 0;
    *(undefined1 *)(param_1 + 0xd) = 0;
  }
  return;
}


// ==== .TestGrid__10SpriteGameFPc @ 10028910 ====

void .debug::_TestGrid__10SpriteGameFPc(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  longlong lVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  double extraout_f1;
  double dVar8;
  uint local_6c;
  
  puVar1 = PTR_DAT_100ab174;
  uVar2 = ZEXT48(&_toc);
  for (sVar5 = -2; sVar5 < 3; sVar5 = sVar5 + 1) {
    dVar7 = **(double **)((int)uVar2 + -0x7264);
    dVar8 = (double)(*(float *)(puVar1 + 0xc) *
                    (float)((double)CONCAT44(0x43300000,(int)sVar5 ^ 0x80000000) - dVar7));
    for (sVar6 = -2; sVar6 < 3; sVar6 = sVar6 + 1) {
      uVar3 = FUN_1009c350(dVar7,0x134);
      dVar7 = extraout_f1;
      if (uVar3 != 0) {
        dVar7 = (double)___ct__10Sprite_gdcFv();
      }
      if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
        FUN_100a3200(uVar3,param_2);
        uVar2 = (ulonglong)local_6c;
        dVar7 = (double)*(float *)(puVar1 + 0x10);
        _RotateTo__5ThingFfff(dVar7,dVar7,dVar7,uVar3);
        _MoveTo__5ThingFfff(dVar8,(double)*(float *)(puVar1 + 0x14),
                            (double)(*(float *)(puVar1 + 0xc) *
                                    (float)((double)CONCAT44(0x43300000,(int)sVar6 ^ 0x80000000) -
                                           **(double **)((int)uVar2 + -0x7264))),uVar3);
        _BuildCollisionBox__5ThingFv(uVar3);
        lVar4 = FUN_1009c350(0x76);
        if (lVar4 != 0) {
          ___ct__15FloatControllerFv();
        }
        dVar7 = (double)_SetController__5ThingFP10Controller(uVar3,lVar4);
      }
    }
  }
  return;
}


// ==== .BuildItemsFromList__10SpriteGameFP5ThingP5RwV3dsPc @ 10028aa0 ====

void .debug::_BuildItemsFromList__10SpriteGameFP5ThingP5RwV3dsPc
               (undefined8 param_1,undefined8 param_2,float *param_3,short param_4,
               undefined8 param_5)

{
  ulonglong uVar1;
  longlong lVar2;
  short sVar3;
  float local_30;
  float local_2c;
  float local_28;
  
  _GetPosition__5ThingFP5RwV3d(param_2,&local_30);
  for (sVar3 = 0; sVar3 < param_4; sVar3 = sVar3 + 1) {
    uVar1 = FUN_1009c350(0x134);
    if (uVar1 != 0) {
      ___ct__10Sprite_gdcFv();
    }
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
      FUN_100a3200(uVar1,param_5);
      _MoveTo__5ThingFfff((double)(local_30 + *param_3),(double)(local_2c + param_3[1]),
                          (double)(local_28 + param_3[2]),uVar1);
      _BuildCollisionBox__5ThingFv(uVar1);
      lVar2 = FUN_1009c350(0x76);
      if (lVar2 != 0) {
        ___ct__10ControllerFv();
      }
      _SetController__5ThingFP10Controller(uVar1,lVar2);
    }
    param_3 = param_3 + 3;
  }
  return;
}


// ==== .TestHorizon__10SpriteGameFP5ThingPc @ 10028bf0 ====

void .debug::_TestHorizon__10SpriteGameFP5ThingPc
               (undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_5c;
  short local_30;
  short local_2e;
  
  _GetViewCenter__10SpriteGameFP5Point(param_1,&local_30);
  uVar1 = FUN_1009c350(0x11c);
  if (uVar1 != 0) {
    ___ct__13HorizonSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
    FUN_100a3200(uVar1,param_3);
    _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,(int)local_2e ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)(float)((double)CONCAT44(0x43300000,(int)local_30 ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)*(float *)(*(int *)(local_5c + -0x725c) + 0x30),uVar1);
    _BuildCollisionBox__5ThingFv(uVar1);
    uVar2 = FUN_1009c350(0xa6);
    if (uVar2 != 0) {
      ___ct__17HorizonControllerFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar2,param_2);
      _FollowTargetFacing__16FollowControllerFUc(uVar2,1);
      _FollowTargetPosition__16FollowControllerFUc(uVar2,0);
      _SetController__5ThingFP10Controller(uVar1,uVar2);
    }
  }
  return;
}


// ==== .TestBullets__10SpriteGameFss @ 10028d80 ====

void .debug::_TestBullets__10SpriteGameFss(undefined8 param_1,undefined8 param_2,short param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  short sVar3;
  longlong unaff_r30;
  
  uVar1 = FUN_1009c350(0x13e);
  if (uVar1 != 0) {
    ___ct__12BulletSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1);
    _SetAlwaysUpdates__5ThingFUc(uVar1,1);
    unaff_r30 = FUN_1009c350(0x7a);
    if (unaff_r30 != 0) {
      ___ct__16BulletControllerFv();
    }
    _SetController__5ThingFP10Controller(uVar1,unaff_r30);
    _AddAnimationResources__10ControllerFs(unaff_r30,param_2);
    _AddStateResources__10ControllerFs(unaff_r30,param_2);
  }
  sVar3 = 0;
  while( true ) {
    if (param_3 + -1 <= (int)sVar3) break;
    uVar1 = FUN_1009c350(0x13e);
    if (uVar1 != 0) {
      ___ct__12BulletSpriteFv();
    }
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1);
      _SetAlwaysUpdates__5ThingFUc(uVar1,1);
      lVar2 = FUN_1009c350(0x7a);
      if (lVar2 != 0) {
        ___ct__16BulletControllerFv();
      }
      _SetController__5ThingFP10Controller(uVar1,lVar2);
      _AddAnimationResources__10ControllerFP10Controller(lVar2,unaff_r30);
      _AddStateResources__10ControllerFP10Controller(lVar2,unaff_r30);
    }
    sVar3 = sVar3 + 1;
  }
  return;
}


// ==== .Populate__10SpriteGameFv @ 10028f30 ====

void .debug::_Populate__10SpriteGameFv(void)

{
                    /* VCALL slot 0xa4: CreateInitialThings | SetMapSize | UseBlackPalette */
  FUN_100a3200();
  return;
}


// ==== .CreateInitialThings__10SpriteGameFv @ 10028f90 ====

void .debug::_CreateInitialThings__10SpriteGameFv(int param_1)

{
  undefined4 uVar1;
  double dVar2;
  
  if (*(int *)(param_1 + 0x12) != 0) {
    dVar2 = (double)*(float *)(PTR_DAT_100ab174 + 0x10);
    _MoveTo__5ThingFfff(dVar2,dVar2,dVar2);
    _SetController__5ThingFP10Controller(*(undefined4 *)(param_1 + 0x12),0);
  }
  uVar1 = *(undefined4 *)(param_1 + 0x16);
  _SetRadarState__9HalfSceneFUc(uVar1,0);
  _SetSceneState__9HalfSceneFUc(uVar1,0);
  _SetExtraPortState__9HalfSceneFUc(uVar1,0);
  return;
}


// ==== .SetFilePaths__10SpriteGameFv @ 10029060 ====

void .debug::_SetFilePaths__10SpriteGameFv(void)

{
  short sVar1;
  int local_22c;
  undefined1 auStack_200 [256];
  undefined1 auStack_100 [256];
  
  .glue::GetIndString(auStack_200,1000,2);
  _p2cstr(auStack_200);
  _SetPath__10ControllerFPc(auStack_200);
  .glue::GetIndString(auStack_200,1000,3);
  _p2cstr(auStack_200);
  if (*(int *)(local_22c + 0x52e8) == 0) {
    sVar1 = 3;
  }
  else {
    sVar1 = _GetMemoryMode__8GDCPrefsFv();
  }
  if (sVar1 == 1) {
    .glue::GetIndString(auStack_100,1000,4);
    _p2cstr(auStack_100);
  }
  else if ((0 < sVar1) && (sVar1 < 4)) {
    .glue::GetIndString(auStack_100,1000,5);
    _p2cstr(auStack_100);
  }
  _SetPath__9OffScreenFPcPc(auStack_100,auStack_200);
  .glue::GetIndString(auStack_200,1000,6);
  _SetPath__5QuiltFPUc(auStack_200);
  .glue::GetIndString(auStack_200,1000,7);
  _SetPath__8TapestryFPUc(auStack_200);
  .glue::GetIndString(auStack_200,1000,8);
  _SetPath__13SavedGameFileFPUc(auStack_200);
  return;
}


// ==== .SetInitialSoundSet__10SpriteGameFv @ 100291f0 ====

void .debug::_SetInitialSoundSet__10SpriteGameFv(void)

{
  return;
}


// ==== .GetViewCenter__10SpriteGameFP5Point @ 10029230 ====

void .debug::_GetViewCenter__10SpriteGameFP5Point(undefined8 param_1,short *param_2)

{
  undefined8 uVar1;
  int local_4c;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  uVar1 = _GetScene__4GameFv(DAT_100b7720);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200(uVar1,&local_20);
  param_2[1] = (short)(((int)local_1a - (int)local_1e) / 2);
  *param_2 = (short)(((int)local_1c - (int)local_20) / 2);
  if (*(char *)(local_4c + 0x5348) != '\0') {
    *param_2 = (short)((int)(((longlong)*param_2 & 0xffffffffU) >> 0x1f) + (int)*param_2 >> 1);
  }
  return;
}


// ==== .DoMethod__10SpriteGameFUlUl @ 10029310 ====

void .debug::_DoMethod__10SpriteGameFUlUl(int param_1,int param_2,undefined2 param_3)

{
  if (param_2 != 0x195) {
    if (param_2 < 0x195) {
      if (param_2 == 0x191) {
                    /* VCALL slot 0xb8: ClearGame */
        FUN_100a3200();
                    /* VCALL slot 0xb0: IsLocationVisible | Show | StartGame */
        FUN_100a3200(param_1);
      }
      else if (param_2 < 0x191) {
        if (param_2 == 399) {
          _ChangePages__4PageFs(0xffffffffffffffff);
                    /* VCALL slot 0xb8: ClearGame */
          FUN_100a3200(param_1);
          _ChangePages__4PageFs(param_3);
          *(undefined1 *)(param_1 + 0x269) = 1;
        }
      }
      else if (param_2 != 0x193) {
        if (param_2 < 0x193) {
                    /* VCALL slot 0xb8: ClearGame */
          FUN_100a3200();
                    /* VCALL slot 0xb4: Hide | QuitGame */
          FUN_100a3200(param_1);
        }
        else {
                    /* VCALL slot 0xb8: ClearGame */
          FUN_100a3200();
          _SetProgramDone__Fv();
        }
      }
    }
    else if (param_2 == 0x19b) {
                    /* VCALL slot 0xb8: ClearGame */
      FUN_100a3200();
                    /* VCALL slot 0xcc: ShowAbout */
      FUN_100a3200(param_1,s_Debug_PICR_100b023e);
    }
    else if (param_2 < 0x19b) {
      if (param_2 == 0x197) {
                    /* VCALL slot 0xb8: ClearGame */
        FUN_100a3200();
                    /* VCALL slot 0xcc: ShowAbout */
        FUN_100a3200(param_1,s_TitleScreen_PICR_100b0249);
      }
      else if (param_2 < 0x197) {
                    /* VCALL slot 0xb8: ClearGame */
        FUN_100a3200();
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
        FUN_100a3200(param_1);
                    /* VCALL slot 0xb0: IsLocationVisible | Show | StartGame */
        FUN_100a3200(param_1);
      }
    }
    else if (param_2 == 0x1c5) {
                    /* VCALL slot 0xb8: ClearGame */
      FUN_100a3200();
      _TrimImageFile__10SpriteGameFv(param_1);
                    /* VCALL slot 0xcc: ShowAbout */
      FUN_100a3200(param_1,s_TitleScreen_PICR_100b0249);
    }
  }
  return;
}


// ==== .StartGame__10SpriteGameFv @ 10029550 ====

void .debug::_StartGame__10SpriteGameFv(void)

{
  return;
}


// ==== .QuitGame__10SpriteGameFv @ 10029580 ====

void .debug::_QuitGame__10SpriteGameFv(int param_1)

{
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x16),s_TitleScreen_PICR_100b0249);
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x12),1);
  return;
}


// ==== .ClearGame__10SpriteGameFv @ 10029610 ====

void .debug::_ClearGame__10SpriteGameFv(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int local_3c;
  
  if (*(int *)(param_1 + 0x25c) != 0) {
    _UseThing__5ThingFUc(*(int *)(param_1 + 0x25c),0);
  }
  _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0x12),0);
  if (*(int *)(param_1 + 0xe) != 0) {
    _Reset__5MakerFv();
  }
  uVar1 = *(undefined4 *)(param_1 + 0x16);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
  FUN_100a3200(uVar1,0);
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
  FUN_100a3200(uVar1,0);
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
  FUN_100a3200(uVar1,0,0);
  iVar2 = local_3c;
  _SetCheckMouse__9HalfSceneFUc(uVar1,0);
  _SetDebugThing__6WindowFP5Thing(*(undefined4 *)(iVar2 + 0x59c0),0);
                    /* VCALL slot 0xc0: PrivateClearGame */
  FUN_100a3200(param_1);
  if (*(int *)(param_1 + 0x12) != 0) {
    _ClearInView__6CameraFv();
  }
  if (*(int *)(param_1 + 0x25c) != 0) {
    _ClearInView__6CameraFv();
  }
  _DisposeInUseThings__5ThingFv();
  _DisposePorts__9OffScreenFv();
  _SetRadarState__9HalfSceneFUc(uVar1,0);
  _SetSceneState__9HalfSceneFUc(uVar1,0);
  _SetExtraPortState__9HalfSceneFUc(uVar1,0);
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x12),1);
  .glue::SetPt(param_1 + 0x22,0xffffffffffffffff,0xffffffffffffffff);
  *(undefined2 *)(param_1 + 0x2a) = 0;
  *(undefined4 *)(param_1 + 0x26) = 0;
  .glue::SetPt(param_1 + 0x30,0xffffffffffffffff,0xffffffffffffffff);
  *(undefined4 *)(param_1 + 0x34) = 0;
  _FlushISpEvents();
  _SetRealTimeMode__FUc(0);
  *(undefined1 *)(param_1 + 0x3e) = 0;
  *(undefined1 *)(local_3c + 0x5349) = 0;
  return;
}


// ==== .TestMissiles__10SpriteGameFs @ 10029810 ====

void .debug::_TestMissiles__10SpriteGameFs(undefined8 param_1,undefined8 param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  short sVar3;
  longlong unaff_r31;
  
  uVar1 = FUN_1009c350(0x13e);
  if (uVar1 != 0) {
    ___ct__12BulletSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
    FUN_100a3200(uVar1);
    _SetAlwaysUpdates__5ThingFUc(uVar1,1);
    unaff_r31 = FUN_1009c350(0xb2);
    if (unaff_r31 != 0) {
      ___ct__17MissileControllerFv();
    }
    _SetController__5ThingFP10Controller(uVar1,unaff_r31);
    _AddAnimationResources__10ControllerFs(unaff_r31,param_2);
    _AddStateResources__10ControllerFs(unaff_r31,param_2);
  }
  for (sVar3 = 0; sVar3 < 0x31; sVar3 = sVar3 + 1) {
    uVar1 = FUN_1009c350(0x13e);
    if (uVar1 != 0) {
      ___ct__12BulletSpriteFv();
    }
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
      FUN_100a3200(uVar1);
      _SetAlwaysUpdates__5ThingFUc(uVar1,1);
      lVar2 = FUN_1009c350(0xb2);
      if (lVar2 != 0) {
        ___ct__17MissileControllerFv();
      }
      _SetController__5ThingFP10Controller(uVar1,lVar2);
      _AddAnimationResources__10ControllerFP10Controller(lVar2,unaff_r31);
      _AddStateResources__10ControllerFP10Controller(lVar2,unaff_r31);
    }
  }
  return;
}


// ==== .CheckRegistration__10SpriteGameFv @ 100299d0 ====

ulonglong .debug::_CheckRegistration__10SpriteGameFv(int param_1)

{
  short sVar1;
  ulonglong uVar2;
  
  uVar2 = 0;
  if (DAT_100b76b8 != 0) {
    uVar2 = _CheckSerialNumber__8GDCPrefsFv();
    if ((uVar2 & 0xff) == 0) {
      sVar1 = *(short *)(param_1 + 0x38) + -1;
      *(short *)(param_1 + 0x38) = sVar1;
      if (sVar1 < 1) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
        FUN_100a3200(param_1,0x353);
      }
    }
  }
  return uVar2;
}


// ==== .CheckState__10SpriteGameFs @ 10029a90 ====

void .debug::_CheckState__10SpriteGameFs(int param_1,undefined8 param_2)

{
  char cVar1;
  undefined1 auStack_320 [256];
  undefined1 auStack_220 [256];
  undefined1 auStack_120 [288];
  
  if ((short)param_2 == 0x353) {
    _CheckState__4GameFs();
  }
  else {
    cVar1 = _CheckRegistration__10SpriteGameFv();
    if (cVar1 == '\0') {
      DAT_100b7c64 = DAT_100b7c64 + 1;
      if (2 < DAT_100b7c64) {
        cVar1 = _DoRegisterDialog(auStack_320,auStack_220,auStack_120);
        if (*(int *)(param_1 + 0x16) != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          FUN_100a3200();
        }
        if (cVar1 == '\0') {
          _Terminate();
        }
        else if (DAT_100b76b8 != 0) {
          cVar1 = _GetInitialCD(1,0x100b025a,s_ToolBot_Power_Supply_100b0264);
          if (cVar1 == '\0') {
            _Terminate();
          }
          _Register__8GDCPrefsFPUcPUcPUc(DAT_100b76b8,auStack_320,auStack_220,auStack_120);
        }
      }
    }
    else {
      DAT_100b7c64 = 0;
    }
    _CheckState__4GameFs(param_1,param_2);
  }
  return;
}


// ==== .PrivateClearGame__10SpriteGameFv @ 10029bf0 ====

void .debug::_PrivateClearGame__10SpriteGameFv(void)

{
  return;
}


// ==== .DoClick__10SpriteGameF5Point @ 10029c30 ====

void .debug::_DoClick__10SpriteGameF5Point(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  char cVar2;
  undefined1 uVar3;
  undefined4 uStack0000001c;
  
  uVar1 = *(undefined4 *)(param_1 + 0x16);
  uStack0000001c = param_2;
  _MakePointScreenRelative(&uStack0000001c);
  cVar2 = _IsPointInView__9HalfSceneFP5Point(uVar1,&uStack0000001c);
  *(char *)(param_1 + 0xc) = cVar2;
  if (cVar2 == '\0') {
    uVar3 = _IsPointInRadar__9HalfSceneFP5Point(uVar1,&uStack0000001c);
    *(undefined1 *)(param_1 + 0xd) = uVar3;
  }
  _DoClick__4GameF5Point(param_1,uStack0000001c);
  return;
}


// ==== .SetupStationaryCamera__10SpriteGameFv @ 10029cf0 ====

void .debug::_SetupStationaryCamera__10SpriteGameFv(int param_1)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab174;
  if (*(int *)(param_1 + 0x12) != 0) {
    _SetController__5ThingFP10Controller(*(int *)(param_1 + 0x12),0);
    dVar2 = (double)*(float *)(puVar1 + 0x10);
    _MoveTo__5ThingFfff(dVar2,dVar2,dVar2,*(undefined4 *)(param_1 + 0x12));
    dVar2 = (double)*(float *)(puVar1 + 0x10);
    _RotateTo__5ThingFfff(dVar2,dVar2,dVar2,*(undefined4 *)(param_1 + 0x12));
  }
  return;
}


// ==== .SetupScene__10SpriteGameFv @ 10029db0 ====

void .debug::_SetupScene__10SpriteGameFv(int param_1)

{
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x16),*(undefined4 *)(param_1 + 0x1a),0x280,0x1e0);
  return;
}


// ==== .CreatePlayer__10SpriteGameFP6Camera @ 10029e20 ====

ulonglong .debug::_CreatePlayer__10SpriteGameFP6Camera(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  puVar1 = PTR_DAT_100ab174;
  uVar3 = ZEXT48(&_toc);
  uVar2 = FUN_1009c350(0x134);
  if (uVar2 != 0) {
    ___ct__10Sprite_gdcFv();
  }
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
    FUN_100a3200(uVar2,uVar3 - 0x21a3);
    _MoveTo__5ThingFfff((double)*(float *)(puVar1 + 0x54),(double)*(float *)(puVar1 + 0x58),
                        (double)*(float *)(puVar1 + 0x24),uVar2);
    _RotateTo__5ThingFfff
              ((double)*(float *)(puVar1 + 0x10),(double)*(float *)(puVar1 + 0x5c),
               (double)*(float *)(puVar1 + 0x10),uVar2);
    _BuildCollisionBox__5ThingFv(uVar2);
    _SetAlwaysInScene__5ThingFUc(uVar2,1);
    _SetAlwaysUpdates__5ThingFUc(uVar2,1);
    uVar3 = FUN_1009c350(0x8a);
    if (uVar3 != 0) {
      ___ct__14UI3DControllerFv();
    }
    if ((uVar3 & 0xffffffff) != 0) {
      _SetController__5ThingFP10Controller(uVar2,uVar3);
    }
  }
  uVar3 = FUN_1009c350(0xa6);
  if (uVar3 != 0) {
    ___ct__16CameraControllerFv();
  }
  if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(uVar3,uVar2);
    _FollowTargetFacing__16FollowControllerFUc(uVar3,1);
    _RotateAroundTarget__16FollowControllerFUc(uVar3,1);
    _SetFollowDistance__16FollowControllerFfff
              ((double)*(float *)(puVar1 + 0x10),(double)*(float *)(puVar1 + 0x1c),
               (double)*(float *)(puVar1 + 0x10),uVar3);
    _SetController__5ThingFP10Controller(param_2,uVar3);
    _SetAlwaysUpdates__5ThingFUc(param_2,1);
  }
  return uVar2;
}


// ==== .ShowAbout__10SpriteGameFPc @ 1002a010 ====

void .debug::_ShowAbout__10SpriteGameFPc(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  
  uVar1 = *(undefined4 *)(param_1 + 0x16);
  .glue::SetPt(param_1 + 0x22,0xffffffffffffffff,0xffffffffffffffff);
  *(undefined2 *)(param_1 + 0x2a) = 0;
  *(undefined4 *)(param_1 + 0x26) = 0;
  .glue::SetPt(param_1 + 0x30,0xffffffffffffffff,0xffffffffffffffff);
  *(undefined4 *)(param_1 + 0x34) = 0;
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
  FUN_100a3200(uVar1,param_2);
  _UseThing__5ThingFUc(*(undefined4 *)(param_1 + 0x12),0);
  if (*(int *)(param_1 + 0x25c) != 0) {
    _UseThing__5ThingFUc(*(int *)(param_1 + 0x25c),0);
  }
  _SetRadarState__9HalfSceneFUc(uVar1,0);
  _SetSceneState__9HalfSceneFUc(uVar1,0);
  _SetExtraPortState__9HalfSceneFUc(uVar1,0);
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x12),1);
  return;
}


// ==== .TestXhairs__10SpriteGameFP5Thing @ 1002a150 ====

void .debug::_TestXhairs__10SpriteGameFP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  puVar1 = PTR_DAT_100ab174;
  uVar2 = FUN_1009c350(0x11c);
  if (uVar2 != 0) {
    ___ct__10ForegroundFv();
  }
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
    FUN_100a3200(uVar2,0x52);
    _SetTransferMode__10BackgroundFs(uVar2,0x24);
    _SetAlwaysInScene__5ThingFUc(uVar2,1);
    _SetAlwaysUpdates__5ThingFUc(uVar2,1);
    _MoveTo__5ThingFfff((double)*(float *)(puVar1 + 0x60),(double)*(float *)(puVar1 + 100),
                        (double)*(float *)(puVar1 + 0x68),uVar2);
    uVar3 = FUN_1009c350(0xb4);
    if (uVar3 != 0) {
      ___ct__18UIXhairsControllerFv();
    }
    _SetController__5ThingFP10Controller(uVar2,uVar3);
    if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar3,param_2);
    }
  }
  return;
}


// ==== .BuildTrails__10SpriteGameFs @ 1002a290 ====

void .debug::_BuildTrails__10SpriteGameFs(undefined8 param_1,short param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  short sVar4;
  ulonglong uVar5;
  double dVar6;
  
  puVar1 = PTR_DAT_100ab174;
  uVar5 = 0;
  uVar2 = FUN_1009c350(0x134);
  if (uVar2 != 0) {
    ___ct__11TrailSpriteFv();
  }
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar2);
    _SetType__5ThingFs(uVar2,1);
    uVar5 = FUN_1009c350(0xaa);
    if (uVar5 != 0) {
      ___ct__15TrailControllerFv();
    }
    if ((uVar5 & 0xffffffff) != 0) {
      _SetController__5ThingFP10Controller(uVar2,uVar5);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar5,0);
      _FollowTargetFacing__16FollowControllerFUc(uVar5,1);
      _RotateAroundTarget__16FollowControllerFUc(uVar5,1);
      _FollowTargetPosition__16FollowControllerFUc(uVar5,1);
      dVar6 = (double)*(float *)(puVar1 + 0x10);
      _SetFollowDistance__16FollowControllerFfff(dVar6,dVar6,dVar6,uVar5);
      _AddAnimationResources__10ControllerFs(uVar5,0x10);
      _AddStateResources__10ControllerFs(uVar5,0x10);
    }
    _BuildCollisionBox__5ThingFv(uVar2);
  }
  for (sVar4 = 0; sVar4 < param_2; sVar4 = sVar4 + 1) {
    uVar2 = FUN_1009c350(0x134);
    if (uVar2 != 0) {
      ___ct__11TrailSpriteFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2);
      _SetType__5ThingFs(uVar2,1);
      uVar3 = FUN_1009c350(0xaa);
      if (uVar3 != 0) {
        ___ct__15TrailControllerFv();
      }
      if ((uVar3 & 0xffffffff) != 0) {
        _SetController__5ThingFP10Controller(uVar2,uVar3);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(uVar3,0);
        _FollowTargetFacing__16FollowControllerFUc(uVar3,1);
        _RotateAroundTarget__16FollowControllerFUc(uVar3,1);
        _FollowTargetPosition__16FollowControllerFUc(uVar3,1);
        dVar6 = (double)*(float *)(puVar1 + 0x10);
        _SetFollowDistance__16FollowControllerFfff(dVar6,dVar6,dVar6,uVar3);
        _AddAnimationResources__10ControllerFP10Controller(uVar3,uVar5);
        _AddStateResources__10ControllerFP10Controller(uVar3,uVar5);
      }
      _BuildCollisionBox__5ThingFv(uVar2);
    }
  }
  return;
}


// ==== .BuildSensors__10SpriteGameFs @ 1002a520 ====

void .debug::_BuildSensors__10SpriteGameFs(undefined8 param_1,short param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  short sVar4;
  double dVar5;
  
  puVar1 = PTR_DAT_100ab174;
  for (sVar4 = 0; sVar4 < param_2; sVar4 = sVar4 + 1) {
    uVar2 = FUN_1009c350(0x134);
    if (uVar2 != 0) {
      ___ct__12SensorSpriteFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2);
      _BuildCollisionBox__5ThingFv(uVar2);
      _SetAlwaysUpdates__5ThingFUc(uVar2,1);
      _SetAlwaysInScene__5ThingFUc(uVar2,1);
      _SetType__5ThingFs(uVar2,0x16);
      uVar3 = FUN_1009c350(0xa6);
      if (uVar3 != 0) {
        ___ct__16SensorControllerFv();
      }
      _SetController__5ThingFP10Controller(uVar2,uVar3);
      if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        FUN_100a3200(uVar3,0);
        _FollowTargetFacing__16FollowControllerFUc(uVar3,1);
        _RotateAroundTarget__16FollowControllerFUc(uVar3,1);
        _FollowTargetPosition__16FollowControllerFUc(uVar3,1);
        dVar5 = (double)*(float *)(puVar1 + 0x10);
        _SetFollowDistance__16FollowControllerFfff
                  (dVar5,dVar5,(double)*(float *)(puVar1 + 0x24),uVar3);
      }
    }
  }
  return;
}


// ==== .TestHorizon__10SpriteGameFP5Things @ 1002a6a0 ====

void .debug::_TestHorizon__10SpriteGameFP5Things
               (undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_5c;
  short local_30;
  short local_2e;
  
  _GetViewCenter__10SpriteGameFP5Point(param_1,&local_30);
  uVar1 = FUN_1009c350(0x11c);
  if (uVar1 != 0) {
    ___ct__13HorizonSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
    FUN_100a3200(uVar1,param_3);
    _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,(int)local_2e ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)(float)((double)CONCAT44(0x43300000,(int)local_30 ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)*(float *)(*(int *)(local_5c + -0x725c) + 0x30),uVar1);
    _BuildCollisionBox__5ThingFv(uVar1);
    uVar2 = FUN_1009c350(0xa6);
    if (uVar2 != 0) {
      ___ct__17HorizonControllerFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar2,param_2);
      _FollowTargetFacing__16FollowControllerFUc(uVar2,1);
      _FollowTargetPosition__16FollowControllerFUc(uVar2,0);
      _SetController__5ThingFP10Controller(uVar1,uVar2);
    }
  }
  return;
}


// ==== .TestCursor3dSprite__10SpriteGameFP5Thing @ 1002a820 ====

ulonglong .debug::_TestCursor3dSprite__10SpriteGameFP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  double dVar4;
  
  puVar1 = PTR_DAT_100ab174;
  uVar2 = FUN_1009c350(0x134);
  if (uVar2 != 0) {
    ___ct__10Sprite_gdcFv();
  }
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar2);
    dVar4 = (double)*(float *)(puVar1 + 0x10);
    _MoveTo__5ThingFfff(dVar4,dVar4,dVar4,uVar2);
    _BuildCollisionBox__5ThingFv(uVar2);
    _SetType__5ThingFs(uVar2,0x18);
    _SetPriority__5ThingFs(uVar2,2);
    _SetAlwaysInScene__5ThingFUc(uVar2,1);
    _SetAlwaysUpdates__5ThingFUc(uVar2,1);
    _SetCommand__5ThingFs(uVar2,0x321);
    uVar3 = FUN_1009c350(0xf0);
    if (uVar3 != 0) {
      ___ct__16UIGroundLocationFv();
    }
    if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar3,param_2);
      _FollowTargetFacing__16FollowControllerFUc(uVar3,1);
      _SetController__5ThingFP10Controller(uVar2,uVar3);
      _AddAnimationResources__10ControllerFPc(uVar3,s_Cursor_Control_100b0287);
      _AddStateResources__10ControllerFPc(uVar3,s_Cursor_Control_100b0287);
    }
  }
  return uVar2;
}


// ==== .TestBackHorizon__10SpriteGameFP5ThingPc @ 1002a9d0 ====

void .debug::_TestBackHorizon__10SpriteGameFP5ThingPc
               (undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_5c;
  short local_30;
  short local_2e;
  
  _GetExtraCenter__10SpriteGameFP5Point(param_1,&local_30);
  uVar1 = FUN_1009c350(0x11c);
  if (uVar1 != 0) {
    ___ct__13HorizonSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
    FUN_100a3200(uVar1,param_3);
    _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,(int)local_2e ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)(float)((double)CONCAT44(0x43300000,(int)local_30 ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)*(float *)(*(int *)(local_5c + -0x725c) + 0x30),uVar1);
    _BuildCollisionBox__5ThingFv(uVar1);
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
    FUN_100a3200(uVar1,10);
    uVar2 = FUN_1009c350(0xa6);
    if (uVar2 != 0) {
      ___ct__17HorizonControllerFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar2,param_2);
      _FollowTargetFacing__16FollowControllerFUc(uVar2,1);
      _FollowTargetPosition__16FollowControllerFUc(uVar2,0);
      _SetController__5ThingFP10Controller(uVar1,uVar2);
    }
  }
  return;
}


// ==== .TestBackHorizon__10SpriteGameFP5Things @ 1002ab70 ====

void .debug::_TestBackHorizon__10SpriteGameFP5Things
               (undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  ulonglong uVar2;
  int local_5c;
  short local_30;
  short local_2e;
  
  _GetExtraCenter__10SpriteGameFP5Point(param_1,&local_30);
  uVar1 = FUN_1009c350(0x11c);
  if (uVar1 != 0) {
    ___ct__13HorizonSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
    FUN_100a3200(uVar1,param_3);
    _MoveTo__5ThingFfff((double)(float)((double)CONCAT44(0x43300000,(int)local_2e ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)(float)((double)CONCAT44(0x43300000,(int)local_30 ^ 0x80000000) -
                                       **(double **)(local_5c + -0x7264)),
                        (double)*(float *)(*(int *)(local_5c + -0x725c) + 0x30),uVar1);
    _BuildCollisionBox__5ThingFv(uVar1);
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
    FUN_100a3200(uVar1,10);
    uVar2 = FUN_1009c350(0xa6);
    if (uVar2 != 0) {
      ___ct__17HorizonControllerFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar2,param_2);
      _FollowTargetFacing__16FollowControllerFUc(uVar2,1);
      _FollowTargetPosition__16FollowControllerFUc(uVar2,0);
      _SetController__5ThingFP10Controller(uVar1,uVar2);
    }
  }
  return;
}


// ==== .GetExtraCenter__10SpriteGameFP5Point @ 1002ad10 ====

void .debug::_GetExtraCenter__10SpriteGameFP5Point(undefined8 param_1,short *param_2)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int local_4c;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  uVar1 = _GetScene__4GameFv(DAT_100b7720);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
  uVar2 = FUN_100a3200(uVar1,8);
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar2,&local_20);
    param_2[1] = (short)(((int)local_1a - (int)local_1e) / 2);
    *param_2 = (short)(((int)local_1c - (int)local_20) / 2);
    if (*(char *)(local_4c + 0x5348) != '\0') {
      *param_2 = (short)((int)(((longlong)*param_2 & 0xffffffffU) >> 0x1f) + (int)*param_2 >> 1);
    }
  }
  return;
}


// ==== .MakeSelector__10SpriteGameFP5Thing @ 1002ae10 ====

int .debug::_MakeSelector__10SpriteGameFP5Thing(int param_1,longlong param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  double dVar3;
  int local_20;
  int local_1c [7];
  
  puVar1 = PTR_DAT_100ab174;
  if (param_2 != 0) {
    dVar3 = (double)*(float *)(PTR_DAT_100ab174 + 0x10);
    _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
              (dVar3,dVar3,dVar3,*(undefined4 *)(param_1 + 0xe),&local_20,local_1c,0x9c,0x2c);
    if (local_20 != 0) {
      _SetPriority__5ThingFs(local_20,0);
      _SetAlwaysUpdates__5ThingFUc(local_20,1);
      _SetAlwaysInScene__5ThingFUc(local_20,1);
      _SetPositioningMode__10BackgroundFs(local_20,0x21);
    }
    if (local_1c[0] != 0) {
      dVar3 = (double)*(float *)(puVar1 + 0x10);
      _SetFollowDistance__16FollowControllerFfff(dVar3,dVar3,dVar3);
    }
    uVar2 = _GetController__5ThingFv(param_2);
    if ((uVar2 & 0xffffffff) != 0) {
      _SetSelector__16UIGroundLocationFP5Thing(uVar2,local_20);
    }
  }
  return local_20;
}


// ==== .TrimImageFile__10SpriteGameFv @ 1002af50 ====

void .debug::_TrimImageFile__10SpriteGameFv(int param_1)

{
  short sVar4;
  undefined8 uVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined1 auStack_120 [4];
  undefined4 local_11c;
  undefined1 local_110 [6];
  undefined1 local_10a [66];
  undefined1 local_c8 [6];
  undefined1 local_c2 [66];
  char local_80 [128];
  
  *(undefined2 *)(param_1 + 0x48) = 4;
                    /* VCALL slot 0xa8: RestoreFontInfo | SelectCell | SetFilePaths */
  FUN_100a3200();
  FUN_1009dc40(local_80,0,0x58);
  _ErrorCodeAlert(0,&DAT_100b02a4);
  if (local_80[0] != '\0') {
    _PL_strcpy(local_c2,&DAT_100b02b6);
    _PL_strcat(local_c2,local_10a);
    sVar4 = .glue::FSpDelete(local_c8);
    if (sVar4 != 0) {
      if (sVar4 != -0x2b) {
        _ErrorTerminate(sVar4,&DAT_100b02bd);
      }
    }
    .glue::FSpGetFInfo(local_110,auStack_120);
    .glue::FSpCreateResFile(local_c8,local_11c,local_11c,0);
    sVar4 = .glue::ResError();
    if (sVar4 != 0) {
      _ErrorTerminate(sVar4,&DAT_100b02dc);
    }
    uVar1 = .glue::FSpOpenResFile(local_110,3);
    uVar2 = .glue::GetResource(0x23496d67,1000);
    .glue::DetachResource();
    .glue::CloseResFile(uVar1);
    if ((uVar2 & 0xffffffff) != 0) {
      uVar1 = .glue::FSpOpenResFile(local_c8,3);
      lVar3 = .glue::GetResource(0x23496d67,1000);
      if (lVar3 != 0) {
        .glue::RemoveResource();
        .glue::DisposeHandle(lVar3);
      }
      .glue::AddResource(uVar2,0x23496d67,1000,s_Trim_File_Could_Not_Be_Created_100b02dd + 0x1e);
      .glue::CloseResFile(uVar1);
    }
    _p2cstr(local_10a);
    uVar2 = _GetAnimWorld__9AnimWorldFPc(local_10a);
    _c2pstr(local_10a);
    if ((uVar2 & 0xffffffff) != 0) {
      _TrimPICTs__9AnimWorldFP6FSSpec(uVar2,local_c8);
    }
  }
  return;
}


// ==== .TestBullets__10SpriteGameFPcs @ 1002b200 ====

void .debug::_TestBullets__10SpriteGameFPcs(undefined8 param_1,undefined8 param_2,short param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  short sVar3;
  longlong unaff_r30;
  
  uVar1 = FUN_1009c350(0x13e);
  if (uVar1 != 0) {
    ___ct__12BulletSpriteFv();
  }
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1);
    _SetAlwaysUpdates__5ThingFUc(uVar1,1);
    unaff_r30 = FUN_1009c350(0x7a);
    if (unaff_r30 != 0) {
      ___ct__16BulletControllerFv();
    }
    _SetController__5ThingFP10Controller(uVar1,unaff_r30);
    _AddAnimationResources__10ControllerFPc(unaff_r30,param_2);
    _AddStateResources__10ControllerFPc(unaff_r30,param_2);
  }
  sVar3 = 0;
  while( true ) {
    if (param_3 + -1 <= (int)sVar3) break;
    uVar1 = FUN_1009c350(0x13e);
    if (uVar1 != 0) {
      ___ct__12BulletSpriteFv();
    }
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1);
      _SetAlwaysUpdates__5ThingFUc(uVar1,1);
      lVar2 = FUN_1009c350(0x7a);
      if (lVar2 != 0) {
        ___ct__16BulletControllerFv();
      }
      _SetController__5ThingFP10Controller(uVar1,lVar2);
      _AddAnimationResources__10ControllerFP10Controller(lVar2,unaff_r30);
      _AddStateResources__10ControllerFP10Controller(lVar2,unaff_r30);
    }
    sVar3 = sVar3 + 1;
  }
  return;
}


// ==== .ClearGameToFullScreen__10SpriteGameFv @ 1002b3b0 ====

void .debug::_ClearGameToFullScreen__10SpriteGameFv(int param_1)

{
  undefined *puVar1;
  undefined8 uVar2;
  
  puVar1 = PTR_DAT_100ab174;
  uVar2 = _CheckScreenMode__6WindowFs(DAT_100b7d90,4);
  FUN_100a3200(*(undefined4 *)(param_1 + 0x16),*(undefined4 *)(param_1 + 0x1a),(short)uVar2 * 0xa0,
               (short)uVar2 * 0x73);
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x16),0,0,uVar2);
  _SetScale((double)*(float *)puVar1,(double)*(float *)(puVar1 + 4),
            (double)*(float *)(puVar1 + 0x14));
  return;
}


// ==== .UseFullScreen__10SpriteGameFv @ 1002b4a0 ====

void .debug::_UseFullScreen__10SpriteGameFv(int param_1)

{
  undefined *puVar1;
  
  puVar1 = PTR_DAT_100ab174;
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x16),*(undefined4 *)(param_1 + 0x1a),0x280,0x1cc);
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x16),0,0,4);
  _SetScale((double)*(float *)puVar1,(double)*(float *)(puVar1 + 4),
            (double)*(float *)(puVar1 + 0x14));
  return;
}


// ==== .CreateStationaryPlayer__10SpriteGameFP6Camera @ 1002b560 ====

ulonglong .debug::_CreateStationaryPlayer__10SpriteGameFP6Camera
                    (undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  
  puVar1 = PTR_DAT_100ab174;
  uVar3 = ZEXT48(&_toc);
  uVar2 = FUN_1009c350(0x134);
  if (uVar2 != 0) {
    ___ct__10Sprite_gdcFv();
  }
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
    FUN_100a3200(uVar2,uVar3 - 0x21a3);
    _MoveTo__5ThingFfff((double)*(float *)(puVar1 + 0x54),(double)*(float *)(puVar1 + 0x58),
                        (double)*(float *)(puVar1 + 0x24),uVar2);
    _RotateTo__5ThingFfff
              ((double)*(float *)(puVar1 + 0x10),(double)*(float *)(puVar1 + 0x5c),
               (double)*(float *)(puVar1 + 0x10),uVar2);
    _BuildCollisionBox__5ThingFv(uVar2);
    _SetAlwaysInScene__5ThingFUc(uVar2,1);
    _SetAlwaysUpdates__5ThingFUc(uVar2,1);
    uVar3 = FUN_1009c350(0x8a);
    if (uVar3 != 0) {
      ___ct__22UIStationaryControllerFv();
    }
    if ((uVar3 & 0xffffffff) != 0) {
      _SetController__5ThingFP10Controller(uVar2,uVar3);
    }
  }
  uVar3 = FUN_1009c350(0xa6);
  if (uVar3 != 0) {
    ___ct__16CameraControllerFv();
  }
  if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(uVar3,uVar2);
    _FollowTargetFacing__16FollowControllerFUc(uVar3,1);
    _RotateAroundTarget__16FollowControllerFUc(uVar3,1);
    _SetFollowDistance__16FollowControllerFfff
              ((double)*(float *)(puVar1 + 0x10),(double)*(float *)(puVar1 + 0x1c),
               (double)*(float *)(puVar1 + 0x10),uVar3);
    _SetController__5ThingFP10Controller(param_2,uVar3);
    _SetAlwaysUpdates__5ThingFUc(param_2,1);
  }
  return uVar2;
}


// ==== .InitPages__10SpriteGameFv @ 1002b750 ====

void .debug::_InitPages__10SpriteGameFv(void)

{
  return;
}


// ==== .NoCameraUpdate__10SpriteGameFUl @ 1002b780 ====

void .debug::_NoCameraUpdate__10SpriteGameFUl(int param_1,undefined8 param_2)

{
  ulonglong uVar1;
  undefined8 uVar2;
  int local_3c;
  
  .glue::TickCount();
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
  FUN_100a3200(param_1);
  .glue::TickCount();
  .glue::TickCount();
  _UpdateThings__5ThingFUl(param_2);
  _NilCurrentThing__4GameFv(param_1);
  .glue::TickCount();
  .glue::TickCount();
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
  FUN_100a3200();
  _CheckForCollisions__5ThingFv();
  .glue::TickCount();
  .glue::TickCount();
  _BuildScene__5ThingFP6Camera(*(undefined4 *)(param_1 + 0x12));
  .glue::TickCount();
  .glue::TickCount();
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  FUN_100a3200();
  _RenderThings__5ThingFP6CameraUc(*(undefined4 *)(param_1 + 0x12),1);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200();
  .glue::TickCount();
  .glue::TickCount();
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x12),*(undefined1 *)(param_1 + 0x269));
  *(undefined1 *)(param_1 + 0x269) = 0;
  .glue::TickCount();
  uVar1 = .glue::FreeMem();
  if ((uVar1 & 0xffffffff) < 0x19001) {
    _ErrorTerminate(uVar1,s__Memory_Is_Dangerously_Low__Time_100b02fc);
  }
  if (*(char *)(local_3c + 0x5349) != '\0') {
    _ComputeAndDisplayFrameRate__10SpriteGameFv(param_1);
    _DrawNumber__6WindowFUlPc
              (*(undefined4 *)(param_1 + 0x1a),param_2,
               s__Memory_Is_Dangerously_Low__Time_100b02fc + 0x27);
    _ShowRaveDebugInfo__10SpriteGameFv(param_1);
    _DrawNumber__6WindowFUlPc
              (*(undefined4 *)(param_1 + 0x1a),uVar1,
               s_Could_Not_Allocate_Mirror_Camera_100b01bb + 0x21);
    uVar2 = .glue::MaxBlock();
    _DrawNumber__6WindowFUlPc(*(undefined4 *)(param_1 + 0x1a),uVar2,s_Max_Block__bytes__100b01f0);
    _DrawDebugThingInfo__6WindowFv(*(undefined4 *)(param_1 + 0x1a));
  }
  *(undefined1 *)(param_1 + 0xc) = 0;
  *(undefined1 *)(param_1 + 0xd) = 0;
  return;
}


// ==== .ComputeAndDisplayFrameRate__10SpriteGameFv @ 1002b9c0 ====

void .debug::_ComputeAndDisplayFrameRate__10SpriteGameFv(int param_1)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  double dVar4;
  int local_14c;
  undefined4 local_13c;
  undefined1 auStack_120 [288];
  
  iVar1 = .glue::TickCount();
  uVar3 = 0;
  *(int *)(param_1 + *(short *)(param_1 + 0x2f4) * 4 + 0x270) = iVar1 - *(int *)(param_1 + 0x2f0);
  *(int *)(param_1 + 0x2f0) = iVar1;
  *(ushort *)(param_1 + 0x2f4) = *(short *)(param_1 + 0x2f4) + 1U & 0x1f;
  iVar1 = param_1;
  for (sVar2 = 0; sVar2 < 0x20; sVar2 = sVar2 + 8) {
    uVar3 = uVar3 + *(int *)(iVar1 + 0x270) + *(int *)(iVar1 + 0x274) + *(int *)(iVar1 + 0x278) +
            *(int *)(iVar1 + 0x27c) + *(int *)(iVar1 + 0x280) + *(int *)(iVar1 + 0x284) +
            *(int *)(iVar1 + 0x288) + *(int *)(iVar1 + 0x28c);
    iVar1 = iVar1 + 0x20;
  }
  dVar4 = (double)(float)((*(double **)(local_14c + -0x7264))[1] /
                         (double)(float)((double)CONCAT44(0x43300000,uVar3 ^ 0x80000000) -
                                        **(double **)(local_14c + -0x7264)));
  local_13c = (undefined4)((ulonglong)dVar4 >> 0x20);
  FUN_100a05e0(auStack_120,s__s_____12_6f_100b0339,&DAT_100b0346,local_13c,
               (ulonglong)dVar4 & 0xffffffff);
  _DrawDebugString__6WindowFPc(*(undefined4 *)(param_1 + 0x1a),auStack_120);
  return;
}


// ==== .ShowRaveDebugInfo__10SpriteGameFv @ 1002bb30 ====

void .debug::_ShowRaveDebugInfo__10SpriteGameFv(void)

{
  return;
}


// ==== .CreateCursorSprite__10SpriteGameFv @ 1002bb70 ====

void .debug::_CreateCursorSprite__10SpriteGameFv(int param_1)

{
  int local_10;
  undefined1 auStack_c [12];
  
  _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
            ((double)*(float *)(PTR_DAT_100ab174 + 0x6c),(double)*(float *)(PTR_DAT_100ab174 + 0x6c)
             ,(double)*(float *)(PTR_DAT_100ab174 + 0x68),*(undefined4 *)(param_1 + 0xe),&local_10,
             auStack_c,0x89,0x51);
  if (local_10 != 0) {
    _SetAlwaysUpdates__5ThingFUc(local_10,1);
    _SetPositioningMode__10BackgroundFs(local_10,0);
    _SetTransferMode__10BackgroundFs(local_10,0x24);
  }
  return;
}
