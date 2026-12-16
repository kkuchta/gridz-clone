// ==== .__ct__13RedBallDirectFv @ 1000d0f0 ====

undefined4 * .debug::___ct__13RedBallDirectFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab0b4;
  ppuVar4 = &_toc;
  ___ct__9AnimGaugeFv();
  uVar1 = *(undefined4 *)puVar3;
  *param_1 = ppuVar4 + -0xd12;
  uVar2 = *(undefined4 *)(puVar3 + 4);
  *(undefined4 *)((int)param_1 + 0x15e) = 0;
  *(undefined4 *)((int)param_1 + 0x162) = 0;
  *(undefined4 *)((int)param_1 + 0x166) = 0;
  *(undefined1 *)((int)param_1 + 0x16e) = 0;
  *(undefined2 *)(param_1 + 0x5b) = 0;
  *(undefined4 *)((int)param_1 + 0x156) = uVar1;
  param_1[0x5c] = uVar2;
  return param_1;
}


// ==== .__dt__13RedBallDirectFv @ 1000d190 ====

undefined4 * .debug::___dt__13RedBallDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aef88;
    ___dt__9AnimGaugeFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DrawInsideLayer__13RedBallDirectFv @ 1000d220 ====

void .debug::_DrawInsideLayer__13RedBallDirectFv(undefined8 param_1)

{
  _CheckDoors__13RedBallDirectFv();
  _DrawInsideRobot__13RedBallDirectFv(param_1);
  return;
}


// ==== .NextInsideImage__13RedBallDirectFP9AnimWorld @ 1000d2a0 ====

void .debug::_NextInsideImage__13RedBallDirectFP9AnimWorld(int param_1,int param_2)

{
  if (*(int *)(param_1 + 0x15e) == param_2) {
    return;
  }
  *(undefined4 *)(param_1 + 0x156) = *(undefined4 *)PTR_DAT_100ab0b4;
  *(int *)(param_1 + 0x162) = param_2;
  return;
}


// ==== .MakeObject__13RedBallDirectFP9WorldItem @ 1000d300 ====

longlong .debug::_MakeObject__13RedBallDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x174);
  if (lVar1 != 0) {
    ___ct__13RedBallDirectFv();
  }
  return lVar1;
}


// ==== .CheckDoors__13RedBallDirectFv @ 1000d380 ====

void .debug::_CheckDoors__13RedBallDirectFv(int param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  
  puVar2 = PTR_DAT_100ab0b4;
  if (*(float *)PTR_DAT_100ab0b4 != *(float *)(param_1 + 0x156)) {
    return;
  }
  if (*(short *)(param_1 + 0x15c) != 0) {
    return;
  }
  if (*(int *)(param_1 + 0x162) == 0) {
    return;
  }
  *(int *)(param_1 + 0x15e) = *(int *)(param_1 + 0x162);
  uVar1 = *(undefined4 *)(puVar2 + 4);
  *(undefined4 *)(param_1 + 0x162) = 0;
  *(undefined1 *)(param_1 + 0x16e) = 0;
  *(undefined2 *)(param_1 + 0x16c) = 0;
  *(undefined4 *)(param_1 + 0x156) = uVar1;
  return;
}


// ==== .SetInsideTransferMode__13RedBallDirectFs @ 1000d400 ====

void .debug::_SetInsideTransferMode__13RedBallDirectFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x16a) = param_2;
  return;
}


// ==== .DrawInsideNumbers__13RedBallDirectFv @ 1000d450 ====

void .debug::_DrawInsideNumbers__13RedBallDirectFv(int param_1)

{
  short sVar1;
  short sVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  undefined1 local_20 [32];
  
  if (*(int *)(param_1 + 0x166) != 0) {
    _NextInsideImage__13RedBallDirectFP9AnimWorld();
    iVar3 = *(int *)(param_1 + 0x1c);
    sVar1 = *(short *)(param_1 + 0x13e);
    sVar2 = *(short *)(param_1 + 0x142);
    iVar4 = iVar3 / 10 + (iVar3 >> 0x1f);
    sVar5 = (short)iVar4 - (short)(iVar4 >> 0x1f);
    sVar6 = (short)iVar3 + sVar5 * -10;
    if (sVar5 == 0) {
      .glue::OffsetRect(local_20,(short)(((int)(short)(sVar1 + (short)(((int)sVar2 - (int)sVar1) / 2
                                                                      )) - (int)sVar1) / 2),0);
      _CopyTo__9OffScreenFP9OffScreensP4Rects
                (*(undefined4 *)(param_1 + 0x166),*(undefined4 *)(param_1 + 0xf2),0x24,local_20,
                 sVar6);
    }
    else {
      _CopyTo__9OffScreenFP9OffScreensP4Rects
                (*(undefined4 *)(param_1 + 0x166),*(undefined4 *)(param_1 + 0xf2),0x24,local_20);
      .glue::OffsetRect(local_20,(short)(((int)sVar2 - (int)sVar1) / 2),0);
      _CopyTo__9OffScreenFP9OffScreensP4Rects
                (*(undefined4 *)(param_1 + 0x166),*(undefined4 *)(param_1 + 0xf2),0x24,local_20,
                 sVar6);
    }
  }
  return;
}


