// ==== .__ct__15AIPGController4Fv @ 10060ff0 ====

undefined4 * .debug::___ct__15AIPGController4Fv(undefined4 *param_1)

{
  float fVar1;
  float fVar2;
  undefined4 uVar3;
  undefined *puVar4;
  undefined **ppuVar5;
  short sVar6;
  undefined4 *puVar7;
  undefined4 *puVar8;
  double dVar9;
  int local_4c;
  
  puVar4 = PTR_DAT_100ab278;
  ppuVar5 = &_toc;
  ___ct__15AIPGController3Fv();
  *param_1 = ppuVar5 + 0x1db;
  *(undefined2 *)(param_1 + 0x35) = 0x1e;
  sVar6 = _GetRandom(0x15);
  dVar9 = (double)*(float *)(puVar4 + 8);
  fVar1 = *(float *)puVar4;
  *(short *)(param_1 + 0x35) = sVar6 + *(short *)(param_1 + 0x35) + -10;
  fVar2 = *(float *)(puVar4 + 4);
  param_1[0x7a] = 0;
  *(undefined2 *)(param_1 + 0x7b) = 0;
  *(undefined2 *)((int)param_1 + 0x1ee) = 1;
  param_1[0x50] = fVar1 * DAT_100b774c;
  param_1[0x4f] = fVar2 * DAT_100b774c;
  _SetVector(dVar9,dVar9,dVar9,param_1 + 0x4c);
  *(undefined1 *)(param_1 + 0x78) = 0;
  *(undefined1 *)((int)param_1 + 0x1e6) = 0;
  param_1[99] = 0;
  *(undefined1 *)((int)param_1 + 0x202) = 0;
  *(undefined2 *)((int)param_1 + 0x12e) = 0;
  *(undefined1 *)((int)param_1 + 0xff) = 0;
  *(undefined1 *)((int)param_1 + 0xfe) = 0;
  .glue::SetRect((int)param_1 + 0x10a,0,0,0,0);
  .glue::SetRect((int)param_1 + 0x102,0,0,0,0);
  sVar6 = _GetRandom(0x168);
  *(float *)((int)param_1 + 0x11a) =
       (float)((double)CONCAT44(0x43300000,(int)sVar6 ^ 0x80000000) -
              **(double **)(local_4c + -0x715c));
  sVar6 = _GetRandom(0x10);
  uVar3 = *(undefined4 *)(puVar4 + 8);
  *(float *)((int)param_1 + 0x11e) =
       (float)((double)CONCAT44(0x43300000,(int)sVar6 + 0xfU ^ 0x80000000) -
              **(double **)(local_4c + -0x715c));
  *(undefined4 *)((int)param_1 + 0x122) = uVar3;
  *(undefined2 *)((int)param_1 + 0x162) = 0;
  *(undefined2 *)(param_1 + 0x59) = 0;
  *(undefined2 *)((int)param_1 + 0x166) = 0;
  *(undefined2 *)(param_1 + 0x5a) = 0;
  *(undefined2 *)((int)param_1 + 0x16a) = 0;
  *(undefined2 *)(param_1 + 0x56) = 0;
  *(undefined2 *)((int)param_1 + 0x15a) = 0;
  *(undefined2 *)(param_1 + 0x57) = 0;
  *(undefined2 *)((int)param_1 + 0x15e) = 0;
  *(undefined2 *)(param_1 + 0x58) = 0;
  *(undefined2 *)((int)param_1 + 0x14e) = 0;
  *(undefined2 *)(param_1 + 0x54) = 0;
  *(undefined2 *)((int)param_1 + 0x152) = 0;
  *(undefined2 *)(param_1 + 0x55) = 0;
  *(undefined2 *)((int)param_1 + 0x156) = 0;
  *(undefined2 *)(param_1 + 0x51) = 500;
  *(undefined2 *)((int)param_1 + 0x146) = 500;
  *(undefined2 *)(param_1 + 0x52) = 500;
  *(undefined2 *)((int)param_1 + 0x14a) = 500;
  *(undefined2 *)(param_1 + 0x53) = 500;
  param_1[0x76] = 0;
  param_1[0x77] = 0;
  param_1[0x62] = 0;
  param_1[0x61] = 0;
  param_1[0x5b] = 0;
  puVar8 = param_1;
  puVar7 = param_1;
  for (sVar6 = 0; sVar6 < 3; sVar6 = sVar6 + 1) {
    puVar8[100] = 0;
    puVar8[0x65] = 0;
    puVar8[0x66] = 0;
    puVar8[0x67] = 0;
    puVar8[0x68] = 0;
    puVar8 = puVar8 + 5;
    puVar7[0x73] = 0;
    puVar7 = puVar7 + 1;
  }
  *(undefined2 *)(param_1 + 0x7c) = 1;
  *(undefined2 *)((int)param_1 + 0x1f2) = 0;
  *(undefined2 *)(param_1 + 0x7d) = 1;
  *(undefined2 *)((int)param_1 + 0x1f6) = 0;
  *(undefined2 *)(param_1 + 0x7e) = 1;
  *(undefined2 *)((int)param_1 + 0x1fa) = 0;
  *(undefined2 *)(param_1 + 0x7f) = 0x14;
  *(undefined2 *)((int)param_1 + 0x1fe) = 0x28;
  *(undefined2 *)(param_1 + 0x80) = 0x3c;
  return param_1;
}


// ==== .__dt__15AIPGController4Fv @ 10061290 ====

undefined4 * .debug::___dt__15AIPGController4Fv(undefined4 *param_1,short param_2)

{
  short sVar1;
  undefined4 *puVar2;
  
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2b3c;
    if (param_1[0x76] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0x76],1);
      param_1[0x76] = 0;
    }
    if (param_1[0x77] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0x77],1);
      param_1[0x77] = 0;
    }
    puVar2 = param_1;
    for (sVar1 = 0; sVar1 < 3; sVar1 = sVar1 + 1) {
      if (puVar2[0x73] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(puVar2[0x73],1);
      }
      puVar2[0x73] = 0;
      puVar2 = puVar2 + 1;
    }
    ___dt__15AIPGController3Fv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__15AIPGController4FP5Thing @ 100613c0 ====

undefined8 .debug::_PrivateChange__15AIPGController4FP5Thing(int param_1,ulonglong param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  char cVar4;
  
  ppuVar3 = &_toc;
  if (((*(char *)(param_1 + 0x1e6) == '\0') && ((param_2 & 0xffffffff) != 0)) &&
     (cVar4 = _IsInGame__17PlayerPieceSpriteFv(param_2), cVar4 != '\0')) {
    iVar1 = *(int *)(param_1 + 0xd0);
    puVar2 = ppuVar3[0x19a3];
    *(undefined **)(param_1 + 0xd0) = puVar2 + iVar1;
    if ((undefined *)(int)*(short *)(param_1 + 0xd4) < puVar2 + iVar1) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
      FUN_100a3200(param_1);
      _ComputeVariables__15AIPGController4FP5Thing(param_1,param_2);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
      FUN_100a3200(param_1);
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
      FUN_100a3200(param_1);
      _GetPosition__5ThingFP5RwV3d(param_2,param_1 + 0x130);
    }
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    FUN_100a3200(param_1,param_2);
    _LimitMotion__14UIPGControllerFP5Thing(param_1,param_2);
  }
  return 0;
}


// ==== .ComputeNeeds__15AIPGController4Fv @ 10061510 ====

void .debug::_ComputeNeeds__15AIPGController4Fv(int param_1)

