// ==== .__ct__21RobotWorkerControllerFv @ 10064ff0 ====

int * .debug::___ct__21RobotWorkerControllerFv(int *param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  undefined **ppuVar6;
  
  puVar5 = PTR_DAT_100ab284;
  ppuVar6 = &_toc;
  ___ct__16FollowControllerFv();
  uVar1 = *(undefined4 *)puVar5;
  *param_1 = (int)(ppuVar6 + 0x21a);
  iVar2 = *(int *)(puVar5 + 4);
  iVar3 = *(int *)(puVar5 + 8);
  *(int *)((int)param_1 + 0x72) = (int)*(short *)((int)param_1 + 6);
  iVar4 = *(int *)(puVar5 + 0xc);
  *(undefined4 *)((int)param_1 + 0xa6) = 0;
  *(undefined2 *)((int)param_1 + 0xaa) = 0;
  param_1[0x2d] = 0;
  *(undefined2 *)((int)param_1 + 0x16a) = 0;
  *(undefined2 *)(param_1 + 0x5a) = 0x14;
  *(undefined4 *)((int)param_1 + 0xce) = uVar1;
  *(undefined1 *)(param_1 + 0x33) = 0;
  *(undefined1 *)((int)param_1 + 0xcd) = 0;
  param_1[0x31] = iVar2;
  param_1[0x32] = iVar3;
  *(undefined2 *)(param_1 + 0x2b) = 0;
  *(undefined2 *)((int)param_1 + 0xae) = 0;
  param_1[0x2c] = 0;
  param_1[0x56] = 0;
  param_1[0x2e] = 900;
  param_1[0x2f] = iVar4;
  *(undefined1 *)((int)param_1 + 0x156) = 0;
  *(int *)((int)param_1 + 0x14e) = iVar2;
  *(int *)((int)param_1 + 0x14a) = iVar2;
  *(int *)((int)param_1 + 0x152) = iVar2;
  _ClearObstacles__21RobotWorkerControllerFv(param_1);
  *(undefined1 *)(param_1 + 0x5b) = 0;
  *(undefined4 *)((int)param_1 + 0x16e) = 0;
  return param_1;
}


// ==== .__dt__21RobotWorkerControllerFv @ 10065100 ====

undefined4 * .debug::___dt__21RobotWorkerControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2c38;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__21RobotWorkerControllerFP9WorldItem @ 100651a0 ====

longlong .debug::_MakeObject__21RobotWorkerControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x172);
  if (lVar1 != 0) {
    ___ct__21RobotWorkerControllerFv();
  }
  return lVar1;
}


// ==== .PrivateChange__21RobotWorkerControllerFP5Thing @ 10065230 ====

bool .debug::_PrivateChange__21RobotWorkerControllerFP5Thing(int param_1,int param_2)

{
  int iVar1;
  longlong lVar2;
  char cVar4;
  short sVar3;
  bool bVar5;
  
  if (param_2 == 0) {
    bVar5 = false;
  }
  else if ((*(char *)(param_1 + 0x16c) == '\0') || (DAT_100b77c4 == 0)) {
    if (DAT_100b8a5c == 0) {
      bVar5 = false;
    }
    else {
                    /* VCALL slot 0x60: AddToSceneAGL | CheckTileOwner | DoTurnRight | DrawDebugInfo
                       | MakeColorTable | ReadObjectsFromFile | SetConsoleState */
      cVar4 = FUN_100a3200(param_1);
      bVar5 = cVar4 == '\0';
      if (bVar5) {
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
        FUN_100a3200(param_1);
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
        FUN_100a3200(param_1);
        sVar3 = *(short *)(param_1 + 0xac) - (short)DAT_100b8a5c;
        *(short *)(param_1 + 0xac) = sVar3;
        if (sVar3 < 1) {
          *(undefined2 *)(param_1 + 0xac) = 0;
          _CheckState__10ControllerFs(param_1,0x83b);
        }
        _CheckState__10ControllerFs(param_1,0x837);
        if (*(short *)(param_1 + 6) != -1) {
          _ApplyPush__21RobotWorkerControllerFv(param_1);
          lVar2 = (ulonglong)*(uint *)(param_1 + 0xa6) - (ulonglong)DAT_100b8a5c;
          *(int *)(param_1 + 0xa6) = (int)lVar2;
          if (lVar2 < 1) {
            *(undefined4 *)(param_1 + 0xa6) = 0;
            _CheckState__10ControllerFs(param_1,0x836);
          }
          lVar2 = (ulonglong)*(uint *)(param_1 + 0xb8) - (ulonglong)DAT_100b8a5c;
          *(int *)(param_1 + 0xb8) = (int)lVar2;
          if (lVar2 < 1) {
            _CheckState__10ControllerFs(param_1,0x82b);
          }
        }
        _LimitMotion__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
      }
      _ClearObstacles__21RobotWorkerControllerFv(param_1);
      iVar1 = DAT_100b77c4;
      if ((DAT_100b77c4 != 0) && (cVar4 = _IsAboutToPulse__7NetGameFv(DAT_100b77c4), cVar4 != '\0'))
      {
        _EncodeAndSendState__12GridzNetGameFP5Things
                  (iVar1,*(undefined4 *)(param_1 + 0xc),*(undefined2 *)(param_1 + 6));
      }
    }
  }
  else {
    _DecodeState__12GridzNetGameFP5ThingUl
              (DAT_100b77c4,*(undefined4 *)(param_1 + 0xc),*(undefined4 *)(param_1 + 0x16e));
    *(undefined4 *)(param_1 + 0x16e) = 0;
    bVar5 = true;
  }
  return bVar5;
}


// ==== .HomeIn__21RobotWorkerControllerFP5Thingf @ 10065460 ====

undefined8
.debug::_HomeIn__21RobotWorkerControllerFP5Thingf(undefined8 param_1,int param_2,undefined8 param_3)

{
  undefined8 uVar1;
  undefined1 auStack_30 [48];
  
  uVar1 = 0;
  _CheckTarget__21RobotWorkerControllerFv();
  if (*(int *)(param_2 + 0x7e) != 0) {
    _GetPosition__5ThingFP5RwV3d(*(int *)(param_2 + 0x7e),auStack_30);
    uVar1 = _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df(param_1,param_2,param_3,auStack_30);
  }
  return uVar1;
}


// ==== .LimitMotion__21RobotWorkerControllerFP5Thing @ 10065530 ====

void .debug::_LimitMotion__21RobotWorkerControllerFP5Thing(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  int local_7c;
  undefined2 local_50;
  undefined2 local_4e;
  float local_4c;
  float local_48;
  float local_44;
  float local_40 [2];
  float local_38;
  float local_34 [2];
  float local_2c;
  float local_28 [2];
  float local_20;
  float local_1c [2];
  float local_14;
  
  _AdjustLimitsForCurrentTile__11PieceSpriteFv(param_2);
  _GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d(param_2,local_40,local_34);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
  FUN_100a3200(param_2);
  _GetPosition__5ThingFP5RwV3d(param_2,&local_4c);
  _GetBoundingBox__5ThingFP5RwV3dP5RwV3d(param_2,local_28,local_1c);
  if (local_28[0] < local_40[0]) {
    local_4c = local_4c + (local_40[0] - local_28[0]);
  }
  if (local_34[0] < local_1c[0]) {
    local_4c = local_4c - (local_1c[0] - local_34[0]);
  }
  if (local_20 < local_38) {
    local_44 = local_44 + (local_38 - local_20);
  }
  if (local_2c < local_14) {
    local_44 = local_44 - (local_14 - local_2c);
  }
  _World2Tile(&local_4c,&local_50,&local_4e);
  sVar1 = _GetOwner__11PieceSpriteFv(param_2);
  sVar2 = _GetTileOwner__5BoardFll(*(undefined4 *)(local_7c + 0x66ec),local_50,local_4e);
  if ((sVar2 == 0) || (sVar2 == sVar1)) {
    _MoveTo__5ThingFfff((double)local_4c,(double)local_48,(double)local_44,param_2);
  }
  _BuildCollisionBox__5ThingFv(param_2);
  return;
}


