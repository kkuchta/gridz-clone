// ==== .__ct__15EnergyBarDirectFv @ 10086aa0 ====

undefined4 * .debug::___ct__15EnergyBarDirectFv(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  ___ct__11GaugeDirectFv();
  puVar1 = (undefined4 *)ppuVar2[-0x1bf8];
  *param_1 = ppuVar2 + 0xa66;
  *(undefined4 *)((int)param_1 + 0x156) = *puVar1;
  *(undefined2 *)(param_1 + 0x57) = 1;
  *(undefined2 *)((int)param_1 + 0x15a) = 0;
  *(undefined2 *)((int)param_1 + 0x15e) = 0;
  *(undefined2 *)(param_1 + 0x58) = 0;
  *(undefined1 *)((int)param_1 + 0x16a) = 1;
  return param_1;
}


// ==== .__dt__15EnergyBarDirectFv @ 10086b30 ====

undefined4 * .debug::___dt__15EnergyBarDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4d68;
    ___dt__11GaugeDirectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .LoadArtPieces__15EnergyBarDirectFPcPcPc @ 10086bc0 ====

void .debug::_LoadArtPieces__15EnergyBarDirectFPcPcPc
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined4 uVar1;
  
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_2);
  *(undefined4 *)(param_1 + 0x130) = uVar1;
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_3);
  *(undefined4 *)(param_1 + 0x134) = uVar1;
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x130),0,param_1 + 0x13c);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x134),0,param_1 + 0x144);
  return;
}


// ==== .MakeObject__15EnergyBarDirectFP9WorldItem @ 10086c90 ====

longlong .debug::_MakeObject__15EnergyBarDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x16c);
  if (lVar1 != 0) {
    ___ct__15EnergyBarDirectFv();
  }
  return lVar1;
}


// ==== .AddToScene__15EnergyBarDirectFP6Camera @ 10086d10 ====

void .debug::_AddToScene__15EnergyBarDirectFP6Camera(int param_1,undefined8 param_2)

{
  int iVar1;
  uint uVar2;
  short sVar3;
  undefined **ppuVar4;
  short sVar5;
  longlong lVar6;
  double dVar7;
  undefined1 local_60 [16];
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined8 local_38;
  undefined4 local_30;
  uint uStack_2c;
  
  ppuVar4 = &_toc;
  dVar7 = (double)*(float *)(PTR_DAT_100ab3f0 + 4);
  local_50 = *(undefined4 *)PTR_DAT_100ab3ec;
  local_4c = *(undefined4 *)(PTR_DAT_100ab3ec + 4);
  local_48 = *(undefined4 *)(PTR_DAT_100ab3ec + 8);
  local_44 = *(undefined4 *)(PTR_DAT_100ab3ec + 0xc);
  local_40 = *(undefined4 *)(PTR_DAT_100ab3ec + 0x10);
  _CopyTo__9OffScreenFP9OffScreensP4Rects
            (*(undefined4 *)(param_1 + 0x130),*(undefined4 *)(param_1 + 0xf2),0,param_1 + 0x13c,
             *(undefined2 *)(param_1 + 0x160));
  lVar6 = (ulonglong)*(uint *)(param_1 + 0x166) - (ulonglong)*(uint *)(param_1 + 0x162);
  if (0 < lVar6) {
    uVar2 = (uint)lVar6;
    if (*(char *)(param_1 + 0x16a) == '\0') {
      uStack_2c = *(uint *)(param_1 + 0x166) - *(int *)(param_1 + 0x1c) ^ 0x80000000;
      local_30 = 0x43300000;
      local_38 = (double)CONCAT44(0x43300000,uVar2 ^ 0x80000000);
      dVar7 = (double)((float)((double)CONCAT44(0x43300000,uStack_2c) - *(double *)ppuVar4[-0x1bfa])
                      / (float)(local_38 - *(double *)ppuVar4[-0x1bfa]));
    }
    else {
      uStack_2c = uVar2 ^ 0x80000000;
      local_38 = (double)CONCAT44(0x43300000,*(uint *)(param_1 + 0x1c) ^ 0x80000000);
      local_30 = 0x43300000;
      dVar7 = (double)((float)(local_38 - *(double *)ppuVar4[-0x1bfa]) /
                      (float)((double)CONCAT44(0x43300000,uStack_2c) - *(double *)ppuVar4[-0x1bfa]))
      ;
    }
  }
  sVar5 = _GetNumFrames__9OffScreenFv(*(undefined4 *)(param_1 + 0x134));
  if (sVar5 < 1) {
    sVar3 = 0;
  }
  else {
    uStack_2c = (int)sVar5 ^ 0x80000000U;
    local_30 = 0x43300000;
    iVar1 = (int)(dVar7 * (double)(float)((double)CONCAT44(0x43300000,(int)sVar5 ^ 0x80000000U) -
                                         *(double *)ppuVar4[-0x1bfa]));
    local_38 = (double)(longlong)iVar1;
    sVar3 = (short)iVar1;
    if (sVar3 < 0) {
      sVar3 = 0;
    }
    if (sVar5 <= sVar3) {
      sVar3 = sVar5 + -1;
    }
  }
  sVar5 = *(short *)(param_1 + 0x15e);
  if (sVar5 < sVar3) {
    *(short *)(param_1 + 0x15e) = sVar5 + 1;
  }
  else if (sVar3 < sVar5) {
    *(short *)(param_1 + 0x15e) = sVar5 + -1;
  }
  .glue::OffsetRect(local_60,0,*(undefined2 *)(local_60 + *(short *)(param_1 + 0x15e) * 2 + 0x10));
  _CopyTo__9OffScreenFP9OffScreensP4Rects
            (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0x24,local_60,
             *(undefined2 *)(param_1 + 0x15e));
  _AddToScene__16ForegroundDirectFP6Camera(param_1,param_2);
  return;
}


