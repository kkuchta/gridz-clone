// ==== .__ct__4GameFv @ 100262b0 ====

undefined4 * .debug::___ct__4GameFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0x91c;
  *(undefined2 *)(param_1 + 1) = 0x67;
  .glue::SetRect(param_1 + 0x10,0,0,0,0);
  *(undefined1 *)(param_1 + 0x95) = 0;
  *(undefined4 *)((int)param_1 + 0x12) = 0;
  *(undefined4 *)((int)param_1 + 0x16) = 0;
  *(undefined4 *)((int)param_1 + 0x1a) = 0;
  *(undefined4 *)((int)param_1 + 0xe) = 0;
  *(undefined1 *)((int)param_1 + 0x3e) = 0;
  *(undefined4 *)((int)param_1 + 0x1e) = 0;
  .glue::SetPt((int)param_1 + 0x22,0xffffffffffffffff,0xffffffffffffffff);
  *(undefined4 *)((int)param_1 + 0x26) = 0;
  *(undefined2 *)((int)param_1 + 0x2a) = 0;
  .glue::SetPt(param_1 + 0xc,0xffffffffffffffff,0xffffffffffffffff);
  param_1[0xd] = 0;
  _BuildMathTables();
  *(undefined2 *)(param_1 + 0xe) = 5;
  *(undefined4 *)((int)param_1 + 0x3a) = 0;
  *(undefined2 *)((int)param_1 + 0x4a) = 1;
  *(undefined2 *)(param_1 + 0x12) = 1;
  *(undefined1 *)(param_1 + 0x15) = 0;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 0xd) = 0;
  *(undefined1 *)((int)param_1 + 0x256) = 1;
  return param_1;
}


// ==== .__dt__4GameFv @ 100263d0 ====

undefined4 * .debug::___dt__4GameFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aff60;
    if (*(int *)((int)param_1 + 0x12) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)((int)param_1 + 0x12),1);
      *(undefined4 *)((int)param_1 + 0x12) = 0;
    }
    if (*(int *)((int)param_1 + 0x16) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)((int)param_1 + 0x16),1);
      *(undefined4 *)((int)param_1 + 0x16) = 0;
    }
    if (*(int *)((int)param_1 + 0x1a) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)((int)param_1 + 0x1a),1);
      *(undefined4 *)((int)param_1 + 0x1a) = 0;
    }
    if (DAT_100b76b0 != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(DAT_100b76b0,1);
      DAT_100b76b0 = 0;
    }
    if (param_1[0xb] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0xb],1);
      param_1[0xb] = 0;
    }
    _EndNetGame__4GameFv(param_1);
    if (DAT_100b76b8 != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(DAT_100b76b8,1);
      DAT_100b76b8 = 0;
    }
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .IGame__4GameFv @ 10026590 ====

void .debug::_IGame__4GameFv(int param_1)

{
  ulonglong uVar1;
  char cVar2;
  
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
  FUN_100a3200();
  uVar1 = FUN_1009c350(0x7e);
  if (uVar1 != 0) {
    ___ct__14GameControllerFv();
  }
  *(int *)(param_1 + 0x2c) = (int)uVar1;
  if ((uVar1 & 0xffffffff) != 0) {
    _SetGame__14GameControllerFP4Game(uVar1,param_1);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    cVar2 = FUN_100a3200(param_1);
    if (cVar2 != '\0') {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(param_1);
    }
  }
                    /* VCALL slot 0x64: DoTurnLeft | DoTurnRight | MoveTo | SetField |
                       SetRadarOffset | SetScene | SetupSoundSystem | ZMoveBy */
  FUN_100a3200(param_1);
  return;
}


// ==== .Setup__4GameFv @ 10026670 ====

undefined8 .debug::_Setup__4GameFv(int param_1)