// ==== .IsPinned__21RobotWorkerControllerFP5Thing @ 100656f0 ====

undefined8 .debug::_IsPinned__21RobotWorkerControllerFP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined8 uVar2;
  float local_30 [2];
  float local_28;
  undefined1 auStack_24 [36];
  
  puVar1 = PTR_DAT_100ab284;
  uVar2 = 0;
  _GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d(param_2,local_30,auStack_24);
  _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_24,local_30,local_30);
  if ((local_30[0] < *(float *)(puVar1 + 0x10)) && (local_28 < *(float *)(puVar1 + 0x10))) {
    uVar2 = 1;
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200(param_2);
  }
  return uVar2;
}


// ==== .DoMethod__21RobotWorkerControllerFUlUl @ 100657d0 ====

void .debug::_DoMethod__21RobotWorkerControllerFUlUl
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  short sVar1;
  int iVar2;
  undefined1 auStack_20 [4];
  undefined4 local_1c;
  
  iVar2 = (int)param_2;
  if (iVar2 == 0x7d3) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200();
    return;
  }
  if (iVar2 < 0x7d3) {
    if (iVar2 == 0x7c8) {
LAB_10065878:
      _GetRotation__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_20);
      *(undefined4 *)(param_1 + 0xc0) = local_1c;
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
      FUN_100a3200(param_1,param_3);
      return;
    }
    if (iVar2 < 0x7c8) {
      if (iVar2 == 0x1f5) {
        if (*(int *)(param_1 + 0xc) == 0) {
          return;
        }
        _FloatUp__11TrailSpriteFP5Thing();
        return;
      }
      if ((500 < iVar2) && (0x7c6 < iVar2)) {
        _DoTurnToDirection__21RobotWorkerControllerFl(param_1,param_3);
        return;
      }
    }
    else {
      if (iVar2 == 0x7d1) {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
        FUN_100a3200(param_1,param_3);
        return;
      }
      if (2000 < iVar2) {
        return;
      }
      if (iVar2 < 0x7ca) {
        _StartBoredom__21RobotWorkerControllerFv();
        goto LAB_10065878;
      }
    }
  }
  else {
    if (iVar2 == 0x7d8) {
      if (*(float *)(PTR_DAT_100ab284 + 4) == *(float *)(param_1 + 0xc4)) {
        _DoForward__21RobotWorkerControllerFv();
        return;
      }
      if (*(char *)(param_1 + 0xcd) == '\0') {
        _DoForwardTurn__21RobotWorkerControllerFv();
        return;
      }
      _DoBackwardTurn__21RobotWorkerControllerFv();
      return;
    }
    if (iVar2 < 0x7d8) {
      if (iVar2 == 0x7d6) {
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
        FUN_100a3200();
        return;
      }
      if (0x7d5 < iVar2) {
        _DoDirectionMove__21RobotWorkerControllerFv();
        return;
      }
      if (iVar2 < 0x7d5) {
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
        FUN_100a3200();
        return;
      }
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(param_1,0);
      return;
    }
    if (iVar2 == 0x7e5) {
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
      FUN_100a3200(param_1,(short)param_3);
      return;
    }
    if ((iVar2 < 0x7e5) && (iVar2 < 0x7da)) {
      sVar1 = _GetRandom(0x14);
      *(short *)(param_1 + 0xac) = sVar1 + 0xb;
      return;
    }
  }
  _DoMethod__10ControllerFUlUl(param_1,param_2,param_3);
  return;
}


// ==== .DoNormalMove__21RobotWorkerControllerFv @ 10065a30 ====

void .debug::_DoNormalMove__21RobotWorkerControllerFv(int param_1)

{
  char cVar1;
  int local_3c;
  
  if (*(int *)(param_1 + 0xc) != 0) {
    cVar1 = _IsPinned__21RobotWorkerControllerFP5Thing();
    if (cVar1 == '\0') {
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
      cVar1 = FUN_100a3200(param_1);
      if (cVar1 == '\0') {
        if (*(int *)(param_1 + 0x158) == 0x85f) {
          _HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
                    ((double)*(float *)(*(int *)(local_3c + -0x714c) + 0x14),param_1,
                     *(undefined4 *)(param_1 + 0xc),param_1 + 0x15c);
        }
        else {
          _DoRandomMove__21RobotWorkerControllerFP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
        }
      }
      *(undefined4 *)(param_1 + 0xb8) = 900;
    }
  }
  return;
}


// ==== .DoDistortedMove__21RobotWorkerControllerFv @ 10065b10 ====

void .debug::_DoDistortedMove__21RobotWorkerControllerFv(int param_1)

{
  *(undefined4 *)(param_1 + 0xb8) = 900;
  _NilTarget__16FollowControllerFv();
  if (*(int *)(param_1 + 0xc) != 0) {
    _PrivateChange__14SpinControllerFP5Thing(param_1);
  }
  return;
}


// ==== .DoRandomMove__21RobotWorkerControllerFP5Thing @ 10065ba0 ====

void .debug::_DoRandomMove__21RobotWorkerControllerFP5Thing(int param_1,longlong param_2)

