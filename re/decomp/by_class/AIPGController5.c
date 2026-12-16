// ==== .__ct__15AIPGController5Fv @ 10094950 ====

undefined4 * .debug::___ct__15AIPGController5Fv(undefined4 *param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  double dVar3;
  
  puVar1 = PTR_DAT_100ab470;
  ppuVar2 = &_toc;
  ___ct__15AIPGController4Fv();
  dVar3 = (double)*(float *)puVar1;
  *param_1 = ppuVar2 + 0xd6f;
  *(undefined2 *)(param_1 + 0x35) = 0x78;
  param_1[0x81] = 0;
  *(undefined2 *)((int)param_1 + 0x15a) = 500;
  *(undefined2 *)(param_1 + 0x85) = 0x96;
  *(undefined2 *)((int)param_1 + 0x216) = 0xf;
  *(undefined2 *)(param_1 + 0x86) = 10;
  _SetVector(dVar3,dVar3,dVar3,param_1 + 0x82);
  _ComputeSmartsRate__15AIPGController5Fv(param_1);
  return param_1;
}


// ==== .__dt__15AIPGController5Fv @ 10094a20 ====

undefined4 * .debug::___dt__15AIPGController5Fv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b598c;
    if (param_1[0x81] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0x81],1);
      param_1[0x81] = 0;
    }
    ___dt__15AIPGController4Fv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DrawDebugInfo__15AIPGController5FP6Window @ 10094ae0 ====

void .debug::_DrawDebugInfo__15AIPGController5FP6Window(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  undefined4 local_20;
  undefined4 local_1c [7];
  
  ppuVar1 = &_toc;
  _DrawDebugString__6WindowFPc(param_2,s_AI_Controller_5_Info__100b5a08);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined4 *)(param_1 + 0xd0),s_Current_AI_Time_100b5a1e);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0xd4),s_Current_Move_Rate_100b5a2e);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x15a),s_Builder_Need_100b5a40);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x15c),s_Striker_Need_100b5a4d);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x15e),s_Hacker_Need_100b5a5a);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x216),s_Builder_Aggression_100b5a66);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x218),s_Striker_Aggression_100b5a79);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x214),s_Hacker_Aggression_100b5a8c);
  _DrawNumber__6WindowFUlPc(param_2,ppuVar1[0x19a3],s_Time_Passed_100b5a9e);
  if (*(int *)(param_1 + 0x204) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    uVar2 = FUN_100a3200();
    _DrawNumber__6WindowFUlPc(param_2,uVar2,s_AI_Event_Count_100b5aaa);
  }
  uVar2 = FUN_1009c590((double)*(float *)(param_1 + 0x11a));
  _DrawNumber__6WindowFUlPc(param_2,uVar2,s_Search_Direction_100b5ab9);
  uVar2 = FUN_1009c590((double)*(float *)(param_1 + 0x126));
  _DrawNumber__6WindowFUlPc(param_2,uVar2,s_Search_Distance_100b5aca);
  if (*(int *)(param_1 + 0xc) != 0) {
    _GetHomeTileIndex__17PlayerPieceSpriteFPlPl(*(int *)(param_1 + 0xc),&local_20,local_1c);
    _DrawNumber__6WindowFUlPc(param_2,local_20,s_Home_Tile_X_100b5ada);
    _DrawNumber__6WindowFUlPc(param_2,local_1c[0],s_Home_Tile_Z_100b5ae6);
  }
  return;
}


// ==== .HandleNextAIEvent__15AIPGController5Fv @ 10094cd0 ====

ulonglong .debug::_HandleNextAIEvent__15AIPGController5Fv(int param_1)