{
  undefined2 uVar1;
  undefined2 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  
  _LimitNeeds__15AIPGController4Fv();
  uVar1 = _DetermineTerritoryNeed__15AIPGController4Fv(param_1);
  uVar2 = _DetermineBuilderNeed__15AIPGController4Fv(param_1);
  uVar3 = _DetermineStrikerNeed__15AIPGController4Fv(param_1);
  uVar4 = _DetermineHackerNeed__15AIPGController4Fv(param_1);
  uVar5 = _DetermineEnergyNeed__15AIPGController4Fv(param_1);
  *(undefined2 *)(param_1 + 0x14e) = *(undefined2 *)(param_1 + 0x158);
  *(undefined2 *)(param_1 + 0x150) = *(undefined2 *)(param_1 + 0x15a);
  *(undefined2 *)(param_1 + 0x152) = *(undefined2 *)(param_1 + 0x15c);
  *(undefined2 *)(param_1 + 0x154) = *(undefined2 *)(param_1 + 0x15e);
  *(undefined2 *)(param_1 + 0x156) = *(undefined2 *)(param_1 + 0x160);
  *(undefined2 *)(param_1 + 0x158) = uVar1;
  *(undefined2 *)(param_1 + 0x15a) = uVar2;
  *(undefined2 *)(param_1 + 0x15c) = uVar3;
  *(undefined2 *)(param_1 + 0x15e) = uVar4;
  *(undefined2 *)(param_1 + 0x160) = uVar5;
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


// ==== .CheckNeeds__15AIPGController4Fv @ 10061670 ====

void .debug::_CheckNeeds__15AIPGController4Fv(int param_1)

{
  longlong lVar1;
  short sVar2;
  undefined8 uVar3;
  int iVar4;
  short sVar6;
  int iVar5;
  
  sVar2 = 0;
  uVar3 = 0xbbe;
  iVar5 = *(int *)(param_1 + 0x16c);
  if ((0 < iVar5) &&
     (lVar1 = (longlong)*(short *)(param_1 + 0x158) - (longlong)*(short *)(param_1 + 0x144),
     0 < lVar1)) {
    sVar2 = (short)lVar1;
    uVar3 = 0xbb9;
  }
  if ((*(short *)(param_1 + 0x200) <= iVar5) &&
     (iVar4 = (int)*(short *)(param_1 + 0x15e) - (int)*(short *)(param_1 + 0x14a), sVar2 < iVar4)) {
    sVar2 = (short)iVar4;
    uVar3 = 0xbbc;
  }
  if (*(short *)(param_1 + 0x1fe) <= iVar5) {
    iVar4 = (int)*(short *)(param_1 + 0x15e) - (int)*(short *)(param_1 + 0x14a);
    sVar6 = sVar2;
    if (sVar2 < iVar4) {
      sVar6 = (short)iVar4;
    }
    iVar4 = (int)*(short *)(param_1 + 0x15c) - (int)*(short *)(param_1 + 0x148);
    if (sVar6 < iVar4) {
      sVar2 = (short)iVar4;
      uVar3 = 0xbbb;
    }
  }
  if ((*(short *)(param_1 + 0x1fc) <= iVar5) &&
     (iVar5 = (int)*(short *)(param_1 + 0x15a) - (int)*(short *)(param_1 + 0x146), sVar2 < iVar5)) {
    sVar2 = (short)iVar5;
    uVar3 = 0xbba;
  }
  if ((int)sVar2 < (int)*(short *)(param_1 + 0x160) - (int)*(short *)(param_1 + 0x14c)) {
    uVar3 = 0xbbd;
  }
  _CheckState__10ControllerFs(param_1,uVar3);
  return;
}


// ==== .LimitNeeds__15AIPGController4Fv @ 100617c0 ====

void .debug::_LimitNeeds__15AIPGController4Fv(int param_1)

{
  if (*(short *)(param_1 + 0x158) < 0) {
    *(undefined2 *)(param_1 + 0x158) = 0;
  }
  else if (999 < *(short *)(param_1 + 0x158)) {
    *(undefined2 *)(param_1 + 0x158) = 999;
  }
  if (*(short *)(param_1 + 0x15a) < 0) {
    *(undefined2 *)(param_1 + 0x15a) = 0;
  }
  else if (999 < *(short *)(param_1 + 0x15a)) {
    *(undefined2 *)(param_1 + 0x15a) = 999;
  }
  if (*(short *)(param_1 + 0x15c) < 0) {
    *(undefined2 *)(param_1 + 0x15c) = 0;
  }
  else if (999 < *(short *)(param_1 + 0x15c)) {
    *(undefined2 *)(param_1 + 0x15c) = 999;
  }
  if (*(short *)(param_1 + 0x15e) < 0) {
    *(undefined2 *)(param_1 + 0x15e) = 0;
  }
  else if (999 < *(short *)(param_1 + 0x15e)) {
    *(undefined2 *)(param_1 + 0x15e) = 999;
  }
  if (*(short *)(param_1 + 0x160) < 0) {
    *(undefined2 *)(param_1 + 0x160) = 0;
    return;
  }
  if (*(short *)(param_1 + 0x160) < 1000) {
    return;
  }
  *(undefined2 *)(param_1 + 0x160) = 999;
  return;
}


// ==== .DetermineTerritoryNeed__15AIPGController4Fv @ 100618c0 ====

short .debug::_DetermineTerritoryNeed__15AIPGController4Fv(int param_1)

{
  float fVar1;
  float fVar2;
  short sVar3;
  undefined *puVar4;
  undefined *puVar5;
  short sVar6;
  undefined1 local_30 [48];
  
  puVar5 = PTR_DAT_100ab278;
  puVar4 = PTR_PTR_100aadfc;
  fVar1 = *(float *)(PTR_DAT_100ab278 + 8);
  sVar6 = *(short *)(param_1 + 0x158);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d8),PTR_PTR_100aadfc,local_30);
  fVar2 = *(float *)(puVar5 + 8);
  sVar6 = sVar6 - (short)(int)fVar1;
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1dc),puVar4,local_30);
  if (fVar2 < *(float *)(puVar5 + 8)) {
    sVar6 = sVar6 + (short)(int)fVar2 * -5;
  }
  sVar3 = (short)*(undefined4 *)(param_1 + 0x17c);
  return (sVar6 + (0x4b - (short)*(undefined4 *)(param_1 + 0x174))) - sVar3 * sVar3;
}


// ==== .DetermineBuilderNeed__15AIPGController4Fv @ 10061a00 ====

short .debug::_DetermineBuilderNeed__15AIPGController4Fv(int param_1)

{
  float fVar1;
  undefined *puVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  int local_5c;
  undefined1 local_30 [48];
  
  puVar2 = PTR_DAT_100ab278;
  fVar1 = *(float *)(PTR_DAT_100ab278 + 8);
  sVar3 = *(short *)(param_1 + 0x15a);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d8),PTR_PTR_100aadfc,local_30);
  if ((float)((double)CONCAT44(0x43300000,(int)sVar3 ^ 0x80000000) -
             **(double **)(local_5c + -0x715c)) < *(float *)(puVar2 + 8)) {
    sVar3 = sVar3 + (short)(int)fVar1;
  }
  sVar3 = sVar3 + (short)*(undefined4 *)(param_1 + 0x17c) * 5;
  sVar4 = sVar3 + 200;
  sVar5 = (short)*(undefined4 *)(param_1 + 400) * 10 +
          (short)*(undefined4 *)(param_1 + 0x194) * 0x14 +
          (short)*(undefined4 *)(param_1 + 0x198) * 0x1e +
          (short)*(undefined4 *)(param_1 + 0x19c) * 0x28 +
          (short)*(undefined4 *)(param_1 + 0x1a0) * 0x32;
  if (sVar5 != 0) {
    sVar4 = sVar3 - sVar5;
  }
  return sVar4;
}


// ==== .DetermineHackerNeed__15AIPGController4Fv @ 10061b60 ====

short .debug::_DetermineHackerNeed__15AIPGController4Fv(int param_1)

{
  float fVar1;
  float fVar2;
  short sVar3;
  short sVar4;
  int iVar5;
  undefined *puVar6;
  undefined *puVar7;
  undefined1 local_30 [48];
  
  puVar7 = PTR_DAT_100ab278;
  puVar6 = PTR_PTR_100aadfc;
  fVar1 = *(float *)(PTR_DAT_100ab278 + 8);
  sVar3 = *(short *)(param_1 + 0x12e);
  sVar4 = *(short *)(param_1 + 0x15e);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d8),PTR_PTR_100aadfc,local_30);
  iVar5 = *(int *)(param_1 + 0x16c);
  fVar2 = *(float *)(puVar7 + 8);
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1dc),puVar6,local_30);
  return (((short)*(undefined4 *)(param_1 + 0x174) +
           sVar4 + sVar3 * 0x32 + (short)(int)fVar1 + (short)(iVar5 >> 6) + (short)(int)fVar2 * -10
          + -0x19) - (short)*(undefined4 *)(param_1 + 0x1b8)) +
         (short)*(undefined4 *)(param_1 + 0x1bc) * -2 + (short)*(undefined4 *)(param_1 + 0x1c0) * -3
         + (short)*(undefined4 *)(param_1 + 0x1c4) * -4 +
         (short)*(undefined4 *)(param_1 + 0x1c8) * -5;
}


// ==== .DetermineStrikerNeed__15AIPGController4Fv @ 10061cf0 ====

short .debug::_DetermineStrikerNeed__15AIPGController4Fv(int param_1)

{
  float fVar1;
  int iVar2;
  longlong lVar3;
  ulonglong uVar4;
  undefined *puVar5;
  undefined *puVar6;
  short sVar7;
  int local_5c;
  undefined1 local_30 [4];
  undefined1 local_2c [44];
  
  puVar6 = PTR_DAT_100ab278;
  puVar5 = PTR_PTR_100aadfc;
  fVar1 = *(float *)(PTR_DAT_100ab278 + 8);
  sVar7 = *(short *)(param_1 + 0x15c);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d8),PTR_PTR_100aadfc,local_2c);
  if ((float)((double)CONCAT44(0x43300000,(int)sVar7 ^ 0x80000000) -
             **(double **)(local_5c + -0x715c)) < *(float *)(puVar6 + 8)) {
    sVar7 = sVar7 + (short)(int)fVar1;
  }
  iVar2 = *(int *)(param_1 + 0x16c);
  fVar1 = *(float *)(puVar6 + 8);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d4),puVar5,local_30);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d0),puVar5,local_30);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1cc),puVar5,local_30);
  lVar3 = (longlong)(int)fVar1;
  uVar4 = lVar3 / 3 + (lVar3 >> 0x3f);
  return ((((sVar7 + (short)(iVar2 >> 6)) - ((short)uVar4 + (short)((uVar4 & 0xffffffff) >> 0x1f)))
          + (short)*(undefined4 *)(param_1 + 0x180)) - (short)*(undefined4 *)(param_1 + 0x1a4)) +
         (short)*(undefined4 *)(param_1 + 0x1a8) * -2 + (short)*(undefined4 *)(param_1 + 0x1ac) * -3
         + (short)*(undefined4 *)(param_1 + 0x1b0) * -4 +
         (short)*(undefined4 *)(param_1 + 0x1b4) * -5;
}


// ==== .DetermineEnergyNeed__15AIPGController4Fv @ 10061ee0 ====