{
  longlong lVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  _InitThings__5ThingFv();
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
  FUN_100a3200(param_1);
  lVar1 = FUN_1009c350(0x10);
  if (lVar1 != 0) {
    ___ct__5SceneFv();
  }
  *(int *)(param_1 + 0x16) = (int)lVar1;
  lVar1 = FUN_1009c350(0x3c);
  if (lVar1 != 0) {
    ___ct__9MacWindowFv();
  }
  *(int *)(param_1 + 0x1a) = (int)lVar1;
  lVar1 = FUN_1009c350(0x128);
  if (lVar1 != 0) {
    ___ct__6CameraFv();
  }
  *(int *)(param_1 + 0x12) = (int)lVar1;
  if (((*(int *)(param_1 + 0x1a) != 0) && (*(int *)(param_1 + 0x16) != 0)) &&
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
    uVar2 = 1;
  }
  return uVar2;
}


// ==== .Populate__4GameFv @ 100267e0 ====

void .debug::_Populate__4GameFv(int param_1)

{
  if (((*(int *)(param_1 + 0x1a) != 0) && (*(int *)(param_1 + 0x16) != 0)) &&
     (*(int *)(param_1 + 0x12) != 0)) {
    _AddClumps__4GameFv();
  }
  return;
}


// ==== .Invalidate__4GameFv @ 10026850 ====

void .debug::_Invalidate__4GameFv(int param_1)

{
  if (*(int *)(param_1 + 0x1a) != 0) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200();
  }
  return;
}


// ==== .Refresh__4GameFv @ 100268b0 ====

void .debug::_Refresh__4GameFv(int param_1)

{
  if (*(int *)(param_1 + 0x1a) != 0) {
                    /* VCALL slot 0x78: AddToScene | DoRandomMove | GetAnimationFrameCount |
                       HandleKeyDown | Refresh | StartPush */
    FUN_100a3200();
  }
  return;
}


// ==== .PrivateUpdate__4GameFUl @ 10026910 ====

void .debug::_PrivateUpdate__4GameFUl(int param_1,longlong param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  int local_3c;
  
  _UpdateThings__5ThingFUl(param_2);
  _NilCurrentThing__4GameFv(param_1);
  _CheckForCollisions__5ThingFv();
  _RenderThings__5ThingFP6CameraUc(*(undefined4 *)(param_1 + 0x12),1);
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x12),0);
  if (*(char *)(local_3c + 0x5349) != '\0') {
    lVar1 = .glue::TickCount();
    uVar2 = .glue::FreeMem();
    _DrawNumber__6WindowFUlPc(*(undefined4 *)(param_1 + 0x1a),uVar2,s_Free_Memory__bytes__100afff4);
    _DrawNumber__6WindowFUlPc
              (*(undefined4 *)(param_1 + 0x1a),lVar1 - param_2,s_Ticks_Per_Frame_100b0008);
    _DrawDebugThingInfo__6WindowFv(*(undefined4 *)(param_1 + 0x1a));
  }
  return;
}


// ==== .AddClumps__4GameFv @ 10026a20 ====

void .debug::_AddClumps__4GameFv(void)

{
  return;
}


// ==== .BuildBeacons__4GameFP5ThingP5RwV3ds @ 10026a50 ====

void .debug::_BuildBeacons__4GameFP5ThingP5RwV3ds(void)

{
  return;
}


// ==== .BuildCourse__4GameFP5Thing @ 10026a90 ====

void .debug::_BuildCourse__4GameFP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined1 local_d0 [60];
  undefined1 local_94 [148];
  
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(param_1,param_2,local_d0,5);
  FUN_100a3200(param_1,param_2,local_94,2);
  return;
}


// ==== .BuildCheckPoints__4GameFP5ThingP5RwV3ds @ 10026ba0 ====

void .debug::_BuildCheckPoints__4GameFP5ThingP5RwV3ds(void)

{
  return;
}


// ==== .BuildCourse2__4GameFP5Thing @ 10026be0 ====

void .debug::_BuildCourse2__4GameFP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined1 local_c0 [192];
  
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(param_1,param_2,local_c0,4);
  return;
}


// ==== .AboutGame__4GameFv @ 10026c90 ====