{
  int iVar2;
  undefined8 uVar1;
  ulonglong uVar3;
  int local_4c;
  undefined1 local_20 [4];
  byte local_1c;
  byte local_1b;
  undefined1 local_1a;
  undefined1 local_19;
  
  uVar3 = 0;
  if (*(int *)(param_1 + 0x204) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    iVar2 = FUN_100a3200();
    if (iVar2 < 1) {
      *(undefined2 *)(param_1 + 0x1ee) = 1;
    }
    else {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
      uVar1 = FUN_100a3200(*(undefined4 *)(param_1 + 0x204),*(undefined4 *)(local_4c + -0x7408),
                           *(undefined4 *)(param_1 + 0x16c));
      if ((int)uVar1 == -1) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x204),*(undefined4 *)(local_4c + -0x740c),local_20);
        *(undefined2 *)(param_1 + 0x1ee) = 1000;
      }
      else {
        _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x204),uVar1,&local_1c);
        if (0x27 < local_1c) {
          uVar3 = _BuildRobotAtLocation__15AIPGController5Fsss(param_1,local_1c,local_1a,local_19);
        }
        if ((uVar3 & 0xff) == 0) {
          *(ushort *)(param_1 + 0x1ee) = (ushort)local_1b;
        }
        else {
          *(undefined2 *)(param_1 + 0x1ee) = 1;
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x204),uVar1);
        }
      }
    }
  }
  return uVar3;
}


// ==== .GetFirstAffordableEvent__15AIPGController5Fll @ 10094e40 ====

undefined8 .debug::_GetFirstAffordableEvent__15AIPGController5Fll(undefined8 param_1,int param_2)

{
  undefined8 uVar1;
  byte bStack_f;
  
  bStack_f = (byte)((ulonglong)param_1 >> 0x10);
  uVar1 = 0;
  if ((int)(uint)bStack_f <= param_2) {
    uVar1 = param_1;
  }
  return uVar1;
}


// ==== .AddAIEvent__15AIPGController5Fcccc @ 10094eb0 ====

void .debug::_AddAIEvent__15AIPGController5Fcccc
               (int param_1,char param_2,undefined1 param_3,char param_4,char param_5)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  undefined **ppuVar4;
  int iVar5;
  undefined4 local_30;
  int local_2c;
  int local_28 [10];
  
  ppuVar4 = &_toc;
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x204,10);
  if (*(int *)(param_1 + 0x204) != 0) {
    if ('&' < param_2) {
      param_3 = _GetRobotCost__13PowerGridGameFs(ppuVar4[0x14d4]);
    }
    local_30 = CONCAT31(CONCAT21(CONCAT11(param_2,param_3),param_4),param_5);
    _GetHomeTileIndex__17PlayerPieceSpriteFPlPl(uVar1,&local_2c,local_28);
    uVar2 = param_5 - local_28[0] >> 0x1f;
    uVar3 = param_4 - local_2c >> 0x1f;
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    if (((int)(((uVar3 ^ param_4 - local_2c) - uVar3) + ((uVar2 ^ param_5 - local_28[0]) - uVar2)) <
         3) && (iVar5 = FUN_100a3200(), 1 < iVar5)) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x204),local_30,0);
    }
    else {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      iVar5 = FUN_100a3200();
      if (iVar5 < 6) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x204),local_30);
      }
    }
  }
  return;
}


// ==== .BuildRobotAtLocation__15AIPGController5Fsss @ 10095030 ====

ulonglong .debug::_BuildRobotAtLocation__15AIPGController5Fsss
                    (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong uVar1;
  
  if (((short)param_3 != 0) || ((short)param_4 != 0)) {
    _TileCorner2World(param_3,param_4,param_1 + 0x130);
  }
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
  uVar1 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),param_2);
  return ((-uVar1 | uVar1) & 0xffffffff) >> 0x1f;
}


// ==== .ComputeNeeds__15AIPGController5Fv @ 100950f0 ====

void .debug::_ComputeNeeds__15AIPGController5Fv(int param_1)