short .debug::_DetermineEnergyNeed__15AIPGController4Fv(int param_1)

{
  float fVar1;
  short sVar2;
  undefined *puVar3;
  undefined1 local_20 [32];
  
  puVar3 = PTR_DAT_100ab278;
  fVar1 = *(float *)(PTR_DAT_100ab278 + 8);
  sVar2 = *(short *)(param_1 + 0x160);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x1d8),PTR_PTR_100aadfc,local_20);
  return sVar2 - (short)(int)(fVar1 * *(float *)(puVar3 + 0xc));
}


// ==== .DoMethod__15AIPGController4FUlUl @ 10061fa0 ====

void .debug::_DoMethod__15AIPGController4FUlUl(int param_1,int param_2)

{
  if (param_2 == 0x963) {
    _BuildBuilders__15AIPGController4Fv();
    return;
  }
  if (param_2 < 0x963) {
    if (param_2 == 0x961) {
      _DoNothing__15AIPGController4Fv();
      return;
    }
    if (0x960 < param_2) {
      _BuildPosts__15AIPGController4FP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
      return;
    }
    if (param_2 == 0x8fd) {
                    /* VCALL slot 0x78: AddToScene | DoRandomMove | GetAnimationFrameCount |
                       HandleKeyDown | Refresh | StartPush */
      FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc));
      return;
    }
  }
  else {
    if (param_2 == 0x966) {
      _SaveEnergy__15AIPGController4Fv();
      return;
    }
    if (param_2 < 0x966) {
      if (param_2 < 0x965) {
        _BuildStrikers__15AIPGController4FUc(param_1,0);
        return;
      }
      _BuildHackers__15AIPGController4Fv();
      return;
    }
  }
  _DoMethod__10ControllerFUlUl();
  return;
}


// ==== .ComputeVariables__15AIPGController4FP5Thing @ 100620a0 ====

void .debug::_ComputeVariables__15AIPGController4FP5Thing(int param_1,longlong param_2)

{
  undefined2 uVar2;
  undefined4 uVar1;
  short sVar3;
  
  if (param_2 != 0) {
    uVar2 = _GetOwner__11PieceSpriteFv(param_2);
    *(undefined2 *)(param_1 + 0xfc) = uVar2;
    uVar1 = _GetCurrentEnergy__17PlayerPieceSpriteFv(param_2);
    *(undefined4 *)(param_1 + 0x16c) = uVar1;
    _ComputeEnergyRatios__15AIPGController4Fv(param_1);
    uVar1 = _GetPercentOwned__17PlayerPieceSpriteFv(param_2);
    *(undefined4 *)(param_1 + 0x170) = uVar1;
    _ComputeTilePercentRatios__15AIPGController4Fv(param_1);
    sVar3 = _GetInactivePostCount__17PlayerPieceSpriteFv(param_2);
    *(int *)(param_1 + 0x17c) = (int)sVar3;
    sVar3 = _GetActivePostCount__17PlayerPieceSpriteFv(param_2);
    *(int *)(param_1 + 0x178) = (int)sVar3;
    _ComputePostRatios__15AIPGController4Fv(param_1);
    _GetRobotCounts__15AIPGController4FP5Thing(param_1,param_2);
  }
  return;
}


// ==== .ComputeEnergyRatios__15AIPGController4Fv @ 100621b0 ====

void .debug::_ComputeEnergyRatios__15AIPGController4Fv(int param_1)

{
  undefined4 uVar1;
  short sVar4;
  ulonglong uVar2;
  undefined2 uVar5;
  undefined8 uVar3;
  char cVar6;
  longlong lVar7;
  double dVar8;
  uint local_5c;
  
  uVar1 = DAT_100b7720;
  sVar4 = _GetNumPlayers__13PowerGridGameFv(DAT_100b7720);
  if (*(int *)(param_1 + 0x1d8) == 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *(int *)(param_1 + 0x1d8) = (int)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      uVar5 = .glue::MemError();
      _ErrorTerminate(uVar5,(ulonglong)local_5c + 0x7e8);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,(longlong)sVar4 + -1);
    }
  }
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
  lVar7 = 1;
  while( true ) {
    if (sVar4 <= (short)lVar7) break;
    uVar3 = _GetPlayer__13PowerGridGameFs(uVar1,lVar7);
    cVar6 = _IsInGame__17PlayerPieceSpriteFv();
    if (cVar6 != '\0') {
      uVar3 = _GetCurrentEnergy__17PlayerPieceSpriteFv(uVar3);
      dVar8 = (double)_ComputeRatio__15AIPGController4Fll
                                (param_1,*(undefined4 *)(param_1 + 0x16c),uVar3);
      FUN_100a3200(*(undefined4 *)(param_1 + 0x1d8),(int)dVar8);
    }
    lVar7 = lVar7 + 1;
  }
  return;
}


// ==== .ComputeTilePercentRatios__15AIPGController4Fv @ 10062330 ====

void .debug::_ComputeTilePercentRatios__15AIPGController4Fv(int param_1)

{
  undefined4 uVar1;
  short sVar5;
  ulonglong uVar2;
  undefined2 uVar6;
  undefined8 uVar3;
  char cVar7;
  int iVar4;
  longlong lVar8;
  double dVar9;
  uint local_5c;
  
  uVar1 = DAT_100b7720;
  sVar5 = _GetNumPlayers__13PowerGridGameFv(DAT_100b7720);
  if (*(int *)(param_1 + 0x1dc) == 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *(int *)(param_1 + 0x1dc) = (int)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      uVar6 = .glue::MemError();
      _ErrorTerminate(uVar6,(ulonglong)local_5c + 0x7e8);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,(longlong)sVar5 + -1);
    }
  }
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
  lVar8 = 1;
  *(undefined4 *)(param_1 + 0x174) = *(undefined4 *)(param_1 + 0x170);
  while( true ) {
    if (sVar5 <= (short)lVar8) break;
    uVar3 = _GetPlayer__13PowerGridGameFs(uVar1,lVar8);
    cVar7 = _IsInGame__17PlayerPieceSpriteFv();
    if (cVar7 != '\0') {
      iVar4 = _GetPercentOwned__17PlayerPieceSpriteFv(uVar3);
      *(int *)(param_1 + 0x174) = *(int *)(param_1 + 0x174) + iVar4;
      dVar9 = (double)_ComputeRatio__15AIPGController4Fll(param_1,*(undefined4 *)(param_1 + 0x170));
      FUN_100a3200(*(undefined4 *)(param_1 + 0x1dc),(int)dVar9);
    }
    lVar8 = lVar8 + 1;
  }
  if (*(int *)(param_1 + 0x174) < 0) {
    *(undefined4 *)(param_1 + 0x174) = 0;
  }
  else if (100 < *(int *)(param_1 + 0x174)) {
    *(undefined4 *)(param_1 + 0x174) = 100;
  }
  return;
}


// ==== .DrawDebugInfo__15AIPGController4FP6Window @ 100624f0 ====

void .debug::_DrawDebugInfo__15AIPGController4FP6Window(int param_1,undefined8 param_2)

{
  _DrawDebugString__6WindowFPc(param_2,s_Could_Not_Create_CollectionAI_Co_100b2bb9 + 0x1b);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x158),s_Territory_Need_100b2be8);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x15a),s_Builder_Need_100b2bf7);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x15c),s_Striker_Need_100b2c04);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x15e),s_Hacker_Need_100b2c11);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x160),s_Energy_Need_100b2c1d);
  _DrawNumber__6WindowFUlPc(param_2,*(undefined2 *)(param_1 + 0x3e),s_Current_State_100b2c29);
  return;
}


// ==== .AddTo__15AIPGController4Fll @ 10062600 ====

undefined8 .debug::_AddTo__15AIPGController4Fll(uint param_1,float *param_2)

{
  *param_2 = *param_2 +
             (float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) - *(double *)PTR_DAT_100ab274
                    );
  return 0;
}


// ==== .GetRobotCounts__15AIPGController4FP5Thing @ 10062670 ====

void .debug::_GetRobotCounts__15AIPGController4FP5Thing(int param_1,ulonglong param_2)