// ==== .LoadArtPieces__13RedBallDirectFPcPcPc @ 1000d600 ====

void .debug::_LoadArtPieces__13RedBallDirectFPcPcPc
               (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  
  _LoadArtPieces__9AnimGaugeFPcPcPc();
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_4);
  *(undefined4 *)(param_1 + 0x166) = uVar1;
  return;
}


// ==== .DrawInsideRobot__13RedBallDirectFv @ 1000d690 ====

void .debug::_DrawInsideRobot__13RedBallDirectFv(int param_1)

{
  short sVar1;
  short sVar2;
  short sVar4;
  int iVar3;
  undefined2 uVar5;
  short sVar6;
  undefined1 auStack_50 [8];
  short local_48 [4];
  undefined1 local_40 [64];
  
  if ((*(int *)(param_1 + 0x15e) != 0) && (sVar4 = _GetObjectID__9GDCObjectFv(), sVar4 != -1)) {
    sVar4 = _GetNumFrames__9OffScreenFv(*(undefined4 *)(param_1 + 0x15e));
    if (sVar4 < 2) {
      *(undefined2 *)(param_1 + 0x16c) = 0;
    }
    else {
      if (*(char *)(param_1 + 0x16e) == '\0') {
        *(short *)(param_1 + 0x16c) = *(short *)(param_1 + 0x16c) + -1;
      }
      else {
        *(short *)(param_1 + 0x16c) = *(short *)(param_1 + 0x16c) + 1;
      }
      if (*(short *)(param_1 + 0x16c) < 0) {
        *(undefined2 *)(param_1 + 0x16c) = 0;
        *(undefined1 *)(param_1 + 0x16e) = 1;
      }
      else if (sVar4 <= *(short *)(param_1 + 0x16c)) {
        *(short *)(param_1 + 0x16c) = sVar4 + -1;
        *(undefined1 *)(param_1 + 0x16e) = 0;
      }
    }
    sVar4 = *(short *)(param_1 + 0x13c);
    sVar1 = *(short *)(param_1 + 0x13e);
    sVar2 = *(short *)(param_1 + 0x140);
    sVar6 = *(short *)(param_1 + 0x142);
    .glue::OffsetRect(local_40,-sVar1,-sVar4);
    sVar6 = sVar6 - sVar1;
    sVar2 = sVar2 - sVar4;
    .glue::InsetRect(local_40,(sVar6 >> 3) + (sVar6 >> 4),(sVar2 >> 3) + (sVar2 >> 4));
    iVar3 = *(int *)(param_1 + 0x15e);
    if (*(short *)(iVar3 + 4) == 0x80) {
      iVar3 = _GetAnimWorldFromFrame__10MultiWorldFs(iVar3,*(undefined2 *)(param_1 + 0x16c));
      _GetOffsetFromFrame__10MultiWorldFs
                (auStack_50,*(undefined4 *)(param_1 + 0x15e),*(undefined2 *)(param_1 + 0x16c));
      uVar5 = 0;
    }
    else {
      uVar5 = *(undefined2 *)(param_1 + 0x16c);
    }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(iVar3,uVar5,local_48);
    _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
              (iVar3,*(undefined4 *)(param_1 + 0xf2),*(undefined2 *)(param_1 + 0x16a),local_40,
               local_48);
  }
  return;
}


// ==== .AddToScene__13RedBallDirectFP6Camera @ 1000dab0 ====

void .debug::_AddToScene__13RedBallDirectFP6Camera(int param_1,undefined8 param_2)

{
  int local_4c;
  undefined1 local_20 [32];
  
  if (*(int *)(param_1 + 0x1c) == 0) {
    _AddToScene__9AnimGaugeFP6Camera();
  }
  else if (0 < *(int *)(param_1 + 0x1c)) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(*(undefined4 *)(param_1 + 0xf2),local_20);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
    FUN_100a3200(param_1);
    _AddToScene__16ForegroundDirectFP6Camera(param_1,param_2);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    FUN_100a3200(*(undefined4 *)(local_4c + 0x5350),param_1,param_1 + 0x13c);
  }
  return;
}


// ==== .SetInsideScale__13RedBallDirectFf @ 1000dba0 ====

void .debug::_SetInsideScale__13RedBallDirectFf(double param_1,int param_2)

{
  *(float *)(param_2 + 0x170) = (float)param_1;
  return;
}