{
  undefined *puVar1;
  longlong lVar2;
  undefined **ppuVar3;
  char cVar5;
  short sVar4;
  undefined8 uVar6;
  double dVar7;
  undefined1 auStack_30 [48];
  
  puVar1 = PTR_DAT_100ab284;
  ppuVar3 = &_toc;
  if (param_2 != 0) {
    dVar7 = (double)DAT_100b7748;
    if ((0x48 < *(int *)(param_1 + 0xb4)) ||
       (ppuVar3 = &_toc, cVar5 = _IsForwardClear__21RobotWorkerControllerFf(dVar7), cVar5 == '\0'))
    {
      cVar5 = _IsDirectionClear__21RobotWorkerControllerFff
                        (dVar7,(double)*(float *)(puVar1 + 0x18),param_1);
      if (cVar5 == '\0') {
        cVar5 = _IsDirectionClear__21RobotWorkerControllerFff
                          (dVar7,(double)*(float *)(puVar1 + 0x1c),param_1);
        if (cVar5 == '\0') {
          *(undefined4 *)(param_1 + 0xb4) = 0x48;
          sVar4 = _GetRandom(2);
          if (sVar4 == 0) {
            *(undefined2 *)(param_1 + 0xaa) = 0xffff;
          }
          else {
            *(undefined2 *)(param_1 + 0xaa) = 1;
          }
        }
        else {
          *(undefined2 *)(param_1 + 0xaa) = 0xffff;
          *(undefined4 *)(param_1 + 0xb4) = 0xc;
        }
      }
      else {
        *(undefined2 *)(param_1 + 0xaa) = 1;
        *(undefined4 *)(param_1 + 0xb4) = 0xc;
      }
    }
    lVar2 = (ulonglong)*(uint *)(param_1 + 0xb4) - ZEXT48(ppuVar3[0x19a3]);
    *(int *)(param_1 + 0xb4) = (int)lVar2;
    if (lVar2 < 1) {
      *(undefined4 *)(param_1 + 0xb4) = 0xc;
      sVar4 = *(short *)(param_1 + 0xaa);
      if (sVar4 == 0) {
        sVar4 = .glue::Random();
        if (sVar4 < 0) {
          *(undefined2 *)(param_1 + 0xaa) = 1;
        }
        else {
          *(undefined2 *)(param_1 + 0xaa) = 0xffff;
        }
      }
      else if (sVar4 < 0) {
        if ((-2 < sVar4) && (sVar4 = .glue::Random(), sVar4 < 0)) {
          *(undefined2 *)(param_1 + 0xaa) = 0;
        }
      }
      else if ((sVar4 < 2) && (sVar4 = .glue::Random(), sVar4 < 0)) {
        *(undefined2 *)(param_1 + 0xaa) = 0;
      }
    }
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_30);
    _SetPriorPosition__5ThingFP5RwV3d(param_2,auStack_30);
    if (*(short *)(param_1 + 0xaa) == 0) {
      dVar7 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                                ((double)*(float *)(puVar1 + 0x20),param_1);
      cVar5 = _IsForwardClear__21RobotWorkerControllerFf(-dVar7,param_1);
      if (cVar5 != '\0') {
        _MoveByZ__5ThingFfUc(dVar7,*(undefined4 *)(param_1 + 0xc));
      }
    }
    else if (*(int *)(param_1 + 0xb4) < 0xd) {
      _Turn__11PieceSpriteFs(*(undefined4 *)(param_1 + 0xc));
      dVar7 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                                ((double)*(float *)(puVar1 + 0x24),param_1);
      cVar5 = _IsForwardClear__21RobotWorkerControllerFf(-dVar7,param_1);
      if (cVar5 != '\0') {
        _MoveByZ__5ThingFfUc(dVar7,*(undefined4 *)(param_1 + 0xc));
      }
    }
    else {
      _Turn__11PieceSpriteFs(*(undefined4 *)(param_1 + 0xc),-*(short *)(param_1 + 0xaa));
      uVar6 = _ComputeMoveDistance__21RobotWorkerControllerFf((double)*(float *)puVar1,param_1);
      cVar5 = _IsDirectionClear__21RobotWorkerControllerFff
                        (uVar6,(double)*(float *)(puVar1 + 0xc),param_1);
      if (cVar5 != '\0') {
        _MoveByZ__5ThingFfUc(uVar6,*(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  return;
}


// ==== .DoDirectionMove__21RobotWorkerControllerFv @ 10065eb0 ====

void .debug::_DoDirectionMove__21RobotWorkerControllerFv(int param_1)

{
  undefined **ppuVar1;
  char cVar2;
  double dVar3;
  
  ppuVar1 = &_toc;
  if (1 < *(int *)(param_1 + 0xa6)) {
    _NilTarget__16FollowControllerFv();
    if (*(int *)(param_1 + 0xc) != 0) {
      dVar3 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                                ((double)*(float *)(ppuVar1[-0x1c53] + 0x20),param_1);
      cVar2 = _IsForwardClear__21RobotWorkerControllerFf(-dVar3,param_1);
      if (cVar2 != '\0') {
        _MoveByZ__5ThingFfUc(dVar3,*(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  if (0 < *(int *)(param_1 + 0xa6)) {
    *(undefined4 *)(param_1 + 0xb8) = 900;
  }
  return;
}


// ==== .GuideRobot__21RobotWorkerControllerFlf @ 10065fa0 ====

void .debug::_GuideRobot__21RobotWorkerControllerFlf
               (undefined8 param_1,int param_2,undefined4 param_3)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab284;
  *(undefined4 *)(param_2 + 0xa6) = param_3;
  if (*(int *)(param_2 + 0xc) != 0) {
    dVar2 = (double)*(float *)(puVar1 + 4);
    _RotateTo__5ThingFfff(dVar2,param_1,dVar2);
    dVar2 = (double)*(float *)(puVar1 + 4);
    _ImpetusTo__5ThingFfffUc(dVar2,dVar2,dVar2,*(undefined4 *)(param_2 + 0xc));
  }
  _CheckState__10ControllerFs(param_2,0x838);
  return;
}


// ==== .DrawDebugInfo__21RobotWorkerControllerFP6Window @ 10066060 ====

void .debug::_DrawDebugInfo__21RobotWorkerControllerFP6Window(int param_1,undefined8 param_2)

{
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Robot_Controller_Info__100b2cc4);
  FUN_100a05e0(auStack_110,s__s____d_100b2cdb,s_Timer_100b2ce3,*(undefined4 *)(param_1 + 0xa6));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}


// ==== .DoStandStill__21RobotWorkerControllerFv @ 10066120 ====

void .debug::_DoStandStill__21RobotWorkerControllerFv(void)

{
  return;
}


// ==== .HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df @ 10066160 ====

undefined8
.debug::_HomeIn__21RobotWorkerControllerFP5ThingP5RwV3df
          (double param_1,int param_2,undefined8 param_3,undefined8 param_4)

{
  undefined *puVar1;
  char cVar2;
  undefined8 uVar3;
  double dVar4;
  undefined1 auStack_60 [12];
  float local_54 [2];
  float local_4c;
  undefined1 auStack_48 [4];
  float local_44;
  
  puVar1 = PTR_DAT_100ab284;
  uVar3 = 0;
  _GetPosition__5ThingFP5RwV3d(param_3,auStack_60);
  _GetRotation__5ThingFP5RwV3d(param_3,auStack_48);
  _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(param_4,auStack_60,local_54);
  dVar4 = (double)*(float *)(puVar1 + 4);
  if (dVar4 == (double)local_4c) {
    if ((double)local_54[0] <= dVar4) {
      dVar4 = (double)*(float *)(puVar1 + 0xc);
    }
  }
  else {
    dVar4 = .glue::atan((double)(float)((double)local_54[0] / (double)local_4c));
    dVar4 = (double)_AddAngle((double)((float)dVar4 * *(float *)(puVar1 + 0x28)),
                              (double)*(float *)(puVar1 + 4));
    if (*(float *)(puVar1 + 4) < local_4c) {
      dVar4 = (double)_AddAngle(dVar4,(double)*(float *)(puVar1 + 0xc));
    }
  }
  dVar4 = (double)_AddAngle(dVar4,-(double)local_44);
  if ((double)*(float *)(puVar1 + 0xc) <= dVar4) {
    dVar4 = (double)(float)(dVar4 - (double)*(float *)(puVar1 + 0x2c));
  }
  _RotateBy__5ThingFfff
            ((double)*(float *)(puVar1 + 4),
             (double)(float)(dVar4 * (double)*(float *)(puVar1 + 0x30)),
             (double)*(float *)(puVar1 + 4),param_3);
  if (param_1 < (double)*(float *)(puVar1 + 4)) {
    dVar4 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                              ((double)*(float *)(puVar1 + 0x20),param_2);
    cVar2 = _IsForwardClear__21RobotWorkerControllerFf(-dVar4,param_2);
    if (cVar2 != '\0') {
      _MoveByZ__5ThingFfUc(dVar4,*(undefined4 *)(param_2 + 0xc));
    }
  }
  else {
    dVar4 = (double)_VectorMagnitude__FP5RwV3d(local_54);
    if (param_1 < dVar4) {
      dVar4 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                                ((double)*(float *)(puVar1 + 0x20),param_2);
      cVar2 = _IsForwardClear__21RobotWorkerControllerFf(-dVar4,param_2);
      if (cVar2 != '\0') {
        _MoveByZ__5ThingFfUc(dVar4,*(undefined4 *)(param_2 + 0xc));
      }
    }
    else {
      dVar4 = (double)*(float *)(puVar1 + 4);
      _ImpetusTo__5ThingFfffUc(dVar4,dVar4,dVar4,*(undefined4 *)(param_2 + 0xc));
      uVar3 = 1;
    }
  }
  return uVar3;
}


// ==== .CheckTileOwner__21RobotWorkerControllerFP11PieceSprite @ 100663b0 ====

undefined8
.debug::_CheckTileOwner__21RobotWorkerControllerFP11PieceSprite(int param_1,ulonglong param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  short sVar3;
  short sVar4;
  undefined8 uVar5;
  undefined2 local_20;
  undefined2 local_1e;
  undefined1 auStack_1c [28];
  
  ppuVar2 = &_toc;
  uVar5 = 0;
  if (*(char *)(param_1 + 0x156) == '\0') {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_1c);
    _World2Tile(auStack_1c,&local_20,&local_1e);
    sVar3 = _GetTileOwner__5BoardFll(ppuVar2[0x19bb],local_20,local_1e);
    if ((sVar3 != 0) && (sVar4 = _GetOwner__11PieceSpriteFv(param_2), sVar3 != sVar4)) {
      puVar1 = ppuVar2[0x14fd];
      if (puVar1 != (undefined *)0x0) {
        uVar5 = _GetObjectID__9GDCObjectFv(param_2);
        _SendDamageToolBotMessage__12GridzNetGameFss(puVar1,uVar5,0xffffffffffffffff);
      }
      _Fire__11TrailSpriteFP5Thing(param_2);
      _UseThing__5ThingFUc(param_2,0);
      if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_2,1);
      }
      uVar5 = 1;
    }
  }
  return uVar5;
}


// ==== .IsForwardClear__21RobotWorkerControllerFf @ 10066520 ====

ulonglong .debug::_IsForwardClear__21RobotWorkerControllerFf(undefined8 param_1,int param_2)

{
  undefined *puVar1;
  ulonglong uVar2;
  char cVar3;
  char cVar4;
  
  puVar1 = PTR_DAT_100ab284;
  uVar2 = _IsDirectionClear__21RobotWorkerControllerFff
                    (param_1,(double)*(float *)(PTR_DAT_100ab284 + 4));
  if ((uVar2 & 0xff) == 0) {
    cVar3 = _IsDirectionClear__21RobotWorkerControllerFff
                      (param_1,(double)*(float *)(puVar1 + 0x1c),param_2);
    cVar4 = _IsDirectionClear__21RobotWorkerControllerFff
                      (param_1,(double)*(float *)(puVar1 + 0x18),param_2);
    if ((cVar3 == '\0') || (cVar4 != '\0')) {
      if ((cVar3 == '\0') && (cVar4 != '\0')) {
        *(undefined1 *)(param_2 + 0xcc) = 0;
      }
      else {
        cVar3 = _IsDirectionClear__21RobotWorkerControllerFff
                          (param_1,(double)*(float *)(puVar1 + 0x34),param_2);
        cVar4 = _IsDirectionClear__21RobotWorkerControllerFff
                          (param_1,(double)*(float *)(puVar1 + 0x38),param_2);
        if ((cVar3 == '\0') || (cVar4 != '\0')) {
          if ((cVar3 == '\0') && (cVar4 != '\0')) {
            *(undefined1 *)(param_2 + 0xcc) = 0;
          }
        }
        else {
          *(undefined1 *)(param_2 + 0xcc) = 1;
        }
      }
    }
    else {
      *(undefined1 *)(param_2 + 0xcc) = 1;
    }
  }
  return uVar2;
}


// ==== .DoTurnRight__21RobotWorkerControllerFv @ 10066690 ====

void .debug::_DoTurnRight__21RobotWorkerControllerFv(int param_1)

{
  _RotateBy__5ThingFfff
            ((double)*(float *)(PTR_DAT_100ab284 + 4),
             (double)(*(float *)(PTR_DAT_100ab284 + 0x3c) *
                     (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) - *(double *)PTR_DAT_100ab27c
                            )),(double)*(float *)(PTR_DAT_100ab284 + 4),
             *(undefined4 *)(param_1 + 0xc));
  return;
}


// ==== .DoTurnLeft__21RobotWorkerControllerFv @ 10066730 ====

void .debug::_DoTurnLeft__21RobotWorkerControllerFv(int param_1)

{
  _RotateBy__5ThingFfff
            ((double)*(float *)(PTR_DAT_100ab284 + 4),
             -(double)(*(float *)(PTR_DAT_100ab284 + 0x3c) *
                      (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) -
                             *(double *)PTR_DAT_100ab27c)),(double)*(float *)(PTR_DAT_100ab284 + 4),
             *(undefined4 *)(param_1 + 0xc));
  return;
}


// ==== .IsDirectionClear__21RobotWorkerControllerFff @ 100667d0 ====

undefined8
.debug::_IsDirectionClear__21RobotWorkerControllerFff(double param_1,undefined8 param_2,int param_3)

{
  float fVar1;
  undefined *puVar2;
  undefined8 uVar3;
  undefined **ppuVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  double dVar8;
  undefined2 local_50;
  undefined2 local_4e;
  float local_4c;
  float local_48;
  float local_44;
  undefined1 auStack_40 [12];
  float local_34 [2];
  float local_2c;
  
  puVar2 = PTR_DAT_100ab284;
  ppuVar4 = &_toc;
  uVar3 = 1;
  if (*(int *)(param_3 + 0xc) != 0) {
    _GetRotation__5ThingFP5RwV3d(*(int *)(param_3 + 0xc),&local_4c);
    dVar7 = (double)_AddAngle((double)local_48,param_2);
    dVar8 = (double)*(float *)(puVar2 + 4);
    _SetVector(dVar8,dVar8,-param_1,local_34);
    uVar3 = _RwScratchMatrix__Fv();
    _BuildRotationMatrix__FP10RwMatrix4dfff((double)local_4c,(double)(float)dVar7,(double)local_44);
    _RwTransformPoint__FP5RwV3dP10RwMatrix4d(local_34,uVar3);
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_3 + 0xc),auStack_40);
    _RwAddVectorTo__FP5RwV3dP5RwV3d(auStack_40,local_34);
    fVar1 = *(float *)(puVar2 + 4);
    if ((local_34[0] < fVar1) || (local_2c < fVar1)) {
      uVar3 = 0;
    }
    else {
      _World2Tile(local_34,&local_50,&local_4e);
      sVar5 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_3 + 0xc));
      sVar6 = _GetTileOwner__5BoardFll(ppuVar4[0x19bb],local_50,local_4e);
      if (sVar6 == 0xfe) {
        uVar3 = 0;
      }
      else if (sVar6 == sVar5) {
        uVar3 = 1;
      }
      else if (sVar6 == 0) {
        uVar3 = 1;
      }
      else {
        uVar3 = 0;
      }
    }
  }
  return uVar3;
}