{
  undefined4 uVar1;
  short sVar2;
  short sVar4;
  short sVar5;
  short sVar6;
  undefined8 uVar3;
  char cVar8;
  undefined2 uVar7;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  double dVar12;
  
  uVar1 = DAT_100b7720;
  _CreateRobotRatioCollections__15AIPGController4Fv();
  sVar4 = _GetNumPlayers__13PowerGridGameFv(uVar1);
  if ((param_2 & 0xffffffff) != 0) {
    iVar9 = param_1 + 0xa0;
    sVar2 = 0;
    for (lVar11 = 0x28; (short)lVar11 < 0x2d; lVar11 = lVar11 + 1) {
      sVar5 = _GetRobotCount__17PlayerPieceSpriteFs(param_2,lVar11);
      *(int *)(iVar9 + 0xf0) = (int)sVar5;
      sVar2 = sVar2 + sVar5 * ((short)lVar11 + -0x27);
      iVar9 = iVar9 + 4;
    }
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
    lVar11 = 1;
    while( true ) {
      if (sVar4 <= (short)lVar11) break;
      uVar3 = _GetPlayer__13PowerGridGameFs(uVar1,lVar11);
      cVar8 = _IsInGame__17PlayerPieceSpriteFv();
      if (cVar8 != '\0') {
        uVar7 = _GetClassCount__17PlayerPieceSpriteFs(uVar3,0);
        dVar12 = (double)_ComputeRatio__15AIPGController4Fll(param_1,sVar2,uVar7);
        FUN_100a3200(*(undefined4 *)(param_1 + 0x1cc),(int)dVar12);
      }
      lVar11 = lVar11 + 1;
    }
    iVar9 = param_1 + 0xb4;
    sVar2 = 0;
    for (lVar11 = 0x2d; (short)lVar11 < 0x32; lVar11 = lVar11 + 1) {
      sVar5 = _GetRobotCount__17PlayerPieceSpriteFs(param_2,lVar11);
      *(int *)(iVar9 + 0xf0) = (int)sVar5;
      sVar2 = sVar2 + sVar5 * ((short)lVar11 + -0x2c);
      iVar9 = iVar9 + 4;
    }
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
    lVar10 = 1;
    while( true ) {
      if (sVar4 <= (short)lVar10) break;
      uVar3 = _GetPlayer__13PowerGridGameFs(uVar1,lVar10);
      cVar8 = _IsInGame__17PlayerPieceSpriteFv();
      if (cVar8 != '\0') {
        uVar7 = _GetClassCount__17PlayerPieceSpriteFs(uVar3,1);
        dVar12 = (double)_ComputeRatio__15AIPGController4Fll(param_1,sVar2,uVar7);
        FUN_100a3200(*(undefined4 *)(param_1 + 0x1d0),(int)dVar12);
      }
      lVar10 = lVar10 + 1;
    }
    iVar9 = param_1 + 200;
    sVar2 = 0;
    for (sVar5 = 0x32; sVar5 < 0x37; sVar5 = sVar5 + 1) {
      sVar6 = _GetRobotCount__17PlayerPieceSpriteFs(param_2,lVar11);
      *(int *)(iVar9 + 0xf0) = (int)sVar6;
      sVar2 = sVar2 + sVar6 * (sVar5 + -0x31);
      iVar9 = iVar9 + 4;
    }
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
    lVar11 = 1;
    while( true ) {
      if (sVar4 <= (short)lVar11) break;
      uVar3 = _GetPlayer__13PowerGridGameFs(uVar1,lVar11);
      cVar8 = _IsInGame__17PlayerPieceSpriteFv();
      if (cVar8 != '\0') {
        uVar7 = _GetClassCount__17PlayerPieceSpriteFs(uVar3,2);
        dVar12 = (double)_ComputeRatio__15AIPGController4Fll(param_1,sVar2,uVar7);
        FUN_100a3200(*(undefined4 *)(param_1 + 0x1d4),(int)dVar12);
      }
      lVar11 = lVar11 + 1;
    }
  }
  return;
}


// ==== .CreateRobotRatioCollections__15AIPGController4Fv @ 100629c0 ====

void .debug::_CreateRobotRatioCollections__15AIPGController4Fv(longlong param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = _GetNumPlayers__13PowerGridGameFv(DAT_100b7720);
  for (sVar2 = 0; sVar2 < 3; sVar2 = sVar2 + 1) {
    _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x1cc,(longlong)sVar1 + -1);
    param_1 = param_1 + 4;
  }
  return;
}


// ==== .ComputeRatio__15AIPGController4Fll @ 10062a90 ====

double .debug::_ComputeRatio__15AIPGController4Fll(undefined8 param_1,uint param_2,uint param_3)

{
  if (param_2 == 0) {
    param_2 = 1;
  }
  if (param_3 == 0) {
    param_3 = 1;
  }
  if (param_2 == param_3) {
    return (double)*(float *)(PTR_DAT_100ab278 + 8);
  }
  if ((int)param_3 < (int)param_2) {
    return (double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                           *(double *)PTR_DAT_100ab274) /
                   (float)((double)CONCAT44(0x43300000,param_3 ^ 0x80000000) -
                          *(double *)PTR_DAT_100ab274));
  }
  return -(double)((float)((double)CONCAT44(0x43300000,param_3 ^ 0x80000000) -
                          *(double *)PTR_DAT_100ab274) /
                  (float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                         *(double *)PTR_DAT_100ab274));
}


// ==== .DoNothing__15AIPGController4Fv @ 10062b80 ====

void .debug::_DoNothing__15AIPGController4Fv(int param_1)

{
  short sVar1;
  
  sVar1 = _GetClassCount__17PlayerPieceSpriteFs(*(undefined4 *)(param_1 + 0xc),0);
  if ((*(char *)(param_1 + 0x202) == '\0') && (0 < sVar1)) {
    _CheckPostSpots__15AIPGController4Fv(param_1);
    if (*(char *)(param_1 + 0x1e0) == '\0') {
      _BuildPosts__15AIPGController4FP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
    }
    else {
      _Patrol__15AIPGController4Fv(param_1);
    }
  }
  return;
}


// ==== .BuildPosts__15AIPGController4FP5Thing @ 10062c40 ====

void .debug::_BuildPosts__15AIPGController4FP5Thing(int param_1,undefined8 param_2)

{
  int iVar1;
  short sVar2;
  char cVar3;
  
  _GetNumPlayers__13PowerGridGameFv(DAT_100b7720);
  if (*(char *)(param_1 + 0xfe) == '\0') {
    iVar1 = 0x7d - *(int *)(param_1 + 0x174);
    iVar1 = iVar1 / 0x28 + (iVar1 >> 0x1f);
    sVar2 = (short)iVar1 - (short)(iVar1 >> 0x1f);
    if (sVar2 < 1) {
      sVar2 = 1;
    }
    _BuildInitialRect__15AIPGController4Fs(param_1,sVar2);
    cVar3 = _ChooseRectangle__15AIPGController4Fv(param_1);
    *(char *)(param_1 + 0xfe) = cVar3;
    if (cVar3 != '\0') {
      sVar2 = *(short *)(param_1 + 0x114);
      *(short *)(param_1 + 0x118) = sVar2;
      *(undefined2 *)(param_1 + 0x116) = *(undefined2 *)(param_1 + 0x112);
      if (sVar2 == *(short *)(param_1 + 0x104)) {
        if (*(short *)(param_1 + 0x116) == *(short *)(param_1 + 0x102)) {
          *(undefined2 *)(param_1 + 0xd6) = 0;
        }
        else {
          *(undefined2 *)(param_1 + 0xd6) = 3;
        }
      }
      else if (sVar2 == *(short *)(param_1 + 0x108)) {
        if (*(short *)(param_1 + 0x116) == *(short *)(param_1 + 0x106)) {
          *(undefined2 *)(param_1 + 0xd6) = 2;
        }
        else {
          *(undefined2 *)(param_1 + 0xd6) = 1;
        }
      }
      else if (*(short *)(param_1 + 0x116) == *(short *)(param_1 + 0x102)) {
        *(undefined2 *)(param_1 + 0xd6) = 0;
      }
      else {
        *(undefined2 *)(param_1 + 0xd6) = 2;
      }
      *(undefined1 *)(param_1 + 0xff) = 0;
      *(undefined1 *)(param_1 + 0x100) = 0;
    }
  }
  else {
    _PlantPostAndMove__15AIPGController4FP5Thing(param_1,param_2);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) + ((int)*(short *)(param_1 + 0xd4) >> 1);
  }
  return;
}


// ==== .BuildBuilders__15AIPGController4Fv @ 10062df0 ====

void .debug::_BuildBuilders__15AIPGController4Fv(int param_1)

{
  undefined4 uVar1;
  short sVar2;
  undefined2 uVar3;
  char cVar4;
  
  uVar1 = DAT_100b7720;
  if (*(short *)(param_1 + 0x1f0) == 0) {
    FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),*(short *)(param_1 + 0x1f2) + 0x27);
  }
  else {
    sVar2 = _GetRobotCost__13PowerGridGameFs(DAT_100b7720,*(short *)(param_1 + 0x1f2) + 0x27);
    if (*(int *)(param_1 + 0x16c) < (int)sVar2) {
      uVar3 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 0x1f0) + 0x27);
      *(undefined2 *)(param_1 + 0x1ec) = uVar3;
      cVar4 = _CheckWaitEnergyTimer__15AIPGController4Fv(param_1);
      if (cVar4 != '\0') {
        FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),*(short *)(param_1 + 0x1f0) + 0x27);
      }
    }
    else {
      FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),*(short *)(param_1 + 0x1f2) + 0x27);
    }
  }
  return;
}


// ==== .BuildStrikers__15AIPGController4FUc @ 10062f40 ====

void .debug::_BuildStrikers__15AIPGController4FUc(int param_1,char param_2)

{
  undefined4 uVar1;
  undefined2 uVar3;
  char cVar5;
  short sVar4;
  undefined8 uVar2;
  ulonglong uVar6;
  short unaff_r28;
  
  uVar1 = DAT_100b7720;
  uVar6 = 0;
  if (*(short *)(param_1 + 500) == 0) {
    unaff_r28 = *(short *)(param_1 + 0x1f6) + 0x2c;
    uVar6 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),unaff_r28);
  }
  else {
    sVar4 = _GetRobotCost__13PowerGridGameFs(DAT_100b7720,*(short *)(param_1 + 0x1f6) + 0x2c);
    if (*(int *)(param_1 + 0x16c) < (int)sVar4) {
      uVar3 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 500) + 0x27);
      *(undefined2 *)(param_1 + 0x1ec) = uVar3;
      cVar5 = _CheckWaitEnergyTimer__15AIPGController4Fv(param_1);
      if (cVar5 != '\0') {
        unaff_r28 = *(short *)(param_1 + 500) + 0x2c;
        uVar6 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),unaff_r28);
      }
    }
    else {
      unaff_r28 = *(short *)(param_1 + 0x1f6) + 0x2c;
      uVar6 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),unaff_r28);
    }
  }
  if ((uVar6 & 0xffffffff) != 0) {
    *(undefined1 *)(param_1 + 0x202) = 0;
  }
  if (((param_2 != '\0') && ((uVar6 & 0xffffffff) != 0)) &&
     (sVar4 = _GetNumberOfCommands__13PowerGridGameFs(uVar1,unaff_r28), 1 < sVar4)) {
    _SetCommandNumber__11PieceSpriteFs(uVar6,2);
    uVar2 = _GetCommand__13PowerGridGameFss(uVar1,unaff_r28,2);
    FUN_100a3200(uVar6,uVar2);
  }
  return;
}