{
  undefined4 uVar1;
  short sVar3;
  short sVar4;
  ulonglong uVar2;
  char cVar6;
  short sVar5;
  short sVar7;
  short sVar8;
  short sVar9;
  longlong lVar10;
  short sVar11;
  ulonglong uVar12;
  
  uVar1 = DAT_100b7720;
  uVar12 = (ulonglong)*(uint *)(param_1 + 0xc);
  _CheckAggression__15AIPGController5Fv();
  sVar3 = _GetClassCount__17PlayerPieceSpriteFs(uVar12,0);
  if ((int)sVar3 < *(int *)(param_1 + 0x17c)) {
    *(short *)(param_1 + 0x15a) =
         *(short *)(param_1 + 0x15a) +
         (short)(((int)*(short *)(param_1 + 0x21a) * (*(int *)(param_1 + 0x17c) - (int)sVar3)) /
                (int)*(short *)(param_1 + 0x216));
  }
  sVar3 = _GetClassCount__17PlayerPieceSpriteFs(uVar12,1);
  sVar9 = 0;
  sVar8 = 0;
  sVar7 = 0;
  sVar4 = _GetNumPlayers__13PowerGridGameFv(uVar1);
  sVar11 = 0;
  lVar10 = 0;
  while( true ) {
    if (sVar4 <= (short)lVar10) break;
    uVar2 = _GetPlayer__13PowerGridGameFs(uVar1,lVar10);
    if (((uVar2 != 0) && (cVar6 = _IsInGame__17PlayerPieceSpriteFv(), cVar6 != '\0')) &&
       ((uVar2 & 0xffffffff) != uVar12)) {
      sVar5 = _GetClassCount__17PlayerPieceSpriteFs(uVar2,0);
      sVar9 = sVar9 + sVar5;
      sVar5 = _GetClassCount__17PlayerPieceSpriteFs(uVar2,1);
      sVar8 = sVar8 + sVar5;
      sVar5 = _GetClassCount__17PlayerPieceSpriteFs(uVar2,2);
      sVar7 = sVar7 + sVar5;
      sVar11 = sVar11 + 1;
    }
    lVar10 = lVar10 + 1;
  }
  sVar4 = sVar8 + sVar7 * 2 +
          (short)((int)(((longlong)sVar9 & 0xffffffffU) >> 0x1f) + (int)sVar9 >> 1) + 1;
  if (0 < sVar11) {
    sVar4 = sVar4 / sVar11;
  }
  if (sVar3 < sVar4) {
    *(short *)(param_1 + 0x15c) =
         *(short *)(param_1 + 0x15c) +
         (short)(((int)*(short *)(param_1 + 0x21a) * ((int)sVar4 - (int)sVar3)) /
                (int)*(short *)(param_1 + 0x218));
  }
  sVar3 = _GetClassCount__17PlayerPieceSpriteFs(uVar12,2);
  if ((int)sVar3 < *(int *)(param_1 + 0x174)) {
    *(short *)(param_1 + 0x15e) =
         *(short *)(param_1 + 0x15e) +
         (short)(((int)*(short *)(param_1 + 0x21a) * (*(int *)(param_1 + 0x174) - (int)sVar3)) /
                (int)*(short *)(param_1 + 0x214));
  }
  _LimitNeeds__15AIPGController4Fv(param_1);
  *(short *)(param_1 + 0x158) = *(short *)(param_1 + 0x158) + *(short *)(param_1 + 0x162);
  *(short *)(param_1 + 0x15a) = *(short *)(param_1 + 0x15a) + *(short *)(param_1 + 0x164);
  *(short *)(param_1 + 0x15c) = *(short *)(param_1 + 0x15c) + *(short *)(param_1 + 0x166);
  *(short *)(param_1 + 0x15e) = *(short *)(param_1 + 0x15e) + *(short *)(param_1 + 0x168);
  *(short *)(param_1 + 0x160) = *(short *)(param_1 + 0x160) + *(short *)(param_1 + 0x16a);
  *(undefined2 *)(param_1 + 0x162) = 0;
  *(undefined2 *)(param_1 + 0x164) = 0;
  *(undefined2 *)(param_1 + 0x166) = 0;
  *(undefined2 *)(param_1 + 0x168) = 0;
  *(undefined2 *)(param_1 + 0x16a) = 0;
  return;
}


// ==== .CheckNeeds__15AIPGController5Fv @ 10095380 ====