void .debug::_AboutGame__4GameFv(void)

{
  uint *puVar1;
  int local_3c;
  
  puVar1 = (uint *).glue::GetResource(0x76657273,1);
  if (puVar1 == (uint *)0x0) {
    .glue::ParamText(0x100b0019,0x100b001b,0x100b0023,0x100b0026);
  }
  else {
    .glue::HLock();
    if (*(int *)(local_3c + 0x52e8) == 0) {
      .glue::ParamText((ulonglong)*puVar1 + 6,0x100b0018,0x100b0018,0x100b0018);
    }
    else {
      _DisplayRegistration__8GDCPrefsFPUc(*(int *)(local_3c + 0x52e8),(ulonglong)*puVar1 + 6);
    }
    .glue::HUnlock(puVar1);
  }
  _DoAboutDialog();
  return;
}


// ==== .CheckClickedThing__4GameFP5ThingP4Rect @ 10026d80 ====

undefined8
.debug::_CheckClickedThing__4GameFP5ThingP4Rect(int param_1,ulonglong param_2,undefined2 *param_3)

{
  undefined4 uVar1;
  char cVar3;
  short sVar2;
  char cVar4;
  undefined8 uVar5;
  undefined4 local_30;
  undefined2 local_2c;
  undefined2 local_2a;
  
  uVar5 = 0;
  if (*(char *)(param_1 + 0x3e) == '\0') {
    if (*(char *)(param_1 + 0xc) == '\0') goto LAB_10026f48;
    if (*(short *)(param_1 + 0x24) == -1) goto LAB_10026f48;
    if (*(short *)(param_1 + 0x22) == -1) goto LAB_10026f48;
  }
  if ((param_2 & 0xffffffff) != 0) {
    cVar3 = _IsClickable__5ThingFv(param_2);
    if (cVar3 != '\0') {
      if (*(char *)(param_1 + 0x3e) == '\0') {
        cVar3 = .glue::PtInRect(*(undefined4 *)(param_1 + 0x22),param_3);
        if (cVar3 != '\0') {
          *(undefined1 *)(param_1 + 0x3e) = 1;
          uVar5 = 1;
          *(int *)(param_1 + 0x26) = (int)param_2;
          *(undefined2 *)(param_1 + 0x40) = *param_3;
          *(undefined2 *)(param_1 + 0x42) = param_3[1];
          *(undefined2 *)(param_1 + 0x44) = param_3[2];
          *(undefined2 *)(param_1 + 0x46) = param_3[3];
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(param_2,0x579);
        }
      }
      else if ((ulonglong)*(uint *)(param_1 + 0x26) == (param_2 & 0xffffffff)) {
        _GetCurrentMouseLoc__4GameFv(&local_2c,param_1);
        local_30 = CONCAT22(local_2c,local_2a);
        _IsPointInView__9HalfSceneFP5Point(*(undefined4 *)(param_1 + 0x16),&local_30);
        cVar3 = .glue::PtInRect(local_30,param_1 + 0x40);
        if (cVar3 == '\0') {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x26),0x57a);
        }
        else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x26),0x579);
        }
        sVar2 = _GetCommand__5ThingFv(*(undefined4 *)(param_1 + 0x26));
        if (sVar2 < 0) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x26),0x579);
          *(undefined1 *)(param_1 + 0x3e) = 0;
        }
        else {
          cVar4 = .glue::StillDown();
          if (cVar4 == '\0') {
            *(undefined1 *)(param_1 + 0x3e) = 0;
            if (cVar3 == '\0') {
              *(undefined4 *)(param_1 + 0x26) = 0;
            }
          }
        }
      }
    }
  }
LAB_10026f48:
  cVar3 = _IsClickable__5ThingFv(param_2);
  if (cVar3 != '\0') {
    uVar1 = *(undefined4 *)(param_1 + 0x30);
    _IsPointInView__9HalfSceneFP5Point(*(undefined4 *)(param_1 + 0x16),&local_30);
    cVar3 = .glue::PtInRect(uVar1,param_3);
    if (cVar3 != '\0') {
      *(int *)(param_1 + 0x34) = (int)param_2;
    }
  }
  return uVar5;
}