// ==== .zSetPointValue__15EnergyBarDirectFl @ 10086f90 ====

void .debug::_zSetPointValue__15EnergyBarDirectFl(undefined8 param_1,uint param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  double dVar3;
  double dVar4;
  
  puVar1 = PTR_DAT_100ab3f0;
  ppuVar2 = &_toc;
  _SetPointValue__5ThingFl();
  dVar3 = (double)*(float *)(puVar1 + 0xc);
  dVar4 = (double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                          *(double *)ppuVar2[-0x1bfa]) / *(float *)(puVar1 + 8));
  if (dVar3 < dVar4) {
    dVar4 = dVar3;
  }
  _SetGuageRatio__11GaugeDirectFf(dVar4,param_1);
  return;
}


// ==== .DrawDebugInfo__15EnergyBarDirectFP6Window @ 10087060 ====

void .debug::_DrawDebugInfo__15EnergyBarDirectFP6Window(int param_1,undefined8 param_2)

{
  undefined1 auStack_110 [272];
  
  FUN_100a05e0(auStack_110,s__s____d_100b4df4,s_Low_Energy_100b4dfc,*(undefined4 *)(param_1 + 0x162)
              );
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  FUN_100a05e0(auStack_110,s__s____d_100b4df4,s_Current_Energy_100b4e07,
               *(undefined4 *)(param_1 + 0x1c));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  FUN_100a05e0(auStack_110,s__s____d_100b4df4,s_High_Energy_100b4e16,
               *(undefined4 *)(param_1 + 0x166));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  FUN_100a05e0(auStack_110,s__s____d_100b4df4,s_Frame_Number_100b4e22,
               *(undefined2 *)(param_1 + 0x15e));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}


// ==== .SetDisplayRange__15EnergyBarDirectFll @ 10087180 ====

void .debug::_SetDisplayRange__15EnergyBarDirectFll
               (int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0x162) = param_2;
  *(undefined4 *)(param_1 + 0x166) = param_3;
  return;
}


// ==== .SetFrameBG__15EnergyBarDirectFs @ 100871d0 ====

void .debug::_SetFrameBG__15EnergyBarDirectFs(int param_1,short param_2)

{
  if (param_2 == -2) {
    param_2 = 0;
  }
  else if ((param_2 < -2) || (0 < param_2)) {
    param_2 = param_2 + -0x25;
  }
  else {
    param_2 = param_2 + 1;
  }
  *(short *)(param_1 + 0x160) = param_2;
  return;
}