void .debug::_CheckNeeds__15AIPGController5Fv(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  char cVar8;
  short sVar6;
  undefined2 uVar7;
  int iVar5;
  undefined1 uVar9;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 local_2c [44];
  
  uVar3 = DAT_100b7720;
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  if ((*(float *)PTR_DAT_100ab470 == *(float *)(param_1 + 0x208)) &&
     (*(float *)PTR_DAT_100ab470 == *(float *)(param_1 + 0x20c))) {
    _GetPosition__5ThingFP5RwV3d(uVar1,local_2c);
  }
  _World2Tile(local_2c,&local_30,&local_2e);
  uVar9 = (undefined1)local_30;
  uVar4 = (undefined1)local_2e;
  if (499 < *(short *)(param_1 + 0x15a)) {
    *(undefined2 *)(param_1 + 0x15a) = 0;
    if (*(short *)(param_1 + 0x1f0) == 0) {
      _AddAIEvent__15AIPGController5Fcccc
                (param_1,(char)*(undefined2 *)(param_1 + 0x1f2) + '\'',0,uVar9,uVar4);
    }
    else {
      sVar6 = _GetRobotCost__13PowerGridGameFs(uVar3,*(short *)(param_1 + 0x1f2) + 0x27);
      if (*(int *)(param_1 + 0x16c) < (int)sVar6) {
        _AddAIEvent__15AIPGController5Fcccc
                  (param_1,(char)*(undefined2 *)(param_1 + 0x1f0) + '\'',0,uVar9,uVar4);
      }
      else {
        _AddAIEvent__15AIPGController5Fcccc
                  (param_1,(char)*(undefined2 *)(param_1 + 0x1f2) + '\'',0,uVar9,uVar4);
      }
    }
  }
  if (499 < *(short *)(param_1 + 0x15e)) {
    *(short *)(param_1 + 0x15c) = *(short *)(param_1 + 0x15c) + 0xfa;
  }
  if (499 < *(short *)(param_1 + 0x15c)) {
    *(undefined2 *)(param_1 + 0x15c) = 0;
    if (*(short *)(param_1 + 500) == 0) {
      _AddAIEvent__15AIPGController5Fcccc
                (param_1,(char)*(undefined2 *)(param_1 + 0x1f6) + ',',0,uVar9,uVar4);
    }
    else {
      sVar6 = _GetRobotCost__13PowerGridGameFs(uVar3,*(short *)(param_1 + 0x1f6) + 0x2c);
      if (*(int *)(param_1 + 0x16c) < (int)sVar6) {
        _AddAIEvent__15AIPGController5Fcccc
                  (param_1,(char)*(undefined2 *)(param_1 + 500) + ',',0,uVar9,uVar4);
      }
      else {
        _AddAIEvent__15AIPGController5Fcccc
                  (param_1,(char)*(undefined2 *)(param_1 + 0x1f6) + ',',0,uVar9,uVar4);
      }
    }
  }
  sVar6 = *(short *)(param_1 + 0x15e);
  if (499 < sVar6) {
    iVar5 = *(int *)(param_1 + 0x16c);
    if (iVar5 < 0x65) {
      *(undefined2 *)(param_1 + 0x15e) = 0;
    }
    else if (iVar5 < 0xc9) {
      iVar5 = (sVar6 * 5) / 10 + (sVar6 * 5 >> 0x1f);
      *(short *)(param_1 + 0x15e) = (short)iVar5 - (short)(iVar5 >> 0x1f);
    }
    else if (iVar5 < 0x191) {
      uVar2 = (int)sVar6 << 3;
      iVar5 = (int)uVar2 / 10 + ((int)(uVar2 | (uint)(int)sVar6 >> 0x1d) >> 0x1f);
      *(short *)(param_1 + 0x15e) = (short)iVar5 - (short)(iVar5 >> 0x1f);
    }
    if (*(short *)(param_1 + 0x1f8) == 0) {
      _AddAIEvent__15AIPGController5Fcccc
                (param_1,(char)*(undefined2 *)(param_1 + 0x1fa) + '1',0,uVar9,uVar4);
    }
    else {
      sVar6 = _GetRobotCost__13PowerGridGameFs(uVar3,*(short *)(param_1 + 0x1fa) + 0x31);
      if (*(int *)(param_1 + 0x16c) < (int)sVar6) {
        _AddAIEvent__15AIPGController5Fcccc
                  (param_1,(char)*(undefined2 *)(param_1 + 0x1f8) + '1',0,uVar9,uVar4);
      }
      else {
        _AddAIEvent__15AIPGController5Fcccc
                  (param_1,(char)*(undefined2 *)(param_1 + 0x1fa) + '1',0,uVar9,uVar4);
      }
    }
  }
  cVar8 = _HandleNextAIEvent__15AIPGController5Fv(param_1);
  if (cVar8 == '\0') {
    iVar5 = *(int *)(param_1 + 0x16c);
    _BuildPosts__15AIPGController4FP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
    if (((iVar5 == *(int *)(param_1 + 0x16c)) &&
        ((int)*(short *)(param_1 + 0x1ee) < *(int *)(param_1 + 0x16c))) &&
       (*(char *)(param_1 + 0xfe) == '\0')) {
      sVar6 = _GetPostOwner__5BoardFss(DAT_100b8abc,local_30,local_2e);
      if ((sVar6 == 0) &&
         (cVar8 = _OwnedTileAdjacent__5BoardFllUc
                            (DAT_100b8abc,local_30,local_2e,*(ushort *)(param_1 + 0xfc) & 0xff),
         cVar8 == '\0')) {
        uVar7 = _GetEnergyCost__13PowerGridGameFs(uVar3,0x27);
        cVar8 = _TakeEnergy__17PlayerPieceSpriteFUlUc(uVar1,uVar7,0);
        if ((cVar8 != '\0') &&
           (iVar5 = _PlantPost__5BoardFllss
                              (DAT_100b8abc,local_30,local_2e,*(undefined2 *)(param_1 + 0xfc),10),
           iVar5 == 0)) {
          _RestoreEnergy__17PlayerPieceSpriteFUl(uVar1,uVar7);
        }
      }
                    /* VCALL slot 0x78: AddToScene | DoRandomMove | GetAnimationFrameCount |
                       HandleKeyDown | Refresh | StartPush */
      FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc));
    }
  }
  return;
}