// ==== .DoTurnToDirection__21RobotWorkerControllerFl @ 100669a0 ====

void .debug::_DoTurnToDirection__21RobotWorkerControllerFl(int param_1,longlong param_2)

{
  float fVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  ulonglong uVar4;
  double dVar5;
  double dVar6;
  undefined1 auStack_40 [4];
  float local_3c;
  
  puVar2 = PTR_DAT_100ab284;
  ppuVar3 = &_toc;
  if (param_2 == 0) {
    fVar1 = *(float *)(param_1 + 0xbc);
  }
  else {
    fVar1 = *(float *)(param_1 + 0xc0);
  }
  dVar6 = (double)fVar1;
  uVar4 = _GetCamera__4GameFv(DAT_100b7720);
  if ((uVar4 & 0xffffffff) != 0) {
    _GetRotation__5ThingFP5RwV3d(uVar4,auStack_40);
    dVar6 = (double)_AddAngle(dVar6,(double)local_3c);
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    _GetRotation__5ThingFP5RwV3d(*(int *)(param_1 + 0xc),auStack_40);
    dVar5 = (double)_AddAngle(dVar6,-(double)local_3c);
    if ((double)*(float *)(puVar2 + 0xc) <= dVar5) {
      dVar5 = (double)(float)(dVar5 - (double)*(float *)(puVar2 + 0x2c));
    }
    _RotateBy__5ThingFfff
              ((double)*(float *)(puVar2 + 4),
               (double)((float)(dVar5 * (double)(float)((double)CONCAT44(0x43300000,ppuVar3[0x19a3])
                                                       - *(double *)ppuVar3[-0x1c55])) *
                       *(float *)(puVar2 + 0x40)),(double)*(float *)(puVar2 + 4),
               *(undefined4 *)(param_1 + 0xc));
    _GetRotation__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_40);
    dVar6 = (double)_AddAngle(dVar6,-(double)local_3c);
    if ((dVar6 < (double)*(float *)(puVar2 + 0x44)) || ((double)*(float *)(puVar2 + 0x48) < dVar6))
    {
      if ((int)param_2 == 0) {
        _CheckState__10ControllerFs(param_1,0x82c);
      }
      else {
        *(undefined4 *)(param_1 + 0xb8) = 900;
        _CheckState__10ControllerFs(param_1,0x82d);
      }
    }
  }
  return;
}