// ==== .BuildHackers__15AIPGController4Fv @ 10063120 ====

void .debug::_BuildHackers__15AIPGController4Fv(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  short sVar3;
  undefined2 uVar4;
  char cVar5;
  
  uVar1 = DAT_100b7720;
  iVar2 = 0;
  if (*(short *)(param_1 + 0x1f8) == 0) {
    iVar2 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),*(short *)(param_1 + 0x1fa) + 0x31);
  }
  else {
    sVar3 = _GetRobotCost__13PowerGridGameFs(DAT_100b7720,*(short *)(param_1 + 0x1fa) + 0x31);
    if (*(int *)(param_1 + 0x16c) < (int)sVar3) {
      uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 0x1f8) + 0x27);
      *(undefined2 *)(param_1 + 0x1ec) = uVar4;
      cVar5 = _CheckWaitEnergyTimer__15AIPGController4Fv(param_1);
      if (cVar5 != '\0') {
        iVar2 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),
                             *(short *)(param_1 + 0x1f8) + 0x31);
      }
    }
    else {
      iVar2 = FUN_100a3200(param_1,*(undefined4 *)(param_1 + 0xc),*(short *)(param_1 + 0x1fa) + 0x31
                          );
    }
  }
  if (iVar2 != 0) {
    _BuildStrikers__15AIPGController4FUc(param_1,1);
  }
  return;
}


// ==== .SaveEnergy__15AIPGController4Fv @ 10063290 ====

void .debug::_SaveEnergy__15AIPGController4Fv(void)

{
  return;
}


// ==== .ChooseRectangle__15AIPGController4Fv @ 100632d0 ====

ulonglong .debug::_ChooseRectangle__15AIPGController4Fv(int param_1)

{
  float fVar1;
  undefined4 uVar2;
  float fVar3;
  undefined *puVar4;
  undefined **ppuVar5;
  short sVar6;
  ulonglong uVar7;
  
  puVar4 = PTR_DAT_100ab278;
  ppuVar5 = &_toc;
  uVar7 = 0;
  if (*(char *)(param_1 + 0xff) == '\0') {
    fVar1 = *(float *)(PTR_DAT_100ab278 + 0x10);
    *(undefined2 *)(param_1 + 0x102) = *(undefined2 *)(param_1 + 0x10a);
    *(undefined2 *)(param_1 + 0x104) = *(undefined2 *)(param_1 + 0x10c);
    *(undefined2 *)(param_1 + 0x106) = *(undefined2 *)(param_1 + 0x10e);
    *(undefined2 *)(param_1 + 0x108) = *(undefined2 *)(param_1 + 0x110);
    fVar3 = *(float *)(param_1 + 0x11a) + *(float *)(param_1 + 0x11e);
    *(float *)(param_1 + 0x11a) = fVar3;
    if (fVar1 <= fVar3) {
      *(float *)(param_1 + 0x11a) = *(float *)(param_1 + 0x11a) - fVar1;
      sVar6 = _GetRandom(10);
      *(float *)(param_1 + 0x11a) =
           *(float *)(param_1 + 0x11a) +
           (float)((double)CONCAT44(0x43300000,(int)(short)(sVar6 + 6) ^ 0x80000000) -
                  *(double *)ppuVar5[-0x1c57]);
    }
    uVar2 = *(undefined4 *)(puVar4 + 8);
    fVar1 = *(float *)(puVar4 + 0x10);
    *(undefined4 *)(param_1 + 0x126) = uVar2;
    fVar3 = *(float *)(param_1 + 0x122) + *(float *)(param_1 + 0x11e);
    *(float *)(param_1 + 0x122) = fVar3;
    if (fVar1 <= fVar3) {
      *(undefined4 *)(param_1 + 0x122) = uVar2;
      *(short *)(param_1 + 0x158) = *(short *)(param_1 + 0x158) + -0x96;
      *(short *)(param_1 + 0x15e) = *(short *)(param_1 + 0x15e) + 0x96;
    }
    *(undefined1 *)(param_1 + 0xff) = 1;
  }
  sVar6 = 0;
  while( true ) {
    if (2 < sVar6) {
      return uVar7;
    }
    uVar7 = _ValidateRectangle__15AIPGController4Fv(param_1);
    if ((uVar7 & 0xff) != 0) break;
    _ChangeRectangle__15AIPGController4Fv(param_1);
    sVar6 = sVar6 + 1;
  }
  *(undefined2 *)(param_1 + 0x12e) = 0;
  return uVar7;
}


// ==== .ValidateRectangle__15AIPGController4Fv @ 10063480 ====

longlong .debug::_ValidateRectangle__15AIPGController4Fv(int param_1)

{
  bool bVar1;
  ushort uVar2;
  char cVar3;
  longlong lVar4;
  longlong lVar5;
  short sVar6;
  longlong lVar7;
  short sVar8;
  short sVar9;
  
  lVar4 = 1;
  bVar1 = false;
  sVar9 = 0;
  lVar5 = (longlong)*(short *)(param_1 + 0x104);
  while( true ) {
    sVar6 = (short)lVar5;
    if (*(short *)(param_1 + 0x108) < sVar6) break;
    lVar7 = (longlong)*(short *)(param_1 + 0x102);
    while( true ) {
      sVar8 = (short)lVar7;
      if (*(short *)(param_1 + 0x106) < sVar8) break;
      if ((((sVar6 == *(short *)(param_1 + 0x104)) || (sVar6 == *(short *)(param_1 + 0x108))) ||
          (sVar8 == *(short *)(param_1 + 0x102))) || (sVar8 == *(short *)(param_1 + 0x106))) {
        uVar2 = _GetPostOwner__5BoardFss(DAT_100b8abc,lVar5,lVar7);
        if (uVar2 == *(ushort *)(param_1 + 0xfc)) {
          sVar9 = sVar9 + 1;
          if (*(int *)(param_1 + 0x12a) <= (int)sVar9) {
            lVar4 = 0;
            break;
          }
        }
        else {
          if (uVar2 != 0) {
            lVar4 = 0;
            break;
          }
          cVar3 = _OwnedTileAdjacent__5BoardFllUc
                            (DAT_100b8abc,sVar6,sVar8,*(ushort *)(param_1 + 0xfc) & 0xff);
          if (cVar3 != '\0') {
            sVar9 = sVar9 + 1;
            if (*(int *)(param_1 + 0x12a) <= (int)sVar9) {
              lVar4 = 0;
              break;
            }
          }
        }
        if ((!bVar1) &&
           (cVar3 = _OwnedPostAdjacent__5BoardFllUc
                              (DAT_100b8abc,sVar6,sVar8,*(ushort *)(param_1 + 0xfc) & 0xff),
           cVar3 != '\0')) {
          *(short *)(param_1 + 0x114) = sVar6;
          bVar1 = true;
          *(short *)(param_1 + 0x112) = sVar8;
        }
      }
      lVar7 = lVar7 + 1;
    }
    if (lVar4 == 0) break;
    lVar5 = lVar5 + 1;
  }
  if (!bVar1) {
    lVar4 = 0;
  }
  return lVar4;
}


// ==== .ChangeRectangle__15AIPGController4Fv @ 10063640 ====

void .debug::_ChangeRectangle__15AIPGController4Fv(int param_1)

