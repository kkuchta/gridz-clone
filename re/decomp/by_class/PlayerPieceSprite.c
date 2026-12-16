// ==== .__ct__17PlayerPieceSpriteFv @ 1008c140 ====

undefined4 * .debug::___ct__17PlayerPieceSpriteFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  short sVar2;
  undefined4 *puVar3;
  
  ppuVar1 = &_toc;
  ___ct__11PieceSpriteFv();
  *param_1 = ppuVar1 + 0xb55;
  *(undefined2 *)(param_1 + 1) = 0xa3;
  *(undefined4 *)((int)param_1 + 0x14e) = 0x19;
  *(undefined4 *)((int)param_1 + 0x152) = 0;
  *(undefined2 *)(param_1 + 4) = 0x13;
  *(undefined1 *)((int)param_1 + 0x18e) = 1;
  *(undefined1 *)((int)param_1 + 399) = 0;
  *(undefined1 *)(param_1 + 100) = 0;
  *(undefined2 *)(param_1 + 0x60) = 0;
  *(undefined2 *)((int)param_1 + 0x182) = 0;
  *(undefined2 *)(param_1 + 0x62) = 0;
  *(undefined2 *)((int)param_1 + 0x18a) = 0;
  *(undefined2 *)(param_1 + 0x61) = 0;
  *(undefined2 *)((int)param_1 + 0x186) = 0;
  puVar3 = param_1;
  for (sVar2 = 0; sVar2 < 9; sVar2 = sVar2 + 8) {
    *(undefined2 *)((int)puVar3 + 0x15e) = 0;
    *(undefined2 *)(puVar3 + 0x58) = 0;
    *(undefined2 *)((int)puVar3 + 0x162) = 0;
    *(undefined2 *)(puVar3 + 0x59) = 0;
    *(undefined2 *)((int)puVar3 + 0x166) = 0;
    *(undefined2 *)(puVar3 + 0x5a) = 0;
    *(undefined2 *)((int)puVar3 + 0x16a) = 0;
    *(undefined2 *)(puVar3 + 0x5b) = 0;
    puVar3 = puVar3 + 4;
  }
  *(undefined2 *)((int)param_1 + sVar2 * 2 + 0x15e) = 0;
  *(undefined4 *)((int)param_1 + 0x192) = 0;
  return param_1;
}


// ==== .__dt__17PlayerPieceSpriteFv @ 1008c250 ====

undefined4 * .debug::___dt__17PlayerPieceSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5124;
    ___dt__11PieceSpriteFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DrawDebugInfo__17PlayerPieceSpriteFP6Window @ 1008c2f0 ====

void .debug::_DrawDebugInfo__17PlayerPieceSpriteFP6Window(int param_1,undefined8 param_2)

{
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x182),s_Active_Posts_100b51b8);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x180),s_Inactive_Posts_100b51c5);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .ResetLimits__17PlayerPieceSpriteFv @ 1008c3c0 ====

void .debug::_ResetLimits__17PlayerPieceSpriteFv(int param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  _GetWorldLimits(param_1 + 0x118,param_1 + 0x124);
  *(undefined4 *)(param_1 + 0x11c) = *(undefined4 *)ppuVar1[-0x1bee];
  return;
}


// ==== .AddEnergy__17PlayerPieceSpriteFUl @ 1008c440 ====

undefined4 .debug::_AddEnergy__17PlayerPieceSpriteFUl(int param_1,int param_2)

{
  undefined4 uVar1;
  uint uVar2;
  short sVar3;
  
  uVar1 = DAT_100b7720;
  *(int *)(param_1 + 0x152) = *(int *)(param_1 + 0x152) + param_2;
  sVar3 = _GetEnergyAcumRate__13PowerGridGameFv(uVar1);
  while ((uint)(int)sVar3 <= *(uint *)(param_1 + 0x152)) {
    *(int *)(param_1 + 0x152) = *(int *)(param_1 + 0x152) - (int)sVar3;
    uVar2 = *(int *)(param_1 + 0x14e) + 1;
    *(uint *)(param_1 + 0x14e) = uVar2;
    if (0x7fff < uVar2) {
      *(undefined4 *)(param_1 + 0x14e) = 0x7fff;
    }
  }
  return *(undefined4 *)(param_1 + 0x14e);
}