// ==== .DoClick__4GameF5Point @ 10026ff0 ====

void .debug::_DoClick__4GameF5Point(int param_1,undefined4 param_2)

{
  undefined2 uStack0000001c;
  undefined2 uStack0000001e;
  
  uStack0000001e = (undefined2)param_2;
  if (*(int *)(param_1 + 0x2c) != 0) {
    uStack0000001c = (undefined2)((uint)param_2 >> 0x10);
    *(undefined2 *)(param_1 + 0x22) = uStack0000001c;
    *(undefined2 *)(param_1 + 0x24) = uStack0000001e;
    _uStack0000001c = param_2;
    _CheckState__10ControllerFs(*(undefined4 *)(param_1 + 0x2c),0x321);
  }
  return;
}


// ==== .Update__4GameFv @ 10027070 ====

void .debug::_Update__4GameFv(int param_1)

{
  int iVar2;
  undefined8 uVar1;
  undefined2 uVar3;
  
  if (*(char *)(param_1 + 0x254) == '\0') {
    if ((*(int *)(param_1 + 0x16) != 0) && (*(int *)(param_1 + 0x12) != 0)) {
      _ClearDebugInfo__6WindowFv(*(undefined4 *)(param_1 + 0x1a));
                    /* VCALL slot 0x9c: SetTexture | TestHorizon | UpdatePalette */
      FUN_100a3200();
      _GetInputs__4GameFv(param_1);
      iVar2 = _GetCurrentKeyboardSnapShot();
      uVar1 = _GetGameTime__4GameFv(param_1);
      FUN_100a3200(param_1,uVar1);
      if ((*(int *)(param_1 + 0x26) != 0) && (*(char *)(param_1 + 0x3e) == '\0')) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        uVar3 = FUN_100a3200();
        *(undefined2 *)(param_1 + 0x2a) = uVar3;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x26),0x57b);
        *(undefined4 *)(param_1 + 0x26) = 0;
      }
      if (*(short *)(param_1 + 0x2a) != 0) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
        FUN_100a3200(param_1);
      }
      .glue::SetPt(param_1 + 0x22,0xffffffffffffffff,0xffffffffffffffff);
      *(undefined2 *)(param_1 + 0x2a) = 0;
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
      FUN_100a3200(param_1,param_1 + 0x30);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x1a),param_1 + 0x30);
      _MakePointScreenRelative(param_1 + 0x30);
      if (*(char *)(iVar2 + 6) < '\0') {
        if (((*(byte *)(iVar2 + 7) & 1) != 0) && ((*(byte *)(iVar2 + 2) >> 4 & 1) != 0)) {
          _SetRealTimeMode__FUc(0);
        }
      }
    }
  }
  else {
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
    FUN_100a3200();
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200(param_1);
  }
  return;
}


// ==== .ZProcessCommand__4GameFs @ 10027270 ====

void .debug::_ZProcessCommand__4GameFs(void)

{
  return;
}


// ==== .GetScene__4GameFv @ 100272a0 ====

undefined4 .debug::_GetScene__4GameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x16);
}


// ==== .SetupCollider__4GameFv @ 100272d0 ====

void .debug::_SetupCollider__4GameFv(void)

{
  ulonglong uVar1;
  
  if (DAT_100b76b0 == 0) {
    uVar1 = FUN_1009c350(0x1000c);
    if (uVar1 != 0) {
      ___ct__8ColliderFv();
    }
    DAT_100b76b0 = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1);
    }
  }
  return;
}


// ==== .InitMaker__4GameFv @ 10027380 ====