{
  float fVar1;
  undefined *puVar2;
  short sVar3;
  undefined **ppuVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  double dVar8;
  undefined8 local_28;
  
  puVar2 = PTR_DAT_100ab278;
  ppuVar4 = &_toc;
  *(float *)(param_1 + 0x126) = *(float *)(param_1 + 0x126) + *(float *)(PTR_DAT_100ab278 + 0x14);
  dVar7 = (double)_FastSinDegrees((double)*(float *)(param_1 + 0x11a));
  dVar8 = (double)_FastCosDegrees((double)*(float *)(param_1 + 0x11a));
  sVar5 = (short)(int)((double)*(float *)(param_1 + 0x126) * dVar7);
  sVar3 = *(short *)(param_1 + 0x10c) + sVar5;
  *(short *)(param_1 + 0x104) = sVar3;
  sVar6 = (short)(int)((double)*(float *)(param_1 + 0x126) * dVar8);
  *(short *)(param_1 + 0x108) = *(short *)(param_1 + 0x110) + sVar5;
  *(short *)(param_1 + 0x102) = *(short *)(param_1 + 0x10a) + sVar6;
  *(short *)(param_1 + 0x106) = *(short *)(param_1 + 0x10e) + sVar6;
  if ((((-1 < sVar3) && (-1 < *(short *)(param_1 + 0x102))) &&
      ((int)*(short *)(param_1 + 0x106) <= (int)ppuVar4[0x14dc])) &&
     ((int)*(short *)(param_1 + 0x108) <= (int)ppuVar4[0x14dc])) {
    return;
  }
  *(undefined2 *)(param_1 + 0x102) = *(undefined2 *)(param_1 + 0x10a);
  *(undefined2 *)(param_1 + 0x104) = *(undefined2 *)(param_1 + 0x10c);
  *(undefined2 *)(param_1 + 0x106) = *(undefined2 *)(param_1 + 0x10e);
  *(undefined2 *)(param_1 + 0x108) = *(undefined2 *)(param_1 + 0x110);
  dVar7 = (double)_AddAngle((double)*(float *)(param_1 + 0x11a),(double)*(float *)(param_1 + 0x11e))
  ;
  fVar1 = *(float *)(puVar2 + 0x10);
  *(float *)(param_1 + 0x11a) = (float)dVar7;
  if (fVar1 <= (float)dVar7) {
    *(float *)(param_1 + 0x11a) = *(float *)(param_1 + 0x11a) - fVar1;
    sVar3 = _GetRandom(10);
    local_28 = (double)CONCAT44(0x43300000,(int)(short)(sVar3 + 6) ^ 0x80000000);
    *(float *)(param_1 + 0x11a) =
         *(float *)(param_1 + 0x11a) + (float)(local_28 - *(double *)ppuVar4[-0x1c57]);
  }
  *(undefined4 *)(param_1 + 0x126) = *(undefined4 *)(puVar2 + 8);
  *(short *)(param_1 + 0x158) = *(short *)(param_1 + 0x158) + -0x32;
  *(short *)(param_1 + 0x12e) = *(short *)(param_1 + 0x12e) + 1;
  return;
}


// ==== .PlantPostAndMove__15AIPGController4FP5Thing @ 10063830 ====

void .debug::_PlantPostAndMove__15AIPGController4FP5Thing(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  ushort uVar4;
  short sVar5;
  char cVar6;
  undefined8 uVar2;
  int iVar3;
  float local_20;
  float local_1c;
  float local_18;
  
  uVar1 = DAT_100b7720;
  uVar4 = _GetCurrentEnergy__17PlayerPieceSpriteFv(param_2);
  if (*(ushort *)(param_1 + 0x1ee) <= uVar4) {
    _TileCorner2World(*(undefined2 *)(param_1 + 0x118),*(undefined2 *)(param_1 + 0x116),&local_20);
    _MoveTo__5ThingFfff((double)local_20,(double)local_1c,(double)local_18,param_2);
    _LimitMotion__14UIPGControllerFP5Thing(param_1,param_2);
    sVar5 = _GetPostOwner__5BoardFss
                      (DAT_100b8abc,*(undefined2 *)(param_1 + 0x118),
                       *(undefined2 *)(param_1 + 0x116));
    if (sVar5 == 0) {
      cVar6 = _OwnedTileAdjacent__5BoardFllUc
                        (DAT_100b8abc,*(undefined2 *)(param_1 + 0x118),
                         *(undefined2 *)(param_1 + 0x116),*(ushort *)(param_1 + 0xfc) & 0xff);
      if (cVar6 == '\0') {
        uVar2 = _GetEnergyCost__13PowerGridGameFs(uVar1,0x27);
        cVar6 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar2,0);
        if ((cVar6 != '\0') &&
           (iVar3 = _PlantPost__5BoardFllss
                              (DAT_100b8abc,*(undefined2 *)(param_1 + 0x118),
                               *(undefined2 *)(param_1 + 0x116),*(undefined2 *)(param_1 + 0xfc),10),
           iVar3 == 0)) {
          _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar2);
        }
      }
    }
    else if (sVar5 != *(short *)(param_1 + 0xfc)) {
      *(undefined1 *)(param_1 + 0xfe) = 0;
    }
    if (*(char *)(param_1 + 0x100) != '\0') {
      *(undefined1 *)(param_1 + 0xfe) = 0;
    }
    sVar5 = *(short *)(param_1 + 0xd6);
    if (sVar5 == 2) {
      sVar5 = *(short *)(param_1 + 0x118) + -1;
      *(short *)(param_1 + 0x118) = sVar5;
      if (sVar5 < *(short *)(param_1 + 0x104)) {
        *(undefined2 *)(param_1 + 0xd6) = 3;
        *(undefined2 *)(param_1 + 0x118) = *(undefined2 *)(param_1 + 0x104);
        *(undefined2 *)(param_1 + 0x116) = *(undefined2 *)(param_1 + 0x106);
      }
    }
    else if (sVar5 < 2) {
      if (sVar5 == 0) {
        sVar5 = *(short *)(param_1 + 0x118) + 1;
        *(short *)(param_1 + 0x118) = sVar5;
        if (*(short *)(param_1 + 0x108) < sVar5) {
          *(undefined2 *)(param_1 + 0xd6) = 1;
          *(undefined2 *)(param_1 + 0x118) = *(undefined2 *)(param_1 + 0x108);
          *(undefined2 *)(param_1 + 0x116) = *(undefined2 *)(param_1 + 0x102);
        }
      }
      else if ((-1 < sVar5) &&
              (sVar5 = *(short *)(param_1 + 0x116) + 1, *(short *)(param_1 + 0x116) = sVar5,
              *(short *)(param_1 + 0x106) < sVar5)) {
        *(undefined2 *)(param_1 + 0xd6) = 2;
        *(undefined2 *)(param_1 + 0x118) = *(undefined2 *)(param_1 + 0x108);
        *(undefined2 *)(param_1 + 0x116) = *(undefined2 *)(param_1 + 0x106);
      }
    }
    else if ((sVar5 < 4) &&
            (sVar5 = *(short *)(param_1 + 0x116) + -1, *(short *)(param_1 + 0x116) = sVar5,
            sVar5 < *(short *)(param_1 + 0x102))) {
      *(undefined2 *)(param_1 + 0xd6) = 0;
      *(undefined2 *)(param_1 + 0x118) = *(undefined2 *)(param_1 + 0x104);
      *(undefined2 *)(param_1 + 0x116) = *(undefined2 *)(param_1 + 0x102);
    }
    if ((*(short *)(param_1 + 0x118) == *(short *)(param_1 + 0x114)) &&
       (*(short *)(param_1 + 0x116) == *(short *)(param_1 + 0x112))) {
      *(undefined1 *)(param_1 + 0x100) = 1;
    }
  }
  return;
}


// ==== .BuildInitialRect__15AIPGController4Fs @ 10063b20 ====

void .debug::_BuildInitialRect__15AIPGController4Fs(int param_1,short param_2)

{
  bool bVar1;
  short sVar2;
  
  bVar1 = false;
  *(short *)(param_1 + 0x10c) = (short)*(undefined4 *)(param_1 + 0xc0);
  *(short *)(param_1 + 0x110) = (short)*(undefined4 *)(param_1 + 0xc0) + 1;
  *(short *)(param_1 + 0x10a) = (short)*(undefined4 *)(param_1 + 0xc4);
  *(short *)(param_1 + 0x10e) = (short)*(undefined4 *)(param_1 + 0xc4) + 1;
  while( true ) {
    if (bVar1) break;
    sVar2 = *(short *)(param_1 + 0x10c) + -1;
    *(short *)(param_1 + 0x10c) = sVar2;
    *(short *)(param_1 + 0x10a) = *(short *)(param_1 + 0x10a) + -1;
    *(short *)(param_1 + 0x110) = *(short *)(param_1 + 0x110) + 1;
    *(short *)(param_1 + 0x10e) = *(short *)(param_1 + 0x10e) + 1;
    if (sVar2 < 0) {
      *(undefined2 *)(param_1 + 0x10c) = 0;
    }
    if (*(short *)(param_1 + 0x10a) < 0) {
      *(undefined2 *)(param_1 + 0x10a) = 0;
    }
    if (DAT_100b7740 < *(short *)(param_1 + 0x110)) {
      *(short *)(param_1 + 0x110) = (short)DAT_100b7740;
    }
    if (DAT_100b7740 < *(short *)(param_1 + 0x10e)) {
      *(short *)(param_1 + 0x10e) = (short)DAT_100b7740;
    }
    if ((int)param_2 <= (int)*(short *)(param_1 + 0x110) - (int)*(short *)(param_1 + 0x10c)) {
      if ((int)param_2 <= (int)*(short *)(param_1 + 0x10e) - (int)*(short *)(param_1 + 0x10a)) {
        bVar1 = true;
      }
    }
  }
  *(int *)(param_1 + 0x12a) = param_2 + 1;
  return;
}


// ==== .ComputePostRatios__15AIPGController4Fv @ 10063c50 ====

void .debug::_ComputePostRatios__15AIPGController4Fv(int param_1)