// ==== .PlayGuideStartSound__21RobotWorkerControllerFv @ 10066b70 ====

void .debug::_PlayGuideStartSound__21RobotWorkerControllerFv(int param_1)

{
  undefined4 uVar1;
  short sVar3;
  undefined8 uVar2;
  
  uVar1 = DAT_100b7720;
  if (DAT_100b7724 != 0) {
    sVar3 = _GetRandom(10);
    if (sVar3 < 3) {
      uVar2 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xc));
      sVar3 = _GetRobotSelectSound__13PowerGridGameFs(uVar1,uVar2);
      *(short *)(param_1 + 0x16a) = sVar3;
      if (sVar3 != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200();
      }
    }
  }
  return;
}


// ==== .PlayGuideEndSound__21RobotWorkerControllerFv @ 10066c60 ====

void .debug::_PlayGuideEndSound__21RobotWorkerControllerFv(int param_1)

{
  undefined4 uVar1;
  char cVar4;
  short sVar3;
  undefined8 uVar2;
  
  uVar1 = DAT_100b7720;
  if (DAT_100b7724 != 0) {
    if ((*(short *)(param_1 + 0x16a) != 0) &&
       (cVar4 = _IsSoundFinished__11SoundSystemFs(), cVar4 != '\0')) {
      sVar3 = _GetRandom(10);
      if (sVar3 < 3) {
        uVar2 = _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xc));
        sVar3 = _GetRobotCommandSound__13PowerGridGameFs(uVar1,uVar2);
        if (sVar3 != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
          FUN_100a3200();
        }
      }
      *(undefined2 *)(param_1 + 0x16a) = 0;
    }
  }
  return;
}


// ==== .StartBoredom__21RobotWorkerControllerFv @ 10066d70 ====

void .debug::_StartBoredom__21RobotWorkerControllerFv(void)

{
  return;
}


// ==== .DoStopAndSetTimer__21RobotWorkerControllerFl @ 10066db0 ====

void .debug::_DoStopAndSetTimer__21RobotWorkerControllerFl(int param_1,int param_2)

{
  undefined *puVar1;
  double dVar2;
  
  puVar1 = PTR_DAT_100ab284;
  if (param_2 == 0) {
    *(undefined4 *)(param_1 + 0xa6) = 0x78;
  }
  else {
    *(int *)(param_1 + 0xa6) = param_2;
  }
  dVar2 = (double)*(float *)(puVar1 + 4);
  _ImpetusTo__5ThingFfffUc(dVar2,dVar2,dVar2,*(undefined4 *)(param_1 + 0xc));
  return;
}


// ==== .ClearObstacles__21RobotWorkerControllerFv @ 10066e50 ====

void .debug::_ClearObstacles__21RobotWorkerControllerFv(int param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  short sVar4;
  
  puVar2 = PTR_DAT_100ab284;
  iVar3 = param_1;
  for (sVar4 = 0; sVar4 < 0xc; sVar4 = sVar4 + 6) {
    uVar1 = *(undefined4 *)(puVar2 + 0x4c);
    *(undefined2 *)(param_1 + 0xd2) = 0;
    *(undefined4 *)(iVar3 + 0xea) = uVar1;
    *(undefined4 *)(iVar3 + 0x11a) = uVar1;
    *(undefined2 *)(param_1 + 0xd4) = 0;
    *(undefined4 *)(iVar3 + 0xee) = uVar1;
    *(undefined4 *)(iVar3 + 0x11e) = uVar1;
    *(undefined2 *)(param_1 + 0xd6) = 0;
    *(undefined4 *)(iVar3 + 0xf2) = uVar1;
    *(undefined4 *)(iVar3 + 0x122) = uVar1;
    *(undefined2 *)(param_1 + 0xd8) = 0;
    *(undefined4 *)(iVar3 + 0xf6) = uVar1;
    *(undefined4 *)(iVar3 + 0x126) = uVar1;
    *(undefined2 *)(param_1 + 0xda) = 0;
    *(undefined4 *)(iVar3 + 0xfa) = uVar1;
    *(undefined4 *)(iVar3 + 0x12a) = uVar1;
    *(undefined2 *)(param_1 + 0xdc) = 0;
    param_1 = param_1 + 0xc;
    *(undefined4 *)(iVar3 + 0xfe) = uVar1;
    *(undefined4 *)(iVar3 + 0x12e) = uVar1;
    iVar3 = iVar3 + 0x18;
  }
  return;
}


// ==== .AddObstacleThing__21RobotWorkerControllerFP5Thing @ 10066f10 ====

void .debug::_AddObstacleThing__21RobotWorkerControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  short sVar2;
  short sVar3;
  undefined8 uVar4;
  double dVar5;
  undefined8 uVar6;
  
  puVar1 = PTR_DAT_100ab284;
  sVar2 = _GetOwner__11PieceSpriteFv(param_2);
  sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  if (sVar2 == sVar3) {
    sVar2 = -0x19;
    goto LAB_10066fe0;
  }
  sVar2 = _GetType__5ThingFv(param_2);
  if (sVar2 < 0x32) {
    if (0x2c < sVar2) {
      sVar2 = (sVar2 + -0x2c) * -0x28;
      goto LAB_10066fe0;
    }
    if (0x27 < sVar2) {
      sVar2 = (sVar2 + -0x27) * -0x14;
      goto LAB_10066fe0;
    }
  }
  else if (sVar2 < 0x37) {
    sVar2 = (sVar2 + -0x31) * 5;
    goto LAB_10066fe0;
  }
  sVar2 = 0;
LAB_10066fe0:
  if (sVar2 != 0) {
    uVar4 = _AngleToTarget__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    dVar5 = (double)_GetDistanceTo__5ThingFP5Thing(*(undefined4 *)(param_1 + 0xc),param_2);
    dVar5 = (double)(float)dVar5;
    _AddObstacle__21RobotWorkerControllerFffs(dVar5,uVar4,param_1);
    uVar6 = _AddAngle(uVar4,(double)*(float *)(puVar1 + 0x18));
    _AddObstacle__21RobotWorkerControllerFffs(dVar5,uVar6,param_1);
    uVar4 = _AddAngle(uVar4,(double)*(float *)(puVar1 + 0x1c));
    _AddObstacle__21RobotWorkerControllerFffs(dVar5,uVar4,param_1);
  }
  return;
}


// ==== .AddObstacle__21RobotWorkerControllerFffs @ 100670f0 ====

void .debug::_AddObstacle__21RobotWorkerControllerFffs
               (double param_1,undefined8 param_2,int param_3,undefined8 param_4,undefined8 param_5,
               short param_6)

{
  int iVar1;
  undefined **ppuVar2;
  ulonglong uVar3;
  double dVar4;
  undefined8 uVar5;
  
  ppuVar2 = &_toc;
  dVar4 = (double)_GetRotationY__5ThingFv(*(undefined4 *)(param_3 + 0xc));
  uVar5 = _AddAngle(param_2,-dVar4);
  dVar4 = (double)_AddAngle(uVar5,(double)*(float *)(ppuVar2[-0x1c53] + 0x50));
  iVar1 = (int)dVar4 / 0x1e + ((int)dVar4 >> 0x1f);
  uVar3 = (ulonglong)(short)((short)iVar1 - (short)(iVar1 >> 0x1f));
  iVar1 = param_3 + (int)((uVar3 & 0xffffffff) << 1);
  *(short *)(iVar1 + 0xd2) = *(short *)(iVar1 + 0xd2) + param_6;
  if (param_6 < 0) {
    param_3 = param_3 + (int)((uVar3 & 0xffffffff) << 2);
    if (param_1 < (double)*(float *)(param_3 + 0xea)) {
      *(float *)(param_3 + 0xea) = (float)param_1;
    }
  }
  else {
    param_3 = param_3 + (int)((uVar3 & 0xffffffff) << 2);
    if (param_1 < (double)*(float *)(param_3 + 0x11a)) {
      *(float *)(param_3 + 0x11a) = (float)param_1;
    }
  }
  return;
}