void .debug::_InitMaker__4GameFv(int param_1)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong uVar3;
  
  uVar1 = ZEXT48(&_toc);
  if (*(int *)(param_1 + 0xe) == 0) {
    uVar3 = FUN_1009c350(0x14);
    if (uVar3 != 0) {
      ___ct__5MakerFv();
    }
    *(int *)(param_1 + 0xe) = (int)uVar3;
    if ((uVar3 & 0xffffffff) == 0) {
      _ErrorTerminate(0,uVar1 - 0x23a2);
    }
    else {
      _Init__5MakerFv(uVar3);
      iVar2 = (int)uVar1;
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x9c,*(undefined4 *)(iVar2 + -0x781c));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x9d,*(undefined4 *)(iVar2 + -0x7820));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x89,*(undefined4 *)(iVar2 + -0x7824));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x92,*(undefined4 *)(iVar2 + -0x7828));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x28,*(undefined4 *)(iVar2 + -0x782c));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),6,*(undefined4 *)(iVar2 + -0x7830));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x25,*(undefined4 *)(iVar2 + -0x7834));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x2a,*(undefined4 *)(iVar2 + -0x7838));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0xb,*(undefined4 *)(iVar2 + -0x783c));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x36,*(undefined4 *)(iVar2 + -0x7840));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),99,*(undefined4 *)(iVar2 + -0x7844));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x40,*(undefined4 *)(iVar2 + -0x7848));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x5e,*(undefined4 *)(iVar2 + -0x784c));
      _AddClassType__5MakerFsPFP9WorldItem_P9GDCObject
                (*(undefined4 *)(param_1 + 0xe),0x51,*(undefined4 *)(iVar2 + -0x7850));
    }
  }
  return;
}


// ==== .DoMethod__4GameFUlUl @ 10027550 ====

void .debug::_DoMethod__4GameFUlUl(void)

{
  return;
}


// ==== .GetCurrentMouseLoc__4GameFv @ 10027580 ====

void .debug::_GetCurrentMouseLoc__4GameFv(undefined4 *param_1,int param_2)

{
  *param_1 = *(undefined4 *)(param_2 + 0x30);
  return;
}


// ==== .NilCurrentThing__4GameFv @ 100275c0 ====

void .debug::_NilCurrentThing__4GameFv(int param_1)

{
  *(undefined4 *)(param_1 + 0x34) = 0;
  return;
}


// ==== .GetLastClickLoc__4GameFv @ 10027600 ====

void .debug::_GetLastClickLoc__4GameFv(undefined4 *param_1,int param_2)

{
  *param_1 = *(undefined4 *)(param_2 + 0x22);
  return;
}


// ==== .GetCurrentThing__4GameFv @ 10027640 ====

undefined4 .debug::_GetCurrentThing__4GameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x34);
}


// ==== .CheckState__4GameFs @ 10027680 ====

void .debug::_CheckState__4GameFs(int param_1,short param_2)

{
  if ((*(int *)(param_1 + 0x2c) != 0) && (param_2 != 1)) {
    _CheckState__10ControllerFs();
  }
  return;
}


// ==== .InitPreferences__4GameFv @ 100276f0 ====

undefined8 .debug::_InitPreferences__4GameFv(void)

{
  ulonglong uVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  undefined8 uVar4;
  uint local_3c;
  
  uVar4 = 0;
  if (DAT_100b76b8 == 0) {
    uVar1 = FUN_1009c350(0x52);
    if (uVar1 != 0) {
      ___ct__8GDCPrefsFv();
    }
    DAT_100b76b8 = (int)uVar1;
    if ((uVar1 & 0xffffffff) != 0) {
      uVar4 = _ReadPrefs__8GDCPrefsFv(uVar1);
      if ((short)uVar4 != 0) {
        if (DAT_100b76b8 != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(DAT_100b76b8,1);
        }
        DAT_100b76b8 = 0;
      }
    }
  }
  if (DAT_100b76b8 == 0) {
    uVar2 = .glue::MemError();
    _ErrorTerminate(uVar2,(ulonglong)local_3c - 0x2370);
  }
  _UseArrowCursor();
  _ChooseScreen();
  _SetUpCursors(0x1965,0);
  if ((DAT_100b76b8 != 0) && (DAT_100b7724 != 0)) {
    uVar3 = _GetEffectVolume__8GDCPrefsFv();
    _SetEffectVolume__11SoundSystemFs(DAT_100b7724,uVar3);
    uVar3 = _GetMidiVolume__8GDCPrefsFv(DAT_100b76b8);
    _SetMusicVolume__11SoundSystemFs(DAT_100b7724,uVar3);
  }
  return uVar4;
}