// ==== .PossibleTarget__15AIPGController5FP5Thing @ 10095830 ====

void .debug::_PossibleTarget__15AIPGController5FP5Thing(int param_1,longlong param_2)

{
  undefined **ppuVar1;
  short sVar2;
  short sVar3;
  
  ppuVar1 = &_toc;
  if ((param_2 != 0) && (*(int *)(param_1 + 0xc) != 0)) {
    sVar2 = _GetOwner__11PieceSpriteFv();
    sVar3 = _GetOwner__11PieceSpriteFv(param_2);
    if (sVar3 != sVar2) {
      sVar2 = _GetType__5ThingFv(param_2);
      if ((int)sVar2 - 0x27U < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x100958b0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)ppuVar1[sVar2 + 0xd38])();
        return;
      }
    }
  }
  return;
}


// ==== .FindCheapestEvent__15AIPGController5Fll @ 10095a30 ====

undefined8 .debug::_FindCheapestEvent__15AIPGController5Fll(undefined4 param_1,ushort *param_2)

{
  byte bStack_f;
  
  bStack_f = (byte)((uint)param_1 >> 0x10);
  if ((short)(ushort)bStack_f < (short)*param_2) {
    *param_2 = (ushort)bStack_f;
  }
  return 0;
}


// ==== .ResetMoveRate__15AIPGController5Fv @ 10095a90 ====

void .debug::_ResetMoveRate__15AIPGController5Fv(int param_1)

{
  *(undefined4 *)(param_1 + 0xd0) = 0;
  return;
}


// ==== .DoMethod__15AIPGController5FUlUl @ 10095ae0 ====

void .debug::_DoMethod__15AIPGController5FUlUl(void)

{
  _DoMethod__10ControllerFUlUl();
  return;
}


// ==== .PostAttacked__15AIPGController5FsP5RwV3d @ 10095b40 ====