{
  undefined4 uVar1;
  short sVar4;
  ulonglong uVar2;
  undefined8 uVar3;
  char cVar7;
  undefined2 uVar5;
  short sVar6;
  longlong lVar8;
  double dVar9;
  
  uVar1 = DAT_100b7720;
  sVar4 = _GetNumPlayers__13PowerGridGameFv(DAT_100b7720);
  if (*(int *)(param_1 + 0x184) == 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *(int *)(param_1 + 0x184) = (int)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      uVar5 = .glue::MemError();
      _ErrorTerminate(uVar5,&DAT_100b2bb8);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,(longlong)sVar4 + -1);
    }
  }
  if (*(int *)(param_1 + 0x188) == 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    *(int *)(param_1 + 0x188) = (int)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      uVar5 = .glue::MemError();
      _ErrorTerminate(uVar5,&DAT_100b2bb8);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,(longlong)sVar4 + -1);
    }
  }
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200();
  *(undefined4 *)(param_1 + 0x180) = 0;
  lVar8 = 1;
  while( true ) {
    if (sVar4 <= (short)lVar8) break;
    uVar3 = _GetPlayer__13PowerGridGameFs(uVar1,lVar8);
    cVar7 = _IsInGame__17PlayerPieceSpriteFv();
    if (cVar7 != '\0') {
      uVar5 = _GetActivePostCount__17PlayerPieceSpriteFv(uVar3);
      dVar9 = (double)_ComputeRatio__15AIPGController4Fll
                                (param_1,*(undefined4 *)(param_1 + 0x170),uVar5);
      FUN_100a3200(*(undefined4 *)(param_1 + 0x184),(int)dVar9);
      sVar6 = _GetInactivePostCount__17PlayerPieceSpriteFv(uVar3);
      dVar9 = (double)_ComputeRatio__15AIPGController4Fll
                                (param_1,*(undefined4 *)(param_1 + 0x170),sVar6);
      FUN_100a3200(*(undefined4 *)(param_1 + 0x188),(int)dVar9);
      *(int *)(param_1 + 0x180) = *(int *)(param_1 + 0x180) + (int)sVar6;
    }
    lVar8 = lVar8 + 1;
  }
  return;
}


// ==== .PossibleTarget__15AIPGController4FP5Thing @ 10063eb0 ====

void .debug::_PossibleTarget__15AIPGController4FP5Thing(int param_1,longlong param_2)