// ==== .StartNetGame__4GameFv @ 10027870 ====

undefined8 .debug::_StartNetGame__4GameFv(int param_1)

{
  ulonglong uVar1;
  int *piVar3;
  undefined8 uVar2;
  uint local_3c;
  
  _EndNetGame__4GameFv();
  uVar1 = FUN_1009c350(0x3c8);
  if (uVar1 != 0) {
    ___ct__7NetGameFv();
  }
  *(int *)(param_1 + 0x3a) = (int)uVar1;
  if ((uVar1 & 0xffffffff) == 0) {
    uVar2 = .glue::MemError();
  }
  else {
    piVar3 = (int *).glue::GetResource(0x76657273,2);
    if (piVar3 == (int *)0x0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      uVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3a),(ulonglong)local_3c - 0x234f);
    }
    else {
      .glue::HLock();
      uVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3a),
                           (byte *)(*piVar3 + 6) + *(byte *)(*piVar3 + 6) + 1);
      .glue::HUnlock(piVar3);
    }
    if ((short)uVar2 != 0) {
      _EndNetGame__4GameFv(param_1);
    }
  }
  return uVar2;
}


// ==== .EndNetGame__4GameFv @ 100279b0 ====

undefined8 .debug::_EndNetGame__4GameFv(int param_1)

{
  if (*(int *)(param_1 + 0x3a) != 0) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(*(int *)(param_1 + 0x3a),1);
    *(undefined4 *)(param_1 + 0x3a) = 0;
    _SetObjectIDMask__9GDCObjectFs(0x7fff);
  }
  return 0;
}


// ==== .GetNetGame__4GameFv @ 10027a40 ====

undefined4 .debug::_GetNetGame__4GameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x3a);
}


// ==== .ReadObjectsFromFile__4GameFPc @ 10027a70 ====

void .debug::_ReadObjectsFromFile__4GameFPc(void)

{
  return;
}


// ==== .GetController__4GameFv @ 10027ab0 ====

undefined4 .debug::_GetController__4GameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x2c);
}


// ==== .GetCamera__4GameFv @ 10027af0 ====

undefined4 .debug::_GetCamera__4GameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x12);
}


// ==== .GetArtFiles__4GameFv @ 10027b20 ====

undefined2 .debug::_GetArtFiles__4GameFv(int param_1)

{
  return (short)*(undefined4 *)(param_1 + 0x4c);
}


// ==== .GetControlFiles__4GameFv @ 10027b60 ====

undefined2 .debug::_GetControlFiles__4GameFv(int param_1)

{
  return (short)*(undefined4 *)(param_1 + 0x50);
}


// ==== .SetupSoundSystem__4GameFv @ 10027ba0 ====

void .debug::_SetupSoundSystem__4GameFv(void)

{
  return;
}


// ==== .HandleOptionMenu__4GameFs @ 10027bd0 ====

void .debug::_HandleOptionMenu__4GameFs(void)

{
  return;
}


// ==== .GetOptionValue__4GameFv @ 10027c00 ====

undefined8 .debug::_GetOptionValue__4GameFv(void)

{
  return 1;
}


// ==== .HandleOptionMenu__4GameFsUc @ 10027c40 ====

void .debug::_HandleOptionMenu__4GameFsUc(void)

{
  return;
}


// ==== .SetPaused__4GameFUc @ 10027c80 ====

void .debug::_SetPaused__4GameFUc(int param_1,char param_2)