void .debug::_PostAttacked__15AIPGController5FsP5RwV3d
               (int param_1,short param_2,undefined4 *param_3)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  
  if (param_2 == 0x34) {
LAB_10095ba0:
    *(short *)(param_1 + 0x166) = *(short *)(param_1 + 0x166) + 0x4b;
    *(short *)(param_1 + 0x164) = *(short *)(param_1 + 0x164) + 0xf;
  }
  else {
    if (0x33 < param_2) {
      if (param_2 == 0x36) {
        *(short *)(param_1 + 0x166) = *(short *)(param_1 + 0x166) + 0x4b;
        *(short *)(param_1 + 0x164) = *(short *)(param_1 + 0x164) + 0xf;
      }
      else if (0x35 < param_2) {
        return;
      }
      *(short *)(param_1 + 0x166) = *(short *)(param_1 + 0x166) + 0x4b;
      *(short *)(param_1 + 0x164) = *(short *)(param_1 + 0x164) + 0xf;
      goto LAB_10095ba0;
    }
    if (param_2 == 0x32) goto LAB_10095bd0;
    if (param_2 < 0x32) {
      return;
    }
  }
  *(short *)(param_1 + 0x166) = *(short *)(param_1 + 0x166) + 0x4b;
  *(short *)(param_1 + 0x164) = *(short *)(param_1 + 0x164) + 0xf;
LAB_10095bd0:
  *(short *)(param_1 + 0x166) = *(short *)(param_1 + 0x166) + 0x4b;
  *(short *)(param_1 + 0x164) = *(short *)(param_1 + 0x164) + 0xf;
  uVar1 = *param_3;
  *(undefined4 *)(param_1 + 0x130) = uVar1;
  uVar2 = param_3[1];
  *(undefined4 *)(param_1 + 0x134) = uVar2;
  uVar3 = param_3[2];
  *(undefined4 *)(param_1 + 0x138) = uVar3;
  *(undefined4 *)(param_1 + 0x208) = uVar1;
  *(undefined4 *)(param_1 + 0x20c) = uVar2;
  *(undefined4 *)(param_1 + 0x210) = uVar3;
  return;
}


// ==== .CheckAggression__15AIPGController5Fv @ 10095c50 ====