// ==== .TakeEnergy__17PlayerPieceSpriteFUlUc @ 1008c500 ====

undefined8 .debug::_TakeEnergy__17PlayerPieceSpriteFUlUc(int param_1,uint param_2,char param_3)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(uint *)(param_1 + 0x14e) < param_2) {
    if (param_3 != '\0') {
      *(undefined4 *)(param_1 + 0x14e) = 0;
      uVar1 = 1;
    }
  }
  else {
    *(uint *)(param_1 + 0x14e) = *(uint *)(param_1 + 0x14e) - param_2;
    uVar1 = 1;
  }
  return uVar1;
}


// ==== .GetCurrentEnergy__17PlayerPieceSpriteFv @ 1008c580 ====

undefined4 .debug::_GetCurrentEnergy__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x14e);
}


// ==== .SetHomeTileIndex__17PlayerPieceSpriteFll @ 1008c5d0 ====

void .debug::_SetHomeTileIndex__17PlayerPieceSpriteFll
               (int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0x156) = param_2;
  *(undefined4 *)(param_1 + 0x15a) = param_3;
  if (*(int *)(param_1 + 0xc) != 0) {
    _SetHomeTile__14UIPGControllerFll();
  }
  return;
}


// ==== .GetPercentOwned__17PlayerPieceSpriteFv @ 1008c650 ====

undefined8 .debug::_GetPercentOwned__17PlayerPieceSpriteFv(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    uVar1 = _GetPercentOwned__14UIPGControllerFv();
  }
  return uVar1;
}


// ==== .GetHomeTileIndex__17PlayerPieceSpriteFPlPl @ 1008c6d0 ====

void .debug::_GetHomeTileIndex__17PlayerPieceSpriteFPlPl
               (int param_1,undefined4 *param_2,undefined4 *param_3)

{
  *param_2 = *(undefined4 *)(param_1 + 0x156);
  *param_3 = *(undefined4 *)(param_1 + 0x15a);
  return;
}


// ==== .SetInGame__17PlayerPieceSpriteFUc @ 1008c730 ====

void .debug::_SetInGame__17PlayerPieceSpriteFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x18e) = param_2;
  return;
}


// ==== .IsInGame__17PlayerPieceSpriteFv @ 1008c770 ====

undefined1 .debug::_IsInGame__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x18e);
}


// ==== .SetLook__17PlayerPieceSpriteFs @ 1008c7b0 ====

void .debug::_SetLook__17PlayerPieceSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x18c) = param_2;
  return;
}


// ==== .GetLook__17PlayerPieceSpriteFv @ 1008c7f0 ====

undefined2 .debug::_GetLook__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x18c);
}


// ==== .AddRobot__17PlayerPieceSpriteFs @ 1008c830 ====

void .debug::_AddRobot__17PlayerPieceSpriteFs(int param_1,short param_2)

{
  param_1 = param_1 + param_2 * 2;
  *(short *)(param_1 + 0x110) = *(short *)(param_1 + 0x110) + 1;
  return;
}


// ==== .RemoveRobot__17PlayerPieceSpriteFs @ 1008c880 ====

void .debug::_RemoveRobot__17PlayerPieceSpriteFs(int param_1,short param_2)

{
  param_1 = param_1 + param_2 * 2;
  *(short *)(param_1 + 0x110) = *(short *)(param_1 + 0x110) + -1;
  return;
}


// ==== .SetOwner__17PlayerPieceSpriteFs @ 1008c8e0 ====

void .debug::_SetOwner__17PlayerPieceSpriteFs(int param_1,undefined2 param_2)

{
  undefined2 uVar1;
  
  *(undefined2 *)(param_1 + 0x134) = param_2;
  uVar1 = _AdjustTransferMode__11PieceSpriteFs((short)param_1,0x24);
  *(undefined2 *)(param_1 + 0xf6) = uVar1;
  return;
}