// ==== .TurnToBestDirection__21RobotWorkerControllerFP5Thing @ 10067220 ====

ulonglong .debug::_TurnToBestDirection__21RobotWorkerControllerFP5Thing
                    (int param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  undefined *puVar3;
  char cVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  int iVar9;
  int iVar10;
  double dVar11;
  double in_f29;
  double dVar12;
  double dVar13;
  
  puVar3 = PTR_DAT_100ab284;
  uVar5 = 0;
  cVar4 = '\0';
  dVar13 = (double)DAT_100b7748;
  if (*(short *)(param_1 + 0x168) <= *(short *)(param_1 + 0xd2)) {
    if ((double)*(float *)(param_1 + 0x11a) < (double)*(float *)(param_1 + 0xea)) {
      if ((double)*(float *)(param_1 + 0x11a) <= dVar13) {
        cVar4 = '\x01';
      }
      else {
        cVar4 = _IsForwardClear__21RobotWorkerControllerFf(dVar13);
      }
      in_f29 = (double)*(float *)(puVar3 + 4);
    }
  }
  uVar8 = 0;
  dVar12 = (double)*(float *)(puVar3 + 0x18);
  iVar9 = param_1 + 2;
  iVar10 = param_1 + 4;
  uVar6 = 1;
  while ((uVar5 & 0xff) == 0) {
    if (6 < (short)uVar6) break;
    uVar7 = (ulonglong)(short)(0xc - (short)uVar6);
    if (*(short *)(param_1 + 0x168) <= *(short *)(iVar9 + 0xd2)) {
      if ((double)*(float *)(iVar10 + 0x11a) <= (double)*(float *)(iVar10 + 0xea)) {
        if ((double)*(float *)(iVar10 + 0x11a) <= dVar13) {
          uVar5 = 1;
          in_f29 = dVar12;
        }
        else {
          uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar13,dVar12,param_1);
          in_f29 = dVar12;
        }
        uVar8 = uVar6;
        dVar12 = in_f29;
      }
    }
    sVar1 = *(short *)(param_1 + (int)((uVar7 & 0xffffffff) << 1) + 0xd2);
    if (*(short *)(param_1 + 0x168) <= sVar1) {
      iVar2 = param_1 + (int)((uVar7 & 0xffffffff) << 2);
      dVar11 = (double)*(float *)(iVar2 + 0x11a);
      if (dVar11 <= (double)*(float *)(iVar2 + 0xea)) {
        if ((uVar5 & 0xff) == 0) {
          if (dVar11 <= dVar13) {
            uVar5 = 1;
          }
          else {
            uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar13,-dVar12,param_1);
          }
          in_f29 = -dVar12;
          uVar8 = uVar7;
        }
        else if (*(short *)(iVar9 + 0xd2) < sVar1) {
          if (dVar11 <= dVar13) {
            uVar5 = 1;
          }
          else {
            uVar5 = _IsDirectionClear__21RobotWorkerControllerFff(dVar13,-dVar12,param_1);
          }
          in_f29 = -dVar12;
          uVar8 = uVar7;
        }
      }
    }
    if ((uVar5 & 0xff) == 0) {
      iVar9 = iVar9 + 2;
      iVar10 = iVar10 + 4;
      uVar6 = uVar6 + 1;
      dVar12 = (double)_AddAngle(dVar12,(double)*(float *)(puVar3 + 0x18));
    }
  }
  if (cVar4 != '\0') {
    if (*(float *)(param_1 + 0x11a) <= *(float *)(param_1 + (short)uVar8 * 4 + 0x11a)) {
      uVar5 = 1;
      in_f29 = (double)*(float *)(puVar3 + 4);
    }
  }
  if ((uVar5 & 0xff) != 0) {
    dVar12 = (double)(float)(in_f29 * (double)*(float *)(puVar3 + 0x30));
    dVar13 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                               ((double)*(float *)(puVar3 + 0x20),param_1);
    cVar4 = _IsDirectionClear__21RobotWorkerControllerFff(-dVar13,dVar12,param_1);
    if (cVar4 == '\0') {
      if (dVar12 <= (double)*(float *)(puVar3 + 4)) {
        *(undefined1 *)(param_1 + 0xcc) = 1;
      }
      else {
        *(undefined1 *)(param_1 + 0xcc) = 0;
      }
      *(undefined1 *)(param_1 + 0xcd) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(param_2,0x83c);
    }
    else {
      _RotateBy__5ThingFfff
                ((double)*(float *)(puVar3 + 4),dVar12,(double)*(float *)(puVar3 + 4),param_2);
      _MoveByZ__5ThingFfUc(dVar13,param_2);
    }
  }
  return uVar5;
}


// ==== .ApplyPush__21RobotWorkerControllerFv @ 10067540 ====

void .debug::_ApplyPush__21RobotWorkerControllerFv(void)

{
  float fVar1;
  undefined *puVar2;
  undefined *puVar3;
  float fVar4;
  undefined **ppuVar5;
  int iVar6;
  short sVar7;
  short sVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  undefined2 local_60;
  undefined2 local_5e;
  float local_5c;
  float local_58;
  float local_54;
  undefined8 local_48;
  
  ppuVar5 = &_toc;
  iVar6 = FUN_1009c618();
  puVar2 = ppuVar5[-0x1c53];
  if (*(char *)(iVar6 + 0x156) != '\0') {
    puVar3 = ppuVar5[0x19a3];
    local_48 = (double)CONCAT44(0x43300000,(int)puVar3 * (int)puVar3);
    dVar13 = (double)(float)((double)CONCAT44(0x43300000,puVar3) - *(double *)ppuVar5[-0x1c55]);
    dVar12 = (double)(float)((double)*(float *)(iVar6 + 0x14a) * dVar13 +
                            (double)(*(float *)(puVar2 + 0x14) *
                                    *(float *)(iVar6 + 0x152) *
                                    (float)(local_48 - *(double *)ppuVar5[-0x1c55])));
    if ((double)*(float *)(puVar2 + 4) < dVar12) {
      dVar9 = (double)_FastSinDegrees((double)*(float *)(iVar6 + 0x14e));
      dVar10 = (double)_FastCosDegrees((double)*(float *)(iVar6 + 0x14e));
      sVar7 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(iVar6 + 0xc));
      _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(iVar6 + 0xc),&local_5c);
      dVar11 = *(double *)(ppuVar5[-0x1c55] + 8);
      _World2Tile(&local_5c,&local_60,&local_5e);
      sVar8 = _GetTileOwner__5BoardFll(ppuVar5[0x19bb],local_60,local_5e);
      if ((sVar8 == sVar7) || (sVar8 == 0)) {
        _MoveTo__5ThingFfff((double)(local_5c -
                                    (float)((double)CONCAT44(0x43300000,
                                                             (int)(dVar12 * dVar9) ^ 0x80000000) -
                                           dVar11)),(double)local_58,
                            (double)(local_54 -
                                    (float)((double)CONCAT44(0x43300000,
                                                             (int)(dVar12 * dVar10) ^ 0x80000000) -
                                           dVar11)),*(undefined4 *)(iVar6 + 0xc));
      }
      else {
        *(undefined4 *)(iVar6 + 0x14a) = *(undefined4 *)(puVar2 + 4);
      }
    }
    fVar1 = *(float *)(puVar2 + 4);
    fVar4 = -(float)((double)*(float *)(iVar6 + 0x152) * dVar13 - (double)*(float *)(iVar6 + 0x14a))
    ;
    *(float *)(iVar6 + 0x14a) = fVar4;
    if (fVar4 <= fVar1) {
      *(float *)(iVar6 + 0x14a) = fVar1;
      *(undefined1 *)(iVar6 + 0x156) = 0;
    }
  }
  FUN_1009c668();
  return;
}