void .debug::_CheckAggression__15AIPGController5Fv(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  short sVar6;
  ulonglong uVar4;
  char cVar7;
  int iVar5;
  short sVar8;
  longlong lVar9;
  
  uVar2 = DAT_100b7720;
  iVar3 = *(int *)(param_1 + 0x16c);
  uVar1 = *(uint *)(param_1 + 0xc);
  if (iVar3 < 0x65) {
    *(undefined2 *)(param_1 + 0x214) = 0x7d;
    *(undefined2 *)(param_1 + 0x216) = 0xf;
    *(undefined2 *)(param_1 + 0x218) = 10;
  }
  else if (iVar3 < 0xc9) {
    *(undefined2 *)(param_1 + 0x214) = 100;
    *(undefined2 *)(param_1 + 0x216) = 0xd;
    *(undefined2 *)(param_1 + 0x218) = 8;
  }
  else if (iVar3 < 0x12d) {
    *(undefined2 *)(param_1 + 0x214) = 0x4b;
    *(undefined2 *)(param_1 + 0x216) = 0xb;
    *(undefined2 *)(param_1 + 0x218) = 6;
  }
  else if (iVar3 < 0x191) {
    *(undefined2 *)(param_1 + 0x214) = 0x32;
    *(undefined2 *)(param_1 + 0x216) = 9;
    *(undefined2 *)(param_1 + 0x218) = 4;
  }
  else {
    *(undefined2 *)(param_1 + 0x214) = 0x19;
    *(undefined2 *)(param_1 + 0x216) = 7;
    *(undefined2 *)(param_1 + 0x218) = 3;
  }
  sVar6 = _GetNumPlayers__13PowerGridGameFv(uVar2);
  iVar3 = 0;
  sVar8 = 0;
  lVar9 = 0;
  while( true ) {
    if (sVar6 <= (short)lVar9) break;
    uVar4 = _GetPlayer__13PowerGridGameFs(uVar2,lVar9);
    if (((uVar4 != 0) && (cVar7 = _IsInGame__17PlayerPieceSpriteFv(), cVar7 != '\0')) &&
       ((uVar4 & 0xffffffff) != (ulonglong)uVar1)) {
      sVar8 = sVar8 + 1;
      iVar5 = _GetCurrentEnergy__17PlayerPieceSpriteFv(uVar4);
      iVar3 = iVar3 + iVar5;
    }
    lVar9 = lVar9 + 1;
  }
  if (0 < sVar8) {
    if (((99 < *(int *)(param_1 + 0x16c)) && (0 < iVar3 / (int)sVar8)) &&
       (iVar3 = *(int *)(param_1 + 0x16c) / (iVar3 / (int)sVar8), 1 < iVar3)) {
      if (iVar3 < 3) {
        uVar1 = (int)*(short *)(param_1 + 0x214) << 3;
        iVar3 = (int)uVar1 / 10 +
                ((int)(uVar1 | (uint)(int)*(short *)(param_1 + 0x214) >> 0x1d) >> 0x1f);
        *(short *)(param_1 + 0x214) = (short)iVar3 - (short)(iVar3 >> 0x1f);
        uVar1 = (int)*(short *)(param_1 + 0x218) << 3;
        iVar3 = (int)uVar1 / 10 +
                ((int)(uVar1 | (uint)(int)*(short *)(param_1 + 0x218) >> 0x1d) >> 0x1f);
        *(short *)(param_1 + 0x218) = (short)iVar3 - (short)(iVar3 >> 0x1f);
      }
      else if (iVar3 < 4) {
        iVar3 = *(short *)(param_1 + 0x214) * 6;
        iVar3 = iVar3 / 10 + (iVar3 >> 0x1f);
        *(short *)(param_1 + 0x214) = (short)iVar3 - (short)(iVar3 >> 0x1f);
        iVar3 = *(short *)(param_1 + 0x218) * 6;
        iVar3 = iVar3 / 10 + (iVar3 >> 0x1f);
        *(short *)(param_1 + 0x218) = (short)iVar3 - (short)(iVar3 >> 0x1f);
      }
      else {
        uVar1 = (int)*(short *)(param_1 + 0x214) << 2;
        iVar3 = (int)uVar1 / 10 +
                ((int)(uVar1 | (uint)(int)*(short *)(param_1 + 0x214) >> 0x1e) >> 0x1f);
        *(short *)(param_1 + 0x214) = (short)iVar3 - (short)(iVar3 >> 0x1f);
        uVar1 = (int)*(short *)(param_1 + 0x218) << 2;
        iVar3 = (int)uVar1 / 10 +
                ((int)(uVar1 | (uint)(int)*(short *)(param_1 + 0x218) >> 0x1e) >> 0x1f);
        *(short *)(param_1 + 0x218) = (short)iVar3 - (short)(iVar3 >> 0x1f);
      }
    }
  }
  return;
}


// ==== .ComputeSmartsRate__15AIPGController5Fv @ 10095ef0 ====

void .debug::_ComputeSmartsRate__15AIPGController5Fv(int param_1)

{
  *(undefined2 *)(param_1 + 0x21a) = 4;
  return;
}


// ==== .DoRandomMove__15AIPGController5FP5Thing @ 10095f40 ====

void .debug::_DoRandomMove__15AIPGController5FP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  short sVar3;
  short sVar4;
  double dVar5;
  undefined1 auStack_30 [2];
  undefined1 auStack_2e [2];
  float local_2c;
  float local_28;
  float local_24;
  
  ppuVar2 = &_toc;
  sVar3 = _GetRandom(3);
  sVar4 = _GetRandom(3);
  _GetPosition__5ThingFP5RwV3d(param_2,&local_2c);
  dVar5 = *(double *)ppuVar2[-0x1bdb];
  puVar1 = ppuVar2[0x14df];
  _World2Tile(&local_2c,auStack_30,auStack_2e);
  _MoveTo__5ThingFfff((double)((float)((double)CONCAT44(0x43300000,
                                                        (int)(short)(sVar3 + -1) ^ 0x80000000) -
                                      dVar5) * (float)puVar1 + local_2c),(double)local_28,
                      (double)((float)((double)CONCAT44(0x43300000,
                                                        (int)(short)(sVar4 + -1) ^ 0x80000000) -
                                      dVar5) * (float)puVar1 + local_24),param_2);
  return;
}