// ==== .GetRobotCount__17PlayerPieceSpriteFs @ 1008c950 ====

undefined2 .debug::_GetRobotCount__17PlayerPieceSpriteFs(int param_1,short param_2)

{
  return *(undefined2 *)(param_1 + param_2 * 2 + 0x110);
}


// ==== .HasLostGame__17PlayerPieceSpriteFv @ 1008c9a0 ====

undefined1 .debug::_HasLostGame__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined1 *)(param_1 + 400);
}


// ==== .PlayerHasLost__17PlayerPieceSpriteFv @ 1008c9e0 ====

void .debug::_PlayerHasLost__17PlayerPieceSpriteFv(int param_1)

{
  if (*(char *)(param_1 + 400) == '\0') {
    if (DAT_100b8abc != 0) {
      _RemovePlayer__5BoardFs(DAT_100b8abc,*(undefined2 *)(param_1 + 0x134));
    }
    _RemovePieces__11PieceSpriteFs(*(undefined2 *)(param_1 + 0x134));
    *(undefined1 *)(param_1 + 400) = 1;
    if (*(int *)(param_1 + 0xc) != 0) {
      _ClearBar__14UIPGControllerFv();
    }
  }
  return;
}


// ==== .CheckForLosing__17PlayerPieceSpriteFll @ 1008ca90 ====

undefined8 .debug::_CheckForLosing__17PlayerPieceSpriteFll(longlong param_1)

{
  short sVar1;
  char cVar2;
  
  if (param_1 != 0) {
    sVar1 = _GetObjectID__9GDCObjectFv();
    if ((sVar1 != -1) && (cVar2 = _IsInGame__17PlayerPieceSpriteFv(param_1), cVar2 == '\0')) {
      _PlayerHasLost__17PlayerPieceSpriteFv(param_1);
    }
  }
  return 0;
}


// ==== .AddActivePost__17PlayerPieceSpriteFUc @ 1008cb30 ====

void .debug::_AddActivePost__17PlayerPieceSpriteFUc(int param_1,char param_2)

{
  *(short *)(param_1 + 0x182) = *(short *)(param_1 + 0x182) + 1;
  if (param_2 == '\0') {
    *(short *)(param_1 + 0x180) = *(short *)(param_1 + 0x180) + -1;
    return;
  }
  return;
}


// ==== .AddInactivePost__17PlayerPieceSpriteFUc @ 1008cb90 ====

void .debug::_AddInactivePost__17PlayerPieceSpriteFUc(int param_1,char param_2)

{
  *(short *)(param_1 + 0x180) = *(short *)(param_1 + 0x180) + 1;
  if (param_2 == '\0') {
    *(short *)(param_1 + 0x182) = *(short *)(param_1 + 0x182) + -1;
    return;
  }
  return;
}


// ==== .RemovePost__17PlayerPieceSpriteFUc @ 1008cbf0 ====

void .debug::_RemovePost__17PlayerPieceSpriteFUc(int param_1,char param_2)

{
  if (param_2 == '\0') {
    *(short *)(param_1 + 0x180) = *(short *)(param_1 + 0x180) + -1;
    return;
  }
  *(short *)(param_1 + 0x182) = *(short *)(param_1 + 0x182) + -1;
  return;
}


// ==== .GetInactivePostCount__17PlayerPieceSpriteFv @ 1008cc50 ====

undefined2 .debug::_GetInactivePostCount__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x180);
}


// ==== .GetActivePostCount__17PlayerPieceSpriteFv @ 1008cca0 ====

undefined2 .debug::_GetActivePostCount__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x182);
}


// ==== .GetTokens__17PlayerPieceSpriteFPsPs @ 1008ccf0 ====

void .debug::_GetTokens__17PlayerPieceSpriteFPsPs
               (int param_1,undefined2 *param_2,undefined2 *param_3)

{
  *param_2 = *(undefined2 *)(param_1 + 0x184);
  *param_3 = *(undefined2 *)(param_1 + 0x186);
  return;
}


// ==== .AddToken__17PlayerPieceSpriteFv @ 1008cd40 ====

void .debug::_AddToken__17PlayerPieceSpriteFv(int param_1)