{
  undefined **ppuVar1;
  short sVar2;
  short sVar3;
  
  ppuVar1 = &_toc;
  if ((param_2 != 0) && (*(int *)(param_1 + 0xc) != 0)) {
    sVar2 = _GetOwner__11PieceSpriteFv();
    sVar3 = _GetOwner__11PieceSpriteFv(param_2);
    if (sVar3 == sVar2) {
      sVar2 = _GetType__5ThingFv(param_2);
      if ((int)sVar2 - 0x28U < 0xf) {
                    /* WARNING: Could not recover jumptable at 0x10064098. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)ppuVar1[sVar2 + 0x194])();
        return;
      }
    }
    else {
      sVar2 = _GetType__5ThingFv(param_2);
      if ((int)sVar2 - 0x27U < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x10063f30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (*(code *)ppuVar1[sVar2 + 0x1a4])();
        return;
      }
    }
  }
  return;
}


// ==== .ResetMoveRate__15AIPGController4Fv @ 100641b0 ====

void .debug::_ResetMoveRate__15AIPGController4Fv(int param_1)

{
  *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) - (int)*(short *)(param_1 + 0xd4);
  return;
}


// ==== .BuildRobot__15AIPGController4FP5Things @ 10064200 ====

ulonglong .debug::_BuildRobot__15AIPGController4FP5Things
                    (int param_1,longlong param_2,undefined8 param_3)

{
  undefined *puVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  char cVar7;
  int iVar5;
  undefined8 uVar4;
  short sVar6;
  ulonglong uVar8;
  double dVar9;
  undefined2 local_50;
  undefined2 local_4e;
  undefined1 local_4c [12];
  undefined1 auStack_40 [12];
  undefined1 auStack_34 [52];
  
  uVar2 = DAT_100b7720;
  puVar1 = PTR_DAT_100ab278;
  uVar8 = 0;
  if (param_2 == 0) {
    uVar8 = 0;
  }
  else {
    uVar3 = _GetOwner__11PieceSpriteFv(param_2);
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_40);
    dVar9 = (double)_GetDistanceTo(param_1 + 0x130,auStack_40);
    if ((float)dVar9 <= *(float *)(param_1 + 0x13c)) {
      cVar7 = _FindNearestActiveTile__5BoardFP5RwV3dssUc(DAT_100b8abc,local_4c,uVar3,1,1);
      if (cVar7 == '\0') {
        cVar7 = _FindNearestActiveTile__5BoardFP5RwV3dssUc(DAT_100b8abc,local_4c,uVar3,5,1);
        if (cVar7 == '\0') {
          _TileCenter2World((short)*(undefined4 *)(param_1 + 0xaa),
                            (short)*(undefined4 *)(param_1 + 0xae),local_4c);
          uVar4 = _GetEnergyCost__13PowerGridGameFs(uVar2,param_3);
          cVar7 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar4,0);
          if ((cVar7 != '\0') &&
             (uVar8 = _MakeRobot__13PowerGridGameFssP5RwV3dss(uVar2,param_3,uVar3,local_4c,0,0),
             uVar8 == 0)) {
            _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar4);
          }
        }
        else {
          uVar4 = _GetEnergyCost__13PowerGridGameFs(uVar2,param_3);
          cVar7 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar4,0);
          if ((cVar7 != '\0') &&
             (uVar8 = _MakeRobot__13PowerGridGameFssP5RwV3dss(uVar2,param_3,uVar3,local_4c,0,0),
             uVar8 == 0)) {
            _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar4);
          }
        }
      }
      else {
        uVar4 = _GetEnergyCost__13PowerGridGameFs(uVar2,param_3);
        cVar7 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar4,0);
        if ((cVar7 != '\0') &&
           (uVar8 = _MakeRobot__13PowerGridGameFssP5RwV3dss(uVar2,param_3,uVar3,local_4c,0,0),
           uVar8 == 0)) {
          _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar4);
        }
      }
      if ((uVar8 & 0xffffffff) != 0) {
        uVar3 = _AngleToTarget(local_4c,param_1 + 0x130);
        _RotateTo__5ThingFfff
                  ((double)*(float *)(puVar1 + 8),uVar3,(double)*(float *)(puVar1 + 8),uVar8);
        sVar6 = _GetNumberOfCommands__13PowerGridGameFs(uVar2,param_3);
        if (2 < sVar6) {
          sVar6 = _GetRandom(sVar6 + -1);
          _SetCommandNumber__11PieceSpriteFs(uVar8,sVar6 + 2);
          uVar3 = _GetCommand__13PowerGridGameFss(uVar2,param_3,sVar6 + 2);
          FUN_100a3200(uVar8,uVar3);
        }
      }
    }
    else {
      _AngleToTarget(auStack_40,param_1 + 0x130);
      _RotateToY__5ThingFf(param_2);
      _MoveByZ__5ThingFfUc(-(double)*(float *)(param_1 + 0x140),param_2);
      uVar3 = _GetEnergyCost__13PowerGridGameFs(uVar2,0x27);
      cVar7 = _TakeEnergy__17PlayerPieceSpriteFUlUc(param_2,uVar3,0);
      if (cVar7 != '\0') {
        _GetPosition__5ThingFP5RwV3d(param_2,auStack_34);
        _World2Tile(auStack_34,&local_50,&local_4e);
        iVar5 = _PlantPost__5BoardFllss
                          (DAT_100b8abc,local_50,local_4e,*(undefined2 *)(param_1 + 0xfc),10);
        if (iVar5 == 0) {
          _RestoreEnergy__17PlayerPieceSpriteFUl(param_2,uVar3);
        }
      }
      uVar8 = 0;
    }
  }
  return uVar8;
}


// ==== .Patrol__15AIPGController4Fv @ 10064610 ====

void .debug::_Patrol__15AIPGController4Fv(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  short sVar5;
  undefined2 uVar6;
  char cVar7;
  undefined8 uVar3;
  int iVar4;
  short sVar8;
  longlong lVar9;
  short local_30;
  short local_2e;
  float local_2c;
  float local_28;
  float local_24;
  undefined1 auStack_20 [32];
  
  uVar2 = DAT_100b7720;
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  if (*(char *)(param_1 + 0x1e0) == '\0') {
    *(undefined1 *)(param_1 + 0x1e0) = 1;
    sVar5 = _GetMapSize__6GroundFv(DAT_100b8abc);
    uVar6 = _GetRandom(sVar5 + 1);
    *(undefined2 *)(param_1 + 0x1e4) = uVar6;
    uVar6 = _GetRandom(sVar5 + 1);
    *(undefined2 *)(param_1 + 0x1e2) = uVar6;
  }
  else {
    _GetPosition__5ThingFP5RwV3d(uVar1,auStack_20);
    _World2Tile(auStack_20,&local_30,&local_2e);
    sVar8 = local_30 - *(short *)(param_1 + 0x1e4);
    lVar9 = (longlong)sVar8;
    sVar5 = local_2e - *(short *)(param_1 + 0x1e2);
    iVar4 = (int)sVar5;
    if ((lVar9 == 0) && (sVar5 == 0)) {
      *(undefined1 *)(param_1 + 0x1e0) = 0;
      sVar5 = 0;
    }
    else {
      if (sVar5 < 0) {
        iVar4 = -(int)sVar5;
      }
      if (sVar8 < 0) {
        lVar9 = -lVar9;
      }
      if (iVar4 < (int)lVar9) {
        sVar8 = sVar8 / sVar8;
        sVar5 = 0;
      }
      else {
        sVar5 = sVar5 / sVar5;
        sVar8 = 0;
      }
    }
    sVar8 = local_30 + sVar8;
    sVar5 = local_2e + sVar5;
    _TileCorner2World(sVar8,sVar5,&local_2c);
    _MoveTo__5ThingFfff((double)local_2c,(double)local_28,(double)local_24,uVar1);
    _LimitMotion__14UIPGControllerFP5Thing(param_1,uVar1);
    cVar7 = _IsPostOnMap__5BoardFss(DAT_100b8abc,sVar8,sVar5);
    if (cVar7 != '\0') {
      uVar3 = _GetEnergyCost__13PowerGridGameFs(uVar2,0x27);
      cVar7 = _TakeEnergy__17PlayerPieceSpriteFUlUc(uVar1,uVar3,0);
      if ((cVar7 != '\0') &&
         (iVar4 = _PlantPost__5BoardFllss
                            (DAT_100b8abc,sVar8,sVar5,*(undefined2 *)(param_1 + 0xfc),10),
         iVar4 == 0)) {
        _RestoreEnergy__17PlayerPieceSpriteFUl(uVar1,uVar3);
      }
    }
  }
  return;
}


// ==== .SetTileLocation__15AIPGController4Fll @ 10064850 ====

void .debug::_SetTileLocation__15AIPGController4Fll
               (int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0xc0) = param_2;
  *(undefined4 *)(param_1 + 0xc4) = param_3;
  return;
}


// ==== .SetMoveTime__15AIPGController4Fss @ 100648a0 ====

void .debug::_SetMoveTime__15AIPGController4Fss(int param_1,short param_2,short param_3)

{
  short sVar1;
  
  *(short *)(param_1 + 0xd4) = param_2;
  if (param_2 < param_3) {
    sVar1 = _GetRandom((param_3 - param_2) + 1);
    *(short *)(param_1 + 0xd4) = *(short *)(param_1 + 0xd4) + sVar1;
  }
  return;
}


// ==== .KillPlayer__15AIPGController4Fv @ 10064930 ====

void .debug::_KillPlayer__15AIPGController4Fv(int param_1)

{
  *(undefined1 *)(param_1 + 0x1e6) = 1;
  return;
}


// ==== .DoRandomMove__15AIPGController4FP5Thing @ 10064970 ====

void .debug::_DoRandomMove__15AIPGController4FP5Thing(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  undefined2 local_30;
  undefined2 local_2e;
  float local_2c;
  float local_28;
  float local_24;
  
  ppuVar2 = &_toc;
  sVar3 = _GetRandom(3);
  sVar4 = _GetRandom(3);
  _GetPosition__5ThingFP5RwV3d(param_2,&local_2c);
  dVar7 = *(double *)ppuVar2[-0x1c57];
  puVar1 = ppuVar2[0x14df];
  _World2Tile(&local_2c,&local_30,&local_2e);
  sVar5 = _GetTileOwner__5BoardFll(ppuVar2[0x19bb],local_30,local_2e);
  sVar6 = _GetOwner__11PieceSpriteFv(param_2);
  if (sVar5 == sVar6) {
    _MoveTo__5ThingFfff((double)((float)((double)CONCAT44(0x43300000,
                                                          (int)(short)(sVar3 + -1) ^ 0x80000000) -
                                        dVar7) * (float)puVar1 + local_2c),(double)local_28,
                        (double)((float)((double)CONCAT44(0x43300000,
                                                          (int)(short)(sVar4 + -1) ^ 0x80000000) -
                                        dVar7) * (float)puVar1 + local_24),param_2);
  }
  return;
}


// ==== .SetRobotLevels__15AIPGController4FPs @ 10064ae0 ====

void .debug::_SetRobotLevels__15AIPGController4FPs(int param_1,int param_2)

{
  undefined4 uVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  bool bVar5;
  
  uVar1 = DAT_100b7720;
  sVar2 = _GetRandom(6);
  sVar3 = 0;
  bVar5 = false;
  while (!bVar5) {
    if (*(short *)(param_2 + sVar2 * 2) == 0) {
      bVar5 = true;
    }
    else {
      sVar2 = sVar2 + 1;
      if (5 < sVar2) {
        sVar2 = 0;
      }
    }
    sVar3 = sVar3 + 1;
    if (5 < sVar3) {
      bVar5 = true;
    }
  }
  sVar3 = sVar2 + 1;
  *(undefined2 *)(param_1 + 0x1f0) = *(undefined2 *)(param_2 + sVar2 * 2);
  if (5 < sVar3) {
    sVar3 = 0;
  }
  sVar2 = sVar3 + 1;
  *(undefined2 *)(param_1 + 500) = *(undefined2 *)(param_2 + sVar3 * 2);
  if (5 < sVar2) {
    sVar2 = 0;
  }
  sVar3 = sVar2 + 1;
  *(undefined2 *)(param_1 + 0x1f8) = *(undefined2 *)(param_2 + sVar2 * 2);
  if (5 < sVar3) {
    sVar3 = 0;
  }
  sVar2 = sVar3 + 1;
  *(undefined2 *)(param_1 + 0x1f2) = *(undefined2 *)(param_2 + sVar3 * 2);
  if (5 < sVar2) {
    sVar2 = 0;
  }
  sVar3 = sVar2 + 1;
  *(undefined2 *)(param_1 + 0x1f6) = *(undefined2 *)(param_2 + sVar2 * 2);
  if (5 < sVar3) {
    sVar3 = 0;
  }
  *(undefined2 *)(param_1 + 0x1fa) = *(undefined2 *)(param_2 + sVar3 * 2);
  sVar2 = *(short *)(param_1 + 0x1f0);
  if (*(short *)(param_1 + 0x1f2) < sVar2) {
    *(short *)(param_1 + 0x1f0) = *(short *)(param_1 + 0x1f2);
    *(short *)(param_1 + 0x1f2) = sVar2;
  }
  if (*(short *)(param_1 + 0x1f0) == 0) {
    *(undefined2 *)(param_1 + 0x1f2) = 1;
    uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,0x28);
    *(undefined2 *)(param_1 + 0x1fc) = uVar4;
  }
  else {
    *(undefined2 *)(param_1 + 0x1f0) = 1;
    uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,0x28);
    *(undefined2 *)(param_1 + 0x1fc) = uVar4;
  }
  sVar2 = *(short *)(param_1 + 500);
  if (*(short *)(param_1 + 0x1f6) < sVar2) {
    *(short *)(param_1 + 500) = *(short *)(param_1 + 0x1f6);
    *(short *)(param_1 + 0x1f6) = sVar2;
  }
  if (*(short *)(param_1 + 500) == 0) {
    uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 0x1f6) + 0x2c);
    *(undefined2 *)(param_1 + 0x1fe) = uVar4;
  }
  else {
    uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 500) + 0x2c);
    *(undefined2 *)(param_1 + 0x1fe) = uVar4;
  }
  sVar2 = *(short *)(param_1 + 0x1f8);
  if (*(short *)(param_1 + 0x1fa) < sVar2) {
    *(short *)(param_1 + 0x1f8) = *(short *)(param_1 + 0x1fa);
    *(short *)(param_1 + 0x1fa) = sVar2;
  }
  if (*(short *)(param_1 + 0x1f8) == 0) {
    uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 0x1fa) + 0x31);
    *(undefined2 *)(param_1 + 0x200) = uVar4;
  }
  else {
    uVar4 = _GetRobotCost__13PowerGridGameFs(uVar1,*(short *)(param_1 + 0x1f8) + 0x31);
    *(undefined2 *)(param_1 + 0x200) = uVar4;
  }
  return;
}


// ==== .CheckWaitEnergyTimer__15AIPGController4Fv @ 10064da0 ====

undefined8 .debug::_CheckWaitEnergyTimer__15AIPGController4Fv(int param_1)

{
  longlong lVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (*(uint *)(param_1 + 0x1e8) == 0) {
    *(undefined4 *)(param_1 + 0x1e8) = 300;
  }
  else {
    lVar1 = (ulonglong)*(uint *)(param_1 + 0x1e8) - (ulonglong)DAT_100b8a5c;
    *(int *)(param_1 + 0x1e8) = (int)lVar1;
    if (lVar1 < 1) {
      *(undefined4 *)(param_1 + 0x1e8) = 0;
      uVar2 = 1;
    }
    else if ((int)*(short *)(param_1 + 0x1ec) < *(int *)(param_1 + 0x16c)) {
      _BuildPosts__15AIPGController4FP5Thing(param_1,*(undefined4 *)(param_1 + 0xc));
    }
  }
  return uVar2;
}


// ==== .CheckPostSpots__15AIPGController4Fv @ 10064e60 ====

void .debug::_CheckPostSpots__15AIPGController4Fv(int param_1)

{
  int iVar1;
  undefined2 local_20;
  undefined2 local_1e;
  
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x18c,10);
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  if (((*(int *)(param_1 + 0x18c) != 0) && (*(char *)(param_1 + 0x1e0) == '\0')) &&
     (iVar1 = FUN_100a3200(), 0 < iVar1)) {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x18c),0,&local_20);
    *(undefined1 *)(param_1 + 0x1e0) = 1;
    *(undefined2 *)(param_1 + 0x1e2) = local_20;
    *(undefined2 *)(param_1 + 0x1e4) = local_1e;
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x18c),0);
  }
  return;
}


// ==== .PostSpotAvailable__15AIPGController4Fss @ 10064f50 ====

void .debug::_PostSpotAvailable__15AIPGController4Fss
               (int param_1,undefined2 param_2,undefined2 param_3)

{
  undefined4 local_20;
  
  local_20 = CONCAT22(param_3,param_2);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x18c,10);
  if (*(int *)(param_1 + 0x18c) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0x18c),local_20);
  }
  return;
}