{
  if (DAT_100b7724 != 0) {
    if (param_2 == '\0') {
      _UnPauseISp();
      _ResumeSoundSystem__11SoundSystemFv(DAT_100b7724);
    }
    else {
      _PauseISp();
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      FUN_100a3200();
    }
  }
  *(char *)(param_1 + 0x254) = param_2;
  return;
}


// ==== .GetDemoGame__4GameFv @ 10027d40 ====

undefined1 .debug::_GetDemoGame__4GameFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x255);
}


// ==== .IsGamePaused__4GameFv @ 10027d70 ====

undefined1 .debug::_IsGamePaused__4GameFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x254);
}


// ==== .GetMaker__4GameFv @ 10027da0 ====

undefined4 .debug::_GetMaker__4GameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xe);
}


// ==== .ShowPausedMessage__4GameFv @ 10027dd0 ====

void .debug::_ShowPausedMessage__4GameFv(void)

{
  return;
}


// ==== .HandleKeyDown__4GameFcc @ 10027e10 ====

void .debug::_HandleKeyDown__4GameFcc(void)

{
  return;
}


// ==== .GetGameTime__4GameFv @ 10027e40 ====

void .debug::_GetGameTime__4GameFv(int param_1)

{
  if (*(int *)(param_1 + 0x3a) == 0) {
    .glue::TickCount();
  }
  else {
    _GetNetGameTime__7NetGameFv();
  }
  return;
}


// ==== .UpdateNetwork__4GameFv @ 10027eb0 ====

void .debug::_UpdateNetwork__4GameFv(int param_1)

{
  if (*(int *)(param_1 + 0x3a) != 0) {
    _SendNetTime__7NetGameFv();
    _CheckNetGame__7NetGameFv(*(undefined4 *)(param_1 + 0x3a));
  }
  return;
}


// ==== .SetNetworkPause__4GameFUc @ 10027f30 ====

void .debug::_SetNetworkPause__4GameFUc(int param_1,undefined1 param_2)

{
  if (*(int *)(param_1 + 0x3a) != 0) {
    _SendShortMessage__7NetGameFss(*(int *)(param_1 + 0x3a),0x22,param_2);
  }
  return;
}


// ==== .ShowChatMessage__4GameFPUc @ 10027fa0 ====

void .debug::_ShowChatMessage__4GameFPUc(void)

{
  return;
}


// ==== .HandleISpEvents__4GameFPUc @ 10027fe0 ====

void .debug::_HandleISpEvents__4GameFPUc(void)

{
  return;
}


// ==== .HandleISpEvent__4GameFPUcP14ISpElementInfoP15ISpElementEvent @ 10028020 ====

void .debug::_HandleISpEvent__4GameFPUcP14ISpElementInfoP15ISpElementEvent(void)

{
  return;
}


// ==== .GetInputs__4GameFv @ 10028080 ====

undefined8 .debug::_GetInputs__4GameFv(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = _KeyboardSnapShot();
  _HandleISpEvents__4GameFPUc(param_1,uVar1);
  return uVar1;
}


// ==== .CheckISpStates__4GameFPUc @ 10028100 ====

void .debug::_CheckISpStates__4GameFPUc(void)

{
  return;
}


// ==== .SetupISp__4GameFv @ 10028130 ====

void .debug::_SetupISp__4GameFv(undefined8 param_1)

{
  char cVar1;
  
  cVar1 = _IsISpInstalled();
  if (cVar1 != '\0') {
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
    FUN_100a3200(param_1);
  }
  return;
}


// ==== .SetupISpNeeds__4GameFv @ 100281a0 ====

void .debug::_SetupISpNeeds__4GameFv(void)

{
  return;
}


// ==== .GetMousePosition__4GameFP5Point @ 100281d0 ====

void .debug::_GetMousePosition__4GameFP5Point(undefined8 param_1,undefined8 param_2)

{
  .glue::GetMouse(param_2);
  return;
}


// ==== .SetCursorVisible__4GameFUc @ 10028230 ====

void .debug::_SetCursorVisible__4GameFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x256) = param_2;
  return;
}