// ==== .StartPush__21RobotWorkerControllerFff @ 10067770 ====

void .debug::_StartPush__21RobotWorkerControllerFff
               (double param_1,double param_2,int param_3,undefined8 param_4,undefined8 param_5)

{
  float fVar1;
  undefined *puVar2;
  double dVar3;
  undefined8 uVar4;
  
  puVar2 = PTR_DAT_100ab284;
  *(undefined1 *)(param_3 + 0x156) = 1;
  *(float *)(param_3 + 0x14a) = (float)param_1;
  *(float *)(param_3 + 0x14e) = (float)param_2;
  dVar3 = (double)_GetMass__5ThingFv(*(undefined4 *)(param_3 + 0xc));
  fVar1 = *(float *)(puVar2 + 0xc);
  *(float *)(param_3 + 0x152) = (float)((double)*(float *)puVar2 * dVar3);
  uVar4 = _AddAngle(param_2,(double)fVar1);
  _AddObstacle__21RobotWorkerControllerFffs
            ((double)*(float *)(puVar2 + 0x14),uVar4,param_3,param_4,param_5,0x32);
  return;
}


// ==== .ScanBoard__21RobotWorkerControllerFv @ 10067840 ====

void .debug::_ScanBoard__21RobotWorkerControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x158) == 0x85d) {
    _ScanBoardBuilder__5BoardFP5Thingff
              ((double)*(float *)(PTR_DAT_100ab284 + 0x10),
               (double)*(float *)(PTR_DAT_100ab284 + 0x54),DAT_100b8abc,
               *(undefined4 *)(param_1 + 0xc));
  }
  else {
    _ScanBoardBuilder__5BoardFP5Thingff
              ((double)*(float *)(PTR_DAT_100ab284 + 0x54),
               (double)*(float *)(PTR_DAT_100ab284 + 0x10),DAT_100b8abc,
               *(undefined4 *)(param_1 + 0xc));
  }
  return;
}


// ==== .CheckTarget__21RobotWorkerControllerFv @ 100678e0 ====

ulonglong .debug::_CheckTarget__21RobotWorkerControllerFv(int param_1)

{
  undefined **ppuVar1;
  ulonglong uVar2;
  short sVar3;
  short sVar4;
  
  ppuVar1 = &_toc;
  uVar2 = _ValidateObjectID__FP9GDCObjects
                    (*(undefined4 *)(param_1 + 0x7e),*(undefined2 *)(param_1 + 0x82));
  if ((uVar2 & 0xff) != 0) {
    sVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0x7e));
    sVar4 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
    if (sVar3 == sVar4) {
      uVar2 = 0;
    }
    sVar3 = *(short *)(param_1 + 0xae) - (short)ppuVar1[0x19a3];
    *(short *)(param_1 + 0xae) = sVar3;
    if (sVar3 < 1) {
      *(undefined2 *)(param_1 + 0xae) = 0xff88;
      uVar2 = 0;
      *(undefined4 *)(param_1 + 0xb0) = *(undefined4 *)(param_1 + 0x7e);
    }
  }
  if ((uVar2 & 0xff) == 0) {
    *(undefined4 *)(param_1 + 0x7e) = 0;
    *(undefined2 *)(param_1 + 0x82) = 0xffff;
  }
  return uVar2;
}


// ==== .ComputeMoveDistance__21RobotWorkerControllerFf @ 100679f0 ====

double .debug::_ComputeMoveDistance__21RobotWorkerControllerFf(double param_1,int param_2)

{
  undefined **ppuVar1;
  double dVar2;
  
  ppuVar1 = &_toc;
  dVar2 = (double)_GetGears__11PieceSpriteFv(*(undefined4 *)(param_2 + 0xc));
  return (double)((float)(dVar2 * param_1) *
                 (float)((double)CONCAT44(0x43300000,ppuVar1[0x19a3]) - *(double *)ppuVar1[-0x1c55])
                 );
}


// ==== .SetTargetPriority__21RobotWorkerControllerFs @ 10067aa0 ====

void .debug::_SetTargetPriority__21RobotWorkerControllerFs(int param_1,short param_2)

{
  *(int *)(param_1 + 0x158) = (int)param_2;
  if (param_2 == 0x85f) {
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),param_1 + 0x15c);
  }
  return;
}


// ==== .PossibleTarget__21RobotWorkerControllerFP5Thing @ 10067b20 ====

void .debug::_PossibleTarget__21RobotWorkerControllerFP5Thing(void)

{
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
  FUN_100a3200();
  return;
}


// ==== .SetTarget__21RobotWorkerControllerFP5Thing @ 10067b90 ====

void .debug::_SetTarget__21RobotWorkerControllerFP5Thing(int param_1,ulonglong param_2)

{
  undefined2 uVar1;
  short sVar2;
  
  if ((param_2 & 0xffffffff) == 0) {
    *(undefined4 *)(param_1 + 0x7e) = 0;
    *(undefined2 *)(param_1 + 0x82) = 0;
  }
  else if ((param_2 & 0xffffffff) == (ulonglong)*(uint *)(param_1 + 0xb0)) {
    sVar2 = *(short *)(param_1 + 0xae) + (short)DAT_100b8a5c;
    *(short *)(param_1 + 0xae) = sVar2;
    if (0 < sVar2) {
      *(undefined2 *)(param_1 + 0xae) = 0;
      *(undefined4 *)(param_1 + 0xb0) = 0;
    }
  }
  else {
    *(int *)(param_1 + 0x7e) = (int)param_2;
    uVar1 = _GetObjectID__9GDCObjectFv(param_2);
    *(undefined2 *)(param_1 + 0x82) = uVar1;
    *(undefined2 *)(param_1 + 0xae) = 300;
    *(undefined4 *)(param_1 + 0xb0) = 0;
  }
  return;
}


// ==== .IsDirectionSafe__21RobotWorkerControllerFff @ 10067c70 ====

bool .debug::_IsDirectionSafe__21RobotWorkerControllerFff
               (double param_1,undefined8 param_2,int param_3)

{
  int iVar1;
  undefined **ppuVar2;
  double dVar3;
  undefined8 uVar4;
  
  ppuVar2 = &_toc;
  dVar3 = (double)_GetRotationY__5ThingFv(*(undefined4 *)(param_3 + 0xc));
  uVar4 = _AddAngle(param_2,-dVar3);
  dVar3 = (double)_AddAngle(uVar4,(double)*(float *)(ppuVar2[-0x1c53] + 0x50));
  iVar1 = (int)dVar3 / 0x1e + ((int)dVar3 >> 0x1f);
  return param_1 <=
         (double)*(float *)(param_3 + (short)((short)iVar1 - (short)(iVar1 >> 0x1f)) * 4 + 0xea);
}


// ==== .FindClearDirection__21RobotWorkerControllerFv @ 10067d70 ====

longlong .debug::_FindClearDirection__21RobotWorkerControllerFv(int param_1)