{
  *(short *)(param_1 + 0x186) = *(short *)(param_1 + 0x186) + 1;
  return;
}


// ==== .RemoveToken__17PlayerPieceSpriteFv @ 1008cd90 ====

void .debug::_RemoveToken__17PlayerPieceSpriteFv(int param_1)

{
  *(short *)(param_1 + 0x186) = *(short *)(param_1 + 0x186) + -1;
  return;
}


// ==== .SetTokens__17PlayerPieceSpriteFs @ 1008cde0 ====

void .debug::_SetTokens__17PlayerPieceSpriteFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x184) = param_2;
  return;
}


// ==== .SaveTokens__17PlayerPieceSpriteFll @ 1008ce20 ====

undefined8 .debug::_SaveTokens__17PlayerPieceSpriteFll(undefined8 param_1,undefined8 param_2)

{
  short local_20;
  short local_1e [15];
  
  _GetTokens__17PlayerPieceSpriteFPsPs(param_1,&local_20,local_1e);
  FUN_100a3200(param_2,(longlong)local_20 + (longlong)local_1e[0]);
  return 0;
}


// ==== .GetClassCount__17PlayerPieceSpriteFs @ 1008ceb0 ====

short .debug::_GetClassCount__17PlayerPieceSpriteFs(int param_1,short param_2)

{
  param_1 = param_1 + (short)(param_2 * 5 + 0x28) * 2;
  return *(short *)(param_1 + 0x110) + *(short *)(param_1 + 0x112) * 2 +
         *(short *)(param_1 + 0x114) * 3 + *(short *)(param_1 + 0x116) * 4 +
         *(short *)(param_1 + 0x118) * 5;
}


// ==== .RestoreEnergy__17PlayerPieceSpriteFUl @ 1008cf80 ====

void .debug::_RestoreEnergy__17PlayerPieceSpriteFUl(int param_1,int param_2)

{
  *(int *)(param_1 + 0x14e) = *(int *)(param_1 + 0x14e) + param_2;
  return;
}


// ==== .SetCurrentEnergy__17PlayerPieceSpriteFUl @ 1008cfd0 ====

void .debug::_SetCurrentEnergy__17PlayerPieceSpriteFUl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x14e) = param_2;
  return;
}


// ==== .SetNode__17PlayerPieceSpriteFP7NetNode @ 1008d020 ====

void .debug::_SetNode__17PlayerPieceSpriteFP7NetNode(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x192) = param_2;
  return;
}


// ==== .GetNode__17PlayerPieceSpriteFv @ 1008d070 ====

undefined4 .debug::_GetNode__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x192);
}


// ==== .GetNumberOfGridBombs__17PlayerPieceSpriteFv @ 1008d0b0 ====

undefined2 .debug::_GetNumberOfGridBombs__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x188);
}


// ==== .GetNumberOfEnergySucks__17PlayerPieceSpriteFv @ 1008d100 ====

undefined2 .debug::_GetNumberOfEnergySucks__17PlayerPieceSpriteFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x18a);
}


// ==== .UseEnergySuck__17PlayerPieceSpriteFv @ 1008d150 ====

undefined8 .debug::_UseEnergySuck__17PlayerPieceSpriteFv(int param_1)

{
  short sVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (0 < *(short *)(param_1 + 0x18a)) {
    sVar1 = *(short *)(param_1 + 0x18a) + -1;
    *(short *)(param_1 + 0x18a) = sVar1;
    uVar2 = 1;
    if (sVar1 < 0) {
      *(undefined2 *)(param_1 + 0x18a) = 0;
    }
  }
  return uVar2;
}


// ==== .AddEnergySucks__17PlayerPieceSpriteFs @ 1008d1c0 ====

void .debug::_AddEnergySucks__17PlayerPieceSpriteFs(int param_1,short param_2)

{
  param_2 = *(short *)(param_1 + 0x18a) + param_2;
  *(short *)(param_1 + 0x18a) = param_2;
  if (param_2 < 0) {
    *(undefined2 *)(param_1 + 0x18a) = 0;
    return;
  }
  return;
}