{
  undefined *puVar1;
  ulonglong uVar2;
  char cVar4;
  short sVar3;
  short sVar5;
  short sVar6;
  int iVar7;
  int iVar8;
  longlong lVar9;
  double dVar10;
  double dVar11;
  double dVar12;
  
  puVar1 = PTR_DAT_100ab284;
  uVar2 = ZEXT48(&_toc);
  dVar12 = (double)*(float *)(PTR_DAT_100ab284 + 4);
  lVar9 = 0;
  sVar6 = -1;
  sVar3 = 10;
  sVar5 = 0;
  dVar11 = (double)DAT_100b7748;
  dVar10 = dVar12;
  iVar8 = param_1;
  iVar7 = param_1;
  while( true ) {
    if (0xb < sVar5) break;
    if ((sVar6 == -1) && (-1 < *(short *)(iVar7 + 0xd2))) {
      sVar6 = sVar5;
    }
    if (sVar3 < *(short *)(iVar7 + 0xd2)) {
      if ((double)*(float *)(iVar8 + 0x11a) <= (double)*(float *)(iVar8 + 0xea)) {
        if (dVar11 < (double)*(float *)(iVar8 + 0x11a)) {
          cVar4 = _IsDirectionClear__21RobotWorkerControllerFff(dVar11,dVar10,param_1);
          if (cVar4 != '\0') {
            sVar3 = *(short *)(iVar7 + 0xd2);
            lVar9 = 1;
            dVar12 = dVar10;
          }
        }
        else {
          lVar9 = 1;
          dVar12 = dVar10;
          sVar3 = *(short *)(iVar7 + 0xd2);
        }
      }
    }
    dVar10 = (double)_AddAngle(dVar10,(double)*(float *)(puVar1 + 0x18));
    iVar7 = iVar7 + 2;
    iVar8 = iVar8 + 4;
    sVar5 = sVar5 + 1;
  }
  if ((lVar9 == 0) && (sVar6 != 0)) {
    lVar9 = 1;
    dVar12 = (double)(*(float *)(puVar1 + 0x18) *
                     (float)((double)CONCAT44(0x43300000,(int)sVar6 ^ 0x80000000) -
                            *(double *)(*(int *)((int)uVar2 + -0x7154) + 8)));
  }
  if (lVar9 != 0) {
    if (dVar12 <= (double)*(float *)(puVar1 + 0xc)) {
      if (dVar12 <= (double)*(float *)(puVar1 + 4)) {
        *(float *)(param_1 + 0xc4) = *(float *)(puVar1 + 4);
        *(undefined1 *)(param_1 + 0xcd) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
        _DoForward__21RobotWorkerControllerFv(param_1);
      }
      else {
        *(float *)(param_1 + 0xc4) = (float)(dVar12 * (double)*(float *)(param_1 + 200));
        *(undefined1 *)(param_1 + 0xcc) = 0;
        *(undefined1 *)(param_1 + 0xcd) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
        _DoForwardTurn__21RobotWorkerControllerFv(param_1);
      }
    }
    else {
      *(float *)(param_1 + 0xc4) =
           (float)(dVar12 - (double)*(float *)(puVar1 + 0x2c)) * *(float *)(param_1 + 200);
      *(undefined1 *)(param_1 + 0xcc) = 1;
      *(undefined1 *)(param_1 + 0xcd) = 0;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),0x83c);
      _DoForwardTurn__21RobotWorkerControllerFv(param_1);
    }
    sVar3 = _GetRandom(0x14);
    *(short *)(param_1 + 0xac) = sVar3 + 0x15;
  }
  return lVar9;
}


// ==== .DoForwardTurn__21RobotWorkerControllerFv @ 10068000 ====

void .debug::_DoForwardTurn__21RobotWorkerControllerFv(int param_1)

{
  char cVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  
  dVar3 = (double)(float)((double)*(float *)(param_1 + 0xc4) *
                         (double)(float)((double)CONCAT44(0x43300000,DAT_100b8a5c) -
                                        *(double *)PTR_DAT_100ab27c));
  dVar2 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                            ((double)*(float *)(PTR_DAT_100ab284 + 0x20),*(double *)PTR_DAT_100ab27c
                             ,(double)*(float *)(param_1 + 0xc4));
  dVar4 = -dVar2;
  cVar1 = _IsDirectionClear__21RobotWorkerControllerFff(dVar4,dVar3,param_1);
  if ((cVar1 == '\0') ||
     (cVar1 = _IsDirectionSafe__21RobotWorkerControllerFff(dVar4,dVar3,param_1), cVar1 == '\0')) {
    *(float *)(param_1 + 0xc4) = -*(float *)(param_1 + 0xc4);
    *(undefined1 *)(param_1 + 0xcd) = 1;
  }
  else {
    _RotateByY__5ThingFf(dVar3,*(undefined4 *)(param_1 + 0xc));
    _MoveByZ__5ThingFfUc(dVar2,*(undefined4 *)(param_1 + 0xc));
  }
  return;
}


// ==== .DoBackwardTurn__21RobotWorkerControllerFv @ 10068130 ====

void .debug::_DoBackwardTurn__21RobotWorkerControllerFv(int param_1)

{
  undefined *puVar1;
  char cVar2;
  undefined8 uVar3;
  double dVar4;
  
  puVar1 = PTR_DAT_100ab284;
  dVar4 = (double)(float)((double)*(float *)(param_1 + 0xc4) *
                         (double)(float)((double)CONCAT44(0x43300000,DAT_100b8a5c) -
                                        *(double *)PTR_DAT_100ab27c));
  uVar3 = _ComputeMoveDistance__21RobotWorkerControllerFf
                    ((double)*(float *)(param_1 + 0xce),(double)*(float *)(param_1 + 0xc4));
  cVar2 = _IsDirectionClear__21RobotWorkerControllerFff
                    (uVar3,(double)*(float *)(puVar1 + 0xc),param_1);
  if ((cVar2 == '\0') ||
     (cVar2 = _IsDirectionSafe__21RobotWorkerControllerFff
                        (uVar3,(double)*(float *)(puVar1 + 0xc),param_1), cVar2 == '\0')) {
    *(float *)(param_1 + 0xc4) = -*(float *)(param_1 + 0xc4);
    *(undefined1 *)(param_1 + 0xcd) = 0;
  }
  else {
    _MoveByZ__5ThingFfUc(uVar3,*(undefined4 *)(param_1 + 0xc));
    _RotateByY__5ThingFf(dVar4,*(undefined4 *)(param_1 + 0xc));
  }
  return;
}


// ==== .DoForward__21RobotWorkerControllerFv @ 10068250 ====

void .debug::_DoForward__21RobotWorkerControllerFv(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  char cVar2;
  double dVar3;
  double dVar4;
  
  puVar1 = PTR_DAT_100ab284;
  dVar3 = (double)_ComputeMoveDistance__21RobotWorkerControllerFf
                            ((double)*(float *)(PTR_DAT_100ab284 + 0x20));
  dVar4 = -dVar3;
  cVar2 = _IsForwardClear__21RobotWorkerControllerFf(dVar4,param_1);
  if ((cVar2 == '\0') ||
     (cVar2 = _IsDirectionSafe__21RobotWorkerControllerFff
                        (dVar4,(double)*(float *)(puVar1 + 4),param_1), cVar2 == '\0')) {
    if (*(char *)(param_1 + 0xcc) == '\0') {
      *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(puVar1 + 0x5c);
    }
    else {
      *(undefined4 *)(param_1 + 0xc4) = *(undefined4 *)(puVar1 + 0x58);
    }
    *(undefined1 *)(param_1 + 0xcd) = 0;
  }
  else {
    _MoveByZ__5ThingFfUc(dVar3,*(undefined4 *)(param_1 + 0xc),param_2,0);
  }
  return;
}


// ==== .CheckTileObstacles__21RobotWorkerControllerFv @ 10068350 ====

void .debug::_CheckTileObstacles__21RobotWorkerControllerFv(void)

{
  return;
}


// ==== .SetNetObjectState__21RobotWorkerControllerFUc @ 100683a0 ====

void .debug::_SetNetObjectState__21RobotWorkerControllerFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x16c) = param_2;
  return;
}


// ==== .SetEncodedState__21RobotWorkerControllerFUl @ 100683f0 ====

void .debug::_SetEncodedState__21RobotWorkerControllerFUl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x16e) = param_2;
  return;
}


// ==== .NetCheckState__21RobotWorkerControllerFs @ 10068440 ====

void .debug::_NetCheckState__21RobotWorkerControllerFs(int param_1,undefined8 param_2)

{
  if (DAT_100b77c4 != 0) {
    _SendCheckState__12GridzNetGameFss(DAT_100b77c4,*(undefined2 *)(param_1 + 6),param_2);
  }
  return;
}
