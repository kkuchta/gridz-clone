// ==== .PreventSysRestart @ 100079c0 ====

undefined8 .debug::_PreventSysRestart(void)

{
  return 0;
}


// ==== .PreventSleepMode @ 100079f0 ====

void .debug::_PreventSleepMode(void)

{
  short sVar1;
  int local_4c;
  int local_20 [8];
  
  if (DAT_100b7669 == '\0') {
    sVar1 = .glue::Gestalt(0x706f7772,local_20);
    if (((sVar1 == 0) && (local_20[0] != 0)) && (*(int *)(local_4c + -0x7bc0) != 0)) {
      .glue::AutoSleepControl(0);
      .glue::DimmingControl(0);
      _PreventSysRestart(1);
      DAT_100b7669 = '\x01';
    }
  }
  return;
}


// ==== .AllowSleepMode @ 10007ab0 ====

void .debug::_AllowSleepMode(void)

{
  if ((DAT_100b7669 != '\0') && (.TVect::AutoSleepControl != (undefined *)0x0)) {
    .glue::AutoSleepControl(1);
    .glue::DimmingControl(1);
    _PreventSysRestart(0);
    DAT_100b7669 = '\0';
  }
  return;
}


// ==== .MyShieldCursor @ 10007b40 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void .debug::_MyShieldCursor(undefined8 param_1,undefined4 param_2)

{
  undefined4 uStack0000001c;
  
  if ((ram0x100aed28 < 0x1000) && (DAT_100b7668 == '\0')) {
    uStack0000001c = param_2;
    .glue::ShieldCursor();
  }
  return;
}


// ==== .MyUnShieldCursor @ 10007bb0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void .debug::_MyUnShieldCursor(void)

{
  if ((ram0x100aed28 < 0x1000) && (DAT_100b7668 == '\0')) {
    .glue::ShowCursor();
  }
  return;
}


// ==== .CheckSystemVersion @ 10007c20 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void .debug::_CheckSystemVersion(void)

{
  short sVar1;
  
  sVar1 = .glue::Gestalt(0x73797376,s__kMakerSize__Must_Be_Increased_100aed09 + 0x1f);
  if (sVar1 != 0) {
    ram0x100aed28 = 0x860;
  }
  return;
}


// ==== .TestFileThere @ 10007ca0 ====

undefined8 .debug::_TestFileThere(void)

{
  return 1;
}


// ==== .GetInitialCD @ 10007cd0 ====

bool .debug::_GetInitialCD(char param_1,undefined8 param_2,undefined8 param_3)

{
  bool bVar1;
  int iVar3;
  char cVar5;
  undefined8 uVar2;
  int iVar4;
  bool bVar6;
  int local_26c;
  ushort local_240 [2];
  uint local_23c;
  short local_238;
  uint local_236;
  byte local_228 [256];
  undefined1 auStack_128 [296];
  
  iVar3 = .glue::TickCount();
  bVar1 = false;
  bVar6 = true;
  cVar5 = _TestFileThere(param_2,param_3);
  if (cVar5 == '\0') {
    if (DAT_100b7d90 != 0) {
                    /* VCALL slot 0xb4: Hide | QuitGame */
      FUN_100a3200();
    }
    FUN_100a0700(local_228,param_2);
    _c2pstr(local_228);
    FUN_100a0700(auStack_128,param_3);
    _c2pstr(auStack_128);
    .glue::ParamText(local_228,0,0,0);
    .glue::SetGDevice(*(undefined4 *)(local_26c + 0x6738));
    if (param_1 == '\0') {
      uVar2 = .glue::GetNewDialog(0x192,0,0xffffffffffffffff);
    }
    else {
      uVar2 = .glue::GetNewDialog(0x191,0,0xffffffffffffffff);
    }
    do {
      .glue::WaitNextEvent(0xffff,&local_238,0x14,0);
      cVar5 = .glue::IsDialogEvent(&local_238);
      if (cVar5 != '\0') {
        .glue::DialogSelect(&local_238,&local_23c,local_240);
      }
      local_240[0] = 0;
      if ((local_238 == 0xf) && ((local_236 & 0xff000000) != 0)) {
        if ((local_236 & 1) == 0) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
      }
      if (((local_238 == 7) && ((local_236 & 0xffff0000) == 0)) &&
         (cVar5 = _TestFileThere(param_2,param_3), cVar5 != '\0')) {
        local_240[0] = 2;
      }
      iVar4 = .glue::TickCount();
      if (900 < (uint)(iVar4 - iVar3)) {
        cVar5 = _TestFileThere(param_2,param_3);
        if (cVar5 == '\0') {
          iVar3 = .glue::TickCount();
        }
        else {
          local_240[0] = 2;
        }
      }
    } while ((local_240[0] == 0) || (2 < local_240[0]));
    if (bVar1) {
      bVar6 = true;
      do {
        local_240[0] = 0;
        .glue::WaitNextEvent(0xffff,&local_238,0x14,0);
        if (((local_238 == 0xf) && ((local_236 & 0x1000000) != 0)) && ((local_236 & 1) != 0)) {
          bVar6 = false;
        }
      } while (bVar6);
    }
    .glue::DisposeDialog(uVar2);
    bVar6 = local_240[0] != 1;
                    /* VCALL slot 0xb0: IsLocationVisible | Show | StartGame */
    if ((DAT_100b7d90 != 0) && (FUN_100a3200(), *(int *)(local_26c + 0x5350) != 0)) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200();
    }
  }
  return bVar6;
}


// ==== .VectorMagnitude__FP5RwV3d @ 10007ff0 ====

void .debug::_VectorMagnitude__FP5RwV3d(float *param_1)

{
  .glue::sqrt((double)(*param_1 * *param_1) + (double)(param_1[1] * param_1[1]) +
              (double)(param_1[2] * param_1[2]));
  return;
}


// ==== .RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d @ 10008060 ====

float * .debug::_RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d
                  (float *param_1,float *param_2,float *param_3)

{
  *param_3 = *param_1 - *param_2;
  param_3[1] = param_1[1] - param_2[1];
  param_3[2] = param_1[2] - param_2[2];
  return param_3;
}


// ==== .RwScaleVector__FP5RwV3ddP5RwV3d @ 100080e0 ====

float * .debug::_RwScaleVector__FP5RwV3ddP5RwV3d
                  (double param_1,float *param_2,undefined8 param_3,undefined8 param_4,
                  float *param_5)

{
  *param_5 = (float)((double)*param_2 * param_1);
  param_5[1] = (float)((double)param_2[1] * param_1);
  param_5[2] = (float)((double)param_2[2] * param_1);
  return param_5;
}


// ==== .RwTransformPoint__FP5RwV3dP10RwMatrix4d @ 10008150 ====

void .debug::_RwTransformPoint__FP5RwV3dP10RwMatrix4d(float *param_1,float *param_2)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  double dVar12;
  
  fVar1 = *param_1;
  fVar2 = param_1[1];
  fVar3 = param_1[2];
  fVar4 = param_2[1];
  fVar5 = param_2[2];
  fVar6 = param_2[5];
  fVar7 = param_2[6];
  fVar8 = param_2[9];
  fVar9 = param_2[10];
  fVar10 = param_2[0xd];
  fVar11 = param_2[0xe];
  dVar12 = (double)(fVar1 * param_2[3]) + (double)(fVar2 * param_2[7]) +
           (double)(fVar3 * param_2[0xb]) + (double)param_2[0xf];
  if (*(double *)PTR_DAT_100ab090 == dVar12) {
    return;
  }
  *param_1 = (float)((double)(fVar3 * param_2[8] + fVar2 * param_2[4] + fVar1 * *param_2 +
                             param_2[0xc]) / dVar12);
  param_1[1] = (float)((double)(fVar3 * fVar8 + fVar2 * fVar6 + fVar1 * fVar4 + fVar10) / dVar12);
  param_1[2] = (float)((double)(fVar3 * fVar9 + fVar2 * fVar7 + fVar1 * fVar5 + fVar11) / dVar12);
  return;
}


// ==== .RwTransformPointTo__FP5RwV3dP10RwMatrix4dP5RwV3d @ 10008260 ====

void .debug::_RwTransformPointTo__FP5RwV3dP10RwMatrix4dP5RwV3d
               (float *param_1,float *param_2,float *param_3)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  double dVar12;
  
  fVar1 = *param_1;
  fVar2 = param_1[1];
  fVar3 = param_1[2];
  fVar4 = param_2[1];
  fVar5 = param_2[2];
  fVar6 = param_2[5];
  fVar7 = param_2[6];
  fVar8 = param_2[9];
  fVar9 = param_2[10];
  dVar12 = (double)(fVar1 * param_2[3]) + (double)(fVar2 * param_2[7]) +
           (double)(fVar3 * param_2[0xb]) + (double)param_2[0xf];
  fVar10 = param_2[0xd];
  fVar11 = param_2[0xe];
  if (*(double *)PTR_DAT_100ab090 == dVar12) {
    *param_3 = *param_1;
    param_3[1] = param_1[1];
    param_3[2] = param_1[2];
    return;
  }
  dVar12 = *(double *)(PTR_DAT_100ab090 + 8) / dVar12;
  *param_3 = (float)((double)(fVar3 * param_2[8] + fVar2 * param_2[4] + fVar1 * *param_2 +
                             param_2[0xc]) * dVar12);
  param_3[1] = (float)((double)(fVar3 * fVar8 + fVar2 * fVar6 + fVar1 * fVar4 + fVar10) * dVar12);
  param_3[2] = (float)((double)(fVar3 * fVar9 + fVar2 * fVar7 + fVar1 * fVar5 + fVar11) * dVar12);
  return;
}


// ==== .RwCreateMatrix__Fv @ 100083a0 ====

void .debug::_RwCreateMatrix__Fv(void)

{
  .glue::NewPtr(0x40);
  return;
}


// ==== .RwDestroyMatrix__FP10RwMatrix4d @ 100083f0 ====

undefined8 .debug::_RwDestroyMatrix__FP10RwMatrix4d(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposePtr();
  }
  return 0;
}


// ==== .RwScratchMatrix__Fv @ 10008460 ====

undefined * .debug::_RwScratchMatrix__Fv(void)

{
  return &DAT_100b7670;
}


// ==== .RwPopScratchMatrix__Fv @ 10008490 ====

undefined8 .debug::_RwPopScratchMatrix__Fv(void)

{
  return 0;
}


// ==== .RwPushScratchMatrix__Fv @ 100084d0 ====

undefined8 .debug::_RwPushScratchMatrix__Fv(void)

{
  return 0;
}


// ==== .BuildRotationMatrix__FP10RwMatrix4dfff @ 10008510 ====

void .debug::_BuildRotationMatrix__FP10RwMatrix4dfff
               (undefined8 param_1,double param_2,double param_3)

{
  float fVar1;
  float fVar2;
  float *pfVar3;
  undefined **ppuVar4;
  float *pfVar5;
  double extraout_f1;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  
  ppuVar4 = &_toc;
  pfVar5 = (float *)FUN_1009c610();
  dVar11 = -extraout_f1;
  pfVar3 = (float *)ppuVar4[-0x1cd1];
  dVar6 = (double)_FastCosDegrees(dVar11);
  dVar11 = (double)_FastSinDegrees(dVar11);
  param_2 = -param_2;
  dVar7 = (double)_FastCosDegrees(param_2);
  dVar8 = (double)_FastSinDegrees(param_2);
  param_3 = -param_3;
  dVar9 = (double)_FastCosDegrees(param_3);
  dVar10 = (double)_FastSinDegrees(param_3);
  fVar1 = *pfVar3;
  fVar2 = pfVar3[1];
  *pfVar5 = (float)(dVar7 * dVar9);
  pfVar5[4] = (float)(dVar11 * (double)(float)(dVar8 * dVar9) + (double)(float)(dVar6 * dVar10));
  pfVar5[8] = -(float)(dVar6 * (double)(float)(dVar8 * dVar9) - (double)(float)(dVar11 * dVar10));
  pfVar5[0xc] = fVar1;
  pfVar5[1] = (float)(dVar7 * dVar10);
  pfVar5[5] = (float)(dVar6 * dVar9 - (double)(float)(dVar8 * (double)(float)(dVar11 * dVar10)));
  pfVar5[9] = (float)(dVar8 * (double)(float)(dVar6 * dVar10) + (double)(float)(dVar11 * dVar9));
  pfVar5[0xd] = fVar1;
  pfVar5[2] = (float)dVar8;
  pfVar5[6] = -(float)(dVar11 * dVar7);
  pfVar5[10] = (float)(dVar6 * dVar7);
  pfVar5[0xe] = fVar1;
  pfVar5[3] = fVar1;
  pfVar5[7] = fVar1;
  pfVar5[0xb] = fVar1;
  pfVar5[0xf] = fVar2;
  FUN_1009c660();
  return;
}


// ==== .RwAddVectorTo__FP5RwV3dP5RwV3d @ 10008680 ====

void .debug::_RwAddVectorTo__FP5RwV3dP5RwV3d(float *param_1,float *param_2)

{
  *param_2 = *param_2 + *param_1;
  param_2[1] = param_2[1] + param_1[1];
  param_2[2] = param_2[2] + param_1[2];
  return;
}


// ==== .DoRegisterDialog @ 10008f90 ====

bool .debug::_DoRegisterDialog(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  ulonglong uVar1;
  short sVar2;
  bool bVar3;
  ulonglong uVar4;
  int local_5c;
  short local_30 [2];
  undefined4 local_2c [11];
  
  bVar3 = false;
  sVar2 = 1;
  uVar4 = 0;
  _UseArrowCursor();
  .glue::GetPort(local_2c);
  uVar1 = .glue::NewModalFilterUPP(*(undefined4 *)(local_5c + -0x7334));
  if (uVar1 != 0) {
    uVar4 = _OpenThisDialog();
    if (uVar4 != 0) {
      .glue::ShowCursor();
      while( true ) {
        if (sVar2 == 0) break;
        .glue::ModalDialog(uVar1,local_30);
        sVar2 = _DoDialogItem(uVar4,local_30[0]);
      }
      bVar3 = local_30[0] == 1;
      if (bVar3) {
        _GetDlgString(uVar4,4,param_1);
        _GetDlgString(uVar4,6,param_2);
        _GetDlgString(uVar4,8,param_3);
      }
    }
  }
  if ((uVar4 & 0xffffffff) != 0) {
    _CloseThisDialog(uVar4);
  }
  if ((uVar1 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar1);
  }
  .glue::SetPort(local_2c[0]);
  return bVar3;
}


// ==== .MyFilter @ 100090e0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyFilter(undefined8 param_1,ushort *param_2,undefined2 *param_3)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  short sVar6;
  int iVar4;
  uint uVar5;
  undefined8 uVar7;
  int local_5c;
  short local_30 [2];
  undefined4 local_2c;
  undefined1 auStack_28 [40];
  
  uVar7 = 0;
  bVar2 = false;
  uVar1 = *param_2;
  uVar5 = *(uint *)(param_2 + 1);
  if (uVar1 == 6) {
    uVar3 = .glue::GetDialogWindow();
    if (uVar5 == uVar3) {
      _DoDialogUpdate(param_1);
      *param_3 = 0;
      uVar7 = 1;
    }
    goto LAB_10009350;
  }
  if (5 < uVar1) {
    if ((uVar1 == 8) && (uVar3 = .glue::GetDialogWindow(), uVar5 == uVar3)) {
      _DoDialogActivate(param_1,param_2[7] & 1);
      *param_3 = 0;
    }
    goto LAB_10009350;
  }
  if (uVar1 != 3) {
    if ((uVar1 < 3) && (uVar1 != 0)) {
      _DAT_100ab4e0 = *(undefined4 *)(param_2 + 5);
      .glue::GlobalToLocal(&DAT_100ab4e0);
      *(uint *)(local_5c + -0x6eec) = (uint)param_2[7];
      uVar7 = _CheckUserItems(*(undefined4 *)(local_5c + -0x6ef0),param_3);
    }
    goto LAB_10009350;
  }
  uVar5 = uVar5 & 0xff;
  if ((uVar5 == 0xd) || (uVar5 == 3)) {
    *param_3 = 1;
    uVar7 = 1;
    bVar2 = true;
    goto LAB_10009350;
  }
  if ((param_2[7] & 0x100) == 0) goto LAB_10009350;
  if (uVar5 == 0x58) {
LAB_10009278:
    iVar4 = _TextSelected(param_1);
    if (iVar4 != 0) {
      .glue::DialogCut(param_1);
      .glue::TEToScrap();
    }
  }
  else if (uVar5 < 0x58) {
    if (uVar5 != 0x42) {
      if (uVar5 < 0x42) {
        if (uVar5 == 0x2e) {
          *param_3 = 2;
          bVar2 = true;
        }
        else if ((0x2d < uVar5) && (0x40 < uVar5)) {
LAB_100092fc:
          sVar6 = .glue::GetDialogKeyboardFocusItem(param_1);
          if (-1 < sVar6) {
            uVar7 = .glue::GetDialogKeyboardFocusItem(param_1);
            .glue::SelectDialogItemText(param_1,uVar7,0,0x7fff);
          }
          *param_3 = 0;
        }
      }
      else {
        if (uVar5 == 0x56) goto LAB_100092c8;
        if ((uVar5 < 0x56) && (uVar5 < 0x44)) {
LAB_100092a0:
          iVar4 = _TextSelected(param_1);
          if (iVar4 != 0) {
            .glue::DialogCopy(param_1);
            .glue::TEToScrap();
          }
        }
      }
    }
  }
  else if (uVar5 == 0x76) {
LAB_100092c8:
    iVar4 = _CanPaste(1,0x54455854);
    if (iVar4 != 0) {
      .glue::TEFromScrap();
      .glue::DialogPaste(param_1);
    }
  }
  else if (uVar5 < 0x76) {
    if (uVar5 != 0x62) {
      if (uVar5 < 0x62) {
        if (0x60 < uVar5) goto LAB_100092fc;
      }
      else if (uVar5 < 100) goto LAB_100092a0;
    }
  }
  else if (uVar5 == 0x78) goto LAB_10009278;
  uVar7 = 1;
LAB_10009350:
  if ((bVar2) &&
     (.glue::GetDialogItem(param_1,*param_3,local_30,&local_2c,auStack_28), local_30[0] == 4)) {
    iVar4 = .glue::TickCount();
    .glue::HiliteControl(local_2c,1);
    do {
      uVar5 = .glue::TickCount();
    } while (uVar5 < iVar4 + 7U);
  }
  return uVar7;
}


// ==== .CheckUserItems @ 100093f0 ====

undefined8 .debug::_CheckUserItems(void)

{
  return 0;
}


// ==== .DoDialogUpdate @ 10009420 ====

void .debug::_DoDialogUpdate(undefined8 param_1)

{
  undefined8 uVar1;
  undefined4 local_20 [8];
  
  .glue::GetPort(local_20);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  _FrameDefault(param_1,1,1);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_20[0]);
  return;
}


// ==== .DoDialogActivate @ 10009500 ====

void .debug::_DoDialogActivate(void)

{
  .glue::GetDialogPort();
  .glue::SetPort();
  return;
}


// ==== .OpenThisDialog @ 10009550 ====

longlong .debug::_OpenThisDialog(void)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  int local_4c;
  undefined1 auStack_20 [32];
  
  .glue::GetPort(auStack_20);
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  lVar1 = .glue::GetNewDialog(3000,0,0xffffffffffffffff);
  if (lVar1 == 0) {
    .glue::SysBeep(1);
    lVar1 = 0;
  }
  else {
    uVar2 = .glue::GetDialogWindow();
    _CenterWindow(uVar2,0);
    .glue::GetDialogPort(lVar1);
    .glue::SetPort();
    puVar3 = (undefined4 *).glue::GetString(0xffffffffffffc120);
    if (puVar3 != (undefined4 *)0x0) {
      uVar2 = .glue::HGetState();
      .glue::HLock(puVar3);
      _PutDlgString(lVar1,4,*puVar3,1);
      .glue::HSetState(puVar3,uVar2);
    }
    puVar3 = (undefined4 *).glue::GetString(0xffffffffffffbfe3);
    if (puVar3 != (undefined4 *)0x0) {
      uVar2 = .glue::HGetState();
      .glue::HLock(puVar3);
      _PutDlgString(lVar1,6,*puVar3,1);
      .glue::HSetState(puVar3,uVar2);
    }
    _PutDlgString(lVar1,8,local_4c + -0x3624,1);
    .glue::GetDialogWindow(lVar1);
    .glue::ShowWindow();
  }
  return lVar1;
}


// ==== .CloseThisDialog @ 100096f0 ====

void .debug::_CloseThisDialog(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposeDialog();
  }
  return;
}


// ==== .DoDialogItem @ 10009740 ====

undefined2 .debug::_DoDialogItem(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  undefined2 uVar2;
  short sVar3;
  short local_20 [2];
  undefined1 auStack_1c [4];
  undefined1 auStack_18 [24];
  
  uVar2 = 1;
  bVar1 = false;
  sVar3 = (short)param_2;
  if ((sVar3 < 1) || (8 < sVar3)) {
    uVar2 = 1;
  }
  else {
    .glue::GetDialogItem(param_1,param_2,local_20,auStack_1c,auStack_18);
    if (((local_20[0] != 0x10) && (local_20[0] < 0x10)) && (local_20[0] == 4)) {
      if (sVar3 == 2) {
        uVar2 = 0;
      }
      else if ((sVar3 < 2) && (0 < sVar3)) {
        uVar2 = 0;
        bVar1 = true;
      }
    }
    if (bVar1) {
      uVar2 = _AnyBadValues(param_1);
    }
  }
  return uVar2;
}


// ==== .AnyBadValues @ 10009870 ====

undefined8 .debug::_AnyBadValues(undefined8 param_1)

{
  undefined1 auStack_110 [272];
  
  _GetDlgString(param_1,4,auStack_110);
  _GetDlgString(param_1,6,auStack_110);
  _GetDlgString(param_1,8,auStack_110);
  return 0;
}


// ==== .CenterWindow @ 100098f0 ====

void .debug::_CenterWindow(undefined8 param_1,short param_2)

{
  longlong lVar1;
  short local_40;
  short local_3e;
  short local_38;
  short sStack_36;
  short sStack_34;
  short sStack_32;
  short local_30;
  short local_2e;
  short local_2c;
  short local_2a;
  undefined1 auStack_28 [40];
  
  .glue::GetQDGlobalsScreenBits(auStack_28);
  .glue::GetWindowPort(param_1);
  .glue::SetPort();
  .glue::GetWindowPortBounds(param_1,&local_30);
  local_3e = local_2e;
  local_40 = local_30;
  .glue::LocalToGlobal(&local_40);
  sStack_36 = auStack_28._8_2_;
  sStack_32 = auStack_28._12_2_;
  lVar1 = ((longlong)sStack_32 - (longlong)sStack_36) - ((longlong)local_2a - (longlong)local_2e);
  if (0 < lVar1) {
    local_3e = sStack_36 + (short)((int)lVar1 >> 1);
  }
  local_38 = auStack_28._6_2_;
  sStack_34 = auStack_28._10_2_;
  lVar1 = ((longlong)sStack_34 - (longlong)local_38) - ((longlong)local_2c - (longlong)local_30);
  if (0 < lVar1) {
    local_40 = local_38 + (short)((int)lVar1 >> 1);
  }
  if (param_2 == 0) {
    param_2 = local_40;
  }
  .glue::MoveWindow(param_1,local_3e,param_2,0);
  return;
}


// ==== .PutDlgString @ 10009a20 ====

void .debug::_PutDlgString
               (undefined8 param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  .glue::SetDialogItemText(local_1c,param_3);
  if (((int)param_4 != 0) && (local_20[0] == 0x10)) {
    .glue::SelectDialogItemText
              (param_1,param_2,
               ~((short)((ushort)((uint)-(int)param_4 >> 0x10) |
                        (ushort)((ulonglong)param_4 >> 0x10)) >> 0xf) & 0x7fff,0x7fff);
  }
  uVar1 = .glue::GetDialogWindow(param_1);
  .glue::InvalWindowRect(uVar1,auStack_18);
  return;
}


// ==== .GetDlgString @ 10009b10 ====

ulonglong .debug::_GetDlgString(undefined8 param_1,undefined2 param_2,byte *param_3)

{
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  if (local_20[0] == 0x10) {
    .glue::GetDialogItemText(local_1c,param_3);
  }
  else {
    *param_3 = 0;
  }
  return (-(ulonglong)*param_3 & 0xffffffff) >> 0x1f;
}


// ==== .TextSelected @ 10009bb0 ====

undefined2 .debug::_TextSelected(undefined8 param_1)

{
  int iVar1;
  int *piVar2;
  undefined2 uVar3;
  
  uVar3 = 0;
  piVar2 = (int *).glue::GetDialogTextEditHandle();
  iVar1 = *piVar2;
  if ((iVar1 != 0) && (*(short *)(iVar1 + 0x20) != *(short *)(iVar1 + 0x22))) {
    uVar3 = .glue::GetDialogKeyboardFocusItem(param_1);
  }
  return uVar3;
}


// ==== .DoCustomControlsDialog__FPUc @ 10009c40 ====

bool .debug::_DoCustomControlsDialog__FPUc(void)

{
  ulonglong uVar1;
  short sVar2;
  bool bVar3;
  ulonglong uVar4;
  int local_4c;
  short local_20 [2];
  undefined4 local_1c;
  undefined1 local_18 [24];
  
  uVar4 = 0;
  sVar2 = 1;
  bVar3 = false;
  _UseArrowCursor();
  .glue::GetPort(&local_1c);
  uVar1 = .glue::NewModalFilterUPP(*(undefined4 *)(local_4c + -0x732c));
  if ((uVar1 != 0) &&
     (uVar4 = _OpenCustomControlsDialog__FP24CustomControlsDialogData(local_18), uVar4 != 0)) {
    while (sVar2 != 0) {
      .glue::ModalDialog(uVar1,local_20);
      sVar2 = _DoDialogItem__FP15OpaqueDialogPtrs(uVar4,local_20[0]);
    }
    bVar3 = local_20[0] == 1;
  }
  if ((uVar4 & 0xffffffff) != 0) {
    _CloseThisDialog__FP15OpaqueDialogPtr(uVar4);
  }
  if ((uVar1 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar1);
  }
  .glue::SetPort(local_1c);
  return bVar3;
}


// ==== .GestaltAvailable__Fv @ 10009d70 ====

undefined8 .debug::_GestaltAvailable__Fv(void)

{
  return 1;
}


// ==== .GetKeyNamesID__Fv @ 10009da0 ====

undefined8 .debug::_GetKeyNamesID__Fv(void)

{
  short sVar1;
  undefined8 uVar2;
  int local_20 [8];
  
  uVar2 = 13000;
  if ((PTR_PTR_100aa97c != (undefined *)0x0) &&
     (sVar1 = .glue::Gestalt(0x6b626420,local_20), sVar1 == 0)) {
    if (local_20[0] == 5) {
      uVar2 = 0x32c9;
    }
    else if (local_20[0] < 5) {
      if (local_20[0] < 4) {
        if (0 < local_20[0]) {
          uVar2 = 13000;
        }
      }
      else {
        uVar2 = 0x32ca;
      }
    }
    else if (local_20[0] < 0xe) {
      if (local_20[0] < 0xc) {
        uVar2 = 0x32c9;
      }
      else {
        uVar2 = 0x32cb;
      }
    }
  }
  return uVar2;
}


// ==== .MyCCFilter @ 10009e80 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyCCFilter(undefined8 param_1,ushort *param_2,short *param_3)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  undefined **ppuVar4;
  int iVar7;
  undefined8 uVar5;
  int iVar8;
  undefined8 uVar6;
  undefined8 uVar9;
  undefined **local_4c;
  
  ppuVar4 = &_toc;
  uVar9 = 0;
  uVar2 = *param_2;
  iVar8 = *(int *)(param_2 + 1);
  if (uVar2 == 6) {
    iVar7 = .glue::GetDialogWindow();
    ppuVar4 = local_4c;
    if (iVar8 == iVar7) {
      _DoDialogUpdate__FP15OpaqueDialogPtr(param_1);
      *param_3 = 0;
      uVar9 = 1;
    }
  }
  else if (uVar2 < 6) {
    if (uVar2 == 3) {
      uVar5 = .glue::GetDialogKeyboardFocusItem();
      ppuVar4 = local_4c;
      if (-1 < (short)uVar5) {
        .glue::SelectDialogItemText(param_1,uVar5,0,0x7fff);
        uVar2 = param_2[7];
        uVar3 = *(uint *)(param_2 + 1);
        uVar9 = _GetKeyNamesID__Fv();
        _SetKeyValue__FP15OpaqueDialogPtrlsss
                  (param_1,(uint)uVar2 * 0x10000 + (uVar3 & 0x7fff),uVar5,0xffffffffffffffff,uVar9);
        *param_3 = (short)uVar5;
        uVar9 = 1;
      }
    }
    else if ((uVar2 < 3) && (uVar2 != 0)) {
      _DAT_100ab4ec = param_2[5];
      uRam100ab4ee = param_2[6];
      .glue::GlobalToLocal();
      local_4c[-0x1bba] = (undefined *)(uint)param_2[7];
      ppuVar4 = local_4c;
      uVar9 = _CheckUserItems__F5PointPs(local_4c[-0x1bb9],param_3);
    }
  }
  else if ((uVar2 == 8) && (iVar7 = .glue::GetDialogWindow(), ppuVar4 = local_4c, iVar8 == iVar7)) {
    _DoDialogActivate__FP15OpaqueDialogPtri(param_1,param_2[7] & 1);
    *param_3 = 0;
  }
  uVar2 = *param_2;
  if ((((uVar2 != 3) && (uVar2 != 4)) && (uVar2 != 5)) &&
     (uVar5 = .glue::GetDialogKeyboardFocusItem(param_1), ppuVar4 = local_4c, -1 < (short)uVar5)) {
    iVar8 = _KeyboardSnapShot();
    bVar1 = *(byte *)(iVar8 + 7);
    iVar7 = 0;
    if ((bVar1 >> 3 & 1) == 0) {
      if ((bVar1 & 1) == 0) {
        if ((bVar1 >> 2 & 1) == 0) {
          if (*(char *)(iVar8 + 6) < '\0') {
            iVar7 = 0x3700;
          }
        }
        else {
          iVar7 = 0x3a00;
        }
      }
      else {
        iVar7 = 0x3800;
      }
    }
    else {
      iVar7 = 0x3b00;
    }
    if (iVar7 != 0) {
      .glue::SelectDialogItemText(param_1,uVar5,0,0x7fff);
      ppuVar4 = local_4c;
      uVar6 = _GetKeyNamesID__Fv();
      _SetKeyValue__FP15OpaqueDialogPtrlsss(param_1,iVar7,uVar5,0xffffffffffffffff,uVar6);
    }
  }
  if (ppuVar4[0x14d4] != (undefined *)0x0) {
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
  }
  return uVar9;
}


// ==== .CheckUserItems__F5PointPs @ 1000a0f0 ====

undefined8 .debug::_CheckUserItems__F5PointPs(void)

{
  return 0;
}


// ==== .DoDialogUpdate__FP15OpaqueDialogPtr @ 1000a130 ====

void .debug::_DoDialogUpdate__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined8 uVar1;
  undefined4 local_20 [8];
  
  .glue::GetPort(local_20);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_20[0]);
  return;
}


// ==== .DoDialogActivate__FP15OpaqueDialogPtri @ 1000a210 ====

void .debug::_DoDialogActivate__FP15OpaqueDialogPtri(void)

{
  .glue::GetDialogPort();
  .glue::SetPort();
  return;
}


// ==== .SetKeyValue__FP15OpaqueDialogPtrlsss @ 1000a280 ====

void .debug::_SetKeyValue__FP15OpaqueDialogPtrlsss
               (undefined8 param_1,int param_2,undefined8 param_3,short param_4,undefined8 param_5)

{
  uint uVar1;
  int *piVar2;
  ushort uVar3;
  int local_14c;
  undefined1 auStack_120 [288];
  
  .glue::GetDialogWindow();
  piVar2 = (int *).glue::GetWRefCon();
  if ((param_4 == -1) && (uVar1 = (int)(short)param_3 - 6, uVar1 < 0x1b)) {
                    /* WARNING: Could not recover jumptable at 0x1000a2e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(local_14c + -0x361c + uVar1 * 4))();
    return;
  }
  if (param_2 == -1) {
    uVar3 = (ushort)*(byte *)(*piVar2 + (int)param_4);
  }
  else {
    uVar3 = (ushort)((uint)param_2 >> 8) & 0xff;
    *(char *)(*piVar2 + (int)param_4) = (char)((uint)param_2 >> 8);
  }
  .glue::GetIndString(auStack_120,param_5,uVar3 + 1);
  _PutDlgString(param_1,param_3,auStack_120,0);
  return;
}


// ==== .OpenCustomControlsDialog__FP24CustomControlsDialogData @ 1000a420 ====

longlong .debug::_OpenCustomControlsDialog__FP24CustomControlsDialogData(undefined8 param_1)

{
  longlong lVar1;
  undefined8 uVar2;
  int local_4c;
  undefined1 auStack_20 [32];
  
  .glue::GetPort(auStack_20);
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  lVar1 = .glue::GetNewDialog(4000,0,0xffffffffffffffff);
  if (lVar1 == 0) {
    .glue::SysBeep(1);
    lVar1 = 0;
  }
  else {
    .glue::GetDialogPort();
    .glue::SetPort();
    uVar2 = .glue::GetDialogWindow(lVar1);
    .glue::SetWRefCon(uVar2,param_1);
    uVar2 = _GetKeyNamesID__Fv();
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,6,0,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,7,1,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,8,2,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,9,3,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,10,4,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0xb,5,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0xc,6,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0xd,7,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0xe,8,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0xf,9,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x14,10,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x15,0xb,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x16,0xc,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x1e,0xd,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x1a,0xe,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x1c,0xf,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x18,0x10,uVar2);
    _SetKeyValue__FP15OpaqueDialogPtrlsss(lVar1,0xffffffffffffffff,0x20,0x11,uVar2);
    .glue::GetDialogWindow(lVar1);
    .glue::ShowWindow();
  }
  return lVar1;
}


// ==== .CloseThisDialog__FP15OpaqueDialogPtr @ 1000a6e0 ====

void .debug::_CloseThisDialog__FP15OpaqueDialogPtr(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposeDialog();
  }
  return;
}


// ==== .DoDialogItem__FP15OpaqueDialogPtrs @ 1000a750 ====

undefined2 .debug::_DoDialogItem__FP15OpaqueDialogPtrs(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  undefined2 uVar2;
  short sVar3;
  short local_20 [2];
  undefined1 auStack_1c [4];
  undefined1 auStack_18 [24];
  
  uVar2 = 1;
  bVar1 = false;
  sVar3 = (short)param_2;
  if ((sVar3 < 1) || (0x21 < sVar3)) {
    uVar2 = 1;
  }
  else {
    .glue::GetDialogItem(param_1,param_2,local_20,auStack_1c,auStack_18);
    if (((local_20[0] != 0x10) && (local_20[0] < 0x10)) && (local_20[0] == 4)) {
      if (sVar3 == 2) {
        uVar2 = 0;
      }
      else if ((sVar3 < 2) && (0 < sVar3)) {
        uVar2 = 0;
        bVar1 = true;
      }
    }
    if (bVar1) {
      uVar2 = _AnyBadValues__FP15OpaqueDialogPtr(param_1);
    }
  }
  return uVar2;
}


// ==== .AnyBadValues__FP15OpaqueDialogPtr @ 1000a890 ====

undefined8 .debug::_AnyBadValues__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined1 auStack_110 [272];
  
  _GetDlgString(param_1,6,auStack_110);
  _GetDlgString(param_1,7,auStack_110);
  _GetDlgString(param_1,8,auStack_110);
  _GetDlgString(param_1,9,auStack_110);
  _GetDlgString(param_1,10,auStack_110);
  _GetDlgString(param_1,0xb,auStack_110);
  _GetDlgString(param_1,0xc,auStack_110);
  _GetDlgString(param_1,0xd,auStack_110);
  _GetDlgString(param_1,0xe,auStack_110);
  _GetDlgString(param_1,0xf,auStack_110);
  _GetDlgString(param_1,0x14,auStack_110);
  _GetDlgString(param_1,0x15,auStack_110);
  _GetDlgString(param_1,0x16,auStack_110);
  _GetDlgString(param_1,0x18,auStack_110);
  _GetDlgString(param_1,0x1a,auStack_110);
  _GetDlgString(param_1,0x1c,auStack_110);
  _GetDlgString(param_1,0x1e,auStack_110);
  _GetDlgString(param_1,0x20,auStack_110);
  return 0;
}


// ==== .verser @ 1000dbe0 ====

/* WARNING: Restarted to delay deadcode elimination for space: stack */

longlong .debug::_verser(char *param_1,int param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  char *pcVar7;
  undefined1 *puVar8;
  int iVar9;
  byte *pbVar10;
  byte *pbVar11;
  undefined1 *puVar12;
  int iVar13;
  uint uVar14;
  ulonglong uVar15;
  longlong lVar16;
  byte local_a0 [8];
  byte local_98 [8];
  undefined8 local_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined1 local_70 [31];
  undefined1 local_51;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined1 local_30;
  
  uVar15 = 0;
  local_90 = *(undefined8 *)PTR_DAT_100ab0c4;
  local_88 = *(undefined8 *)PTR_DAT_100ab0c0;
  local_80 = *(undefined8 *)PTR_DAT_100ab0c8;
  local_78 = *(undefined8 *)(PTR_DAT_100ab0c8 + 8);
  local_50 = *(undefined4 *)PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc;
  local_4c = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 4);
  local_48 = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 8);
  local_44 = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 0xc);
  local_40 = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 0x10);
  local_3c = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 0x14);
  local_38 = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 0x18);
  local_34 = *(undefined4 *)(PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc + 0x1c);
  local_30 = PTR_s_23456789ABCDEFGHJKLMNPQRSTUVWXYZ_100a32cf_1_100ab0bc[0x20];
  iVar6 = FUN_100a06e0(param_2);
  if (iVar6 == 8) {
    for (; *param_1 != '\0'; param_1 = param_1 + 1) {
      uVar15 = (longlong)*param_1 + uVar15 * 0xd;
    }
    lVar16 = 2;
    puVar8 = (undefined1 *)((int)&local_34 + 3);
    puVar12 = &local_51;
    do {
      uVar1 = puVar8[-1];
      *puVar12 = *puVar8;
      uVar2 = puVar8[-2];
      puVar12[-1] = uVar1;
      uVar1 = puVar8[-3];
      puVar12[-2] = uVar2;
      uVar2 = puVar8[-4];
      puVar12[-3] = uVar1;
      uVar1 = puVar8[-5];
      puVar12[-4] = uVar2;
      uVar2 = puVar8[-6];
      puVar12[-5] = uVar1;
      uVar1 = puVar8[-7];
      puVar12[-6] = uVar2;
      uVar2 = puVar8[-8];
      puVar12[-7] = uVar1;
      uVar1 = puVar8[-9];
      puVar12[-8] = uVar2;
      uVar2 = puVar8[-10];
      puVar12[-9] = uVar1;
      uVar1 = puVar8[-0xb];
      puVar12[-10] = uVar2;
      uVar2 = puVar8[-0xc];
      puVar12[-0xb] = uVar1;
      uVar1 = puVar8[-0xd];
      puVar12[-0xc] = uVar2;
      uVar2 = puVar8[-0xe];
      puVar12[-0xd] = uVar1;
      uVar1 = puVar8[-0xf];
      puVar8 = puVar8 + -0x10;
      puVar12[-0xe] = uVar2;
      puVar12[-0xf] = uVar1;
      puVar12 = puVar12 + -0x10;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
    lVar16 = 4;
    puVar12 = local_70;
    do {
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = *puVar12;
      *puVar12 = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[1];
      puVar12[1] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[2];
      puVar12[2] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[3];
      puVar12[3] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[4];
      puVar12[4] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[5];
      puVar12[5] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[6];
      puVar12[6] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      uVar5 = (uint)((uVar15 & 0xffffffff) >> 4) & 0x1f;
      uVar1 = local_70[uVar5];
      local_70[uVar5] = puVar12[7];
      puVar12[7] = uVar1;
      uVar15 = uVar15 * 0x2f + 0x5aa5d;
      puVar12 = puVar12 + 8;
      lVar16 = lVar16 + -1;
    } while (lVar16 != 0);
    puVar12 = (undefined1 *)(param_2 + 7);
    uVar5 = 0;
    uVar14 = 0;
    iVar6 = 4;
    lVar16 = 7;
    do {
      pcVar7 = (char *)FUN_100a07e0(local_70,*puVar12);
      if ((pcVar7 == (char *)0x0) || (*pcVar7 == '\0')) {
        return -1;
      }
      uVar14 = uVar14 | (int)pcVar7 - (int)local_70 << (uVar5 & 0x3f);
      uVar4 = uVar5 + 5;
      if (7 < (int)(uVar5 + 5)) {
        local_a0[iVar6] =
             (char)(((ulonglong)uVar14 & 0xff) * 0x1000000 - (ulonglong)(uVar14 >> 0x1f) >> 0x18) -
             (char)((int)uVar14 >> 0x1f);
        uVar14 = ((int)uVar14 >> 8) + (uint)((int)uVar14 < 0 && (uVar14 & 0xff) != 0);
        iVar6 = iVar6 + -1;
        uVar4 = uVar5 - 3;
      }
      uVar5 = uVar4;
      lVar16 = lVar16 + -1;
      puVar12 = puVar12 + -1;
    } while (-1 < lVar16);
    iVar6 = 0;
    do {
      iVar9 = 0;
      pbVar11 = local_a0;
      do {
        uVar5 = (uint)*pbVar11;
        lVar16 = 4;
        pbVar10 = (byte *)&local_88;
        pcVar7 = (char *)&local_90;
        do {
          if ((uVar5 & 1) != 0) {
            iVar13 = iVar9 + *pcVar7;
            iVar3 = iVar13 / 5 + (iVar13 >> 0x1f);
            iVar13 = iVar13 + (iVar3 - (iVar3 >> 0x1f)) * -5;
            local_98[iVar13] = local_98[iVar13] | *pbVar10;
          }
          if (((int)uVar5 >> 1 & 1U) != 0) {
            iVar13 = iVar9 + pcVar7[1];
            iVar3 = iVar13 / 5 + (iVar13 >> 0x1f);
            iVar13 = iVar13 + (iVar3 - (iVar3 >> 0x1f)) * -5;
            local_98[iVar13] = local_98[iVar13] | pbVar10[1];
          }
          uVar5 = (int)uVar5 >> 2;
          pbVar10 = pbVar10 + 2;
          pcVar7 = pcVar7 + 2;
          lVar16 = lVar16 + -1;
        } while (lVar16 != 0);
        iVar9 = iVar9 + 1;
        pbVar11 = pbVar11 + 1;
      } while (iVar9 < 5);
      iVar6 = iVar6 + 1;
      uVar15 = (ulonglong)local_80._0_1_ + ((longlong)(char)local_80._0_1_ & 0xfffffffU) * 0x10;
    } while (iVar6 < 5);
    if ((((byte)(local_80._0_1_ * '\x11') == '\0') && ((byte)(local_80._0_1_ * '\x11') == '\0')) &&
       ((uVar15 & 0xff) >> 4 == 0)) {
      return ((ulonglong)local_80._0_1_ + ((longlong)(char)local_80._0_1_ & 0xfffffffU) * 0x10 &
             0xff) + (uVar15 & 0xff) * 0x10000 +
                     ((ulonglong)local_80._0_1_ +
                      ((longlong)(char)local_80._0_1_ & 0xfffffffU) * 0x10 & 0xff) * 0x100;
    }
  }
  return -1;
}


// ==== .VerifySerialNumber @ 1000e1f0 ====

ulonglong .debug::_VerifySerialNumber(byte *param_1)

{
  undefined2 uVar2;
  ulonglong uVar1;
  short sVar3;
  undefined4 local_230;
  undefined2 local_22c;
  undefined2 local_22a;
  undefined1 auStack_218 [256];
  undefined1 auStack_118 [280];
  
  .glue::GetDateTime(&local_230);
  .glue::SecondsToDate(local_230,&local_22c);
  .glue::NumToString(local_22a,auStack_218);
  .glue::NumToString(local_22c,auStack_118);
  _p2cstr(auStack_218);
  _p2cstr(auStack_118);
  FUN_100a0770(auStack_218,auStack_118);
  for (sVar3 = 1; sVar3 <= (short)(ushort)*param_1; sVar3 = sVar3 + 1) {
    param_1[sVar3] = param_1[sVar3] ^ 0x53;
  }
  _p2cstr(param_1);
  uVar2 = FUN_100a06e0(param_1);
  .glue::UppercaseText(param_1,uVar2,0xffffffffffffffff);
  uVar1 = _verser(s_GRIDZ15_100af014,param_1);
  if (((int)uVar1 == -1) && (uVar1 = _verser(s_GRIDZ10_100af01c,param_1), (int)uVar1 != -1)) {
    uVar1 = uVar1 | 0x40000000;
  }
  if (((int)uVar1 == -1) && (uVar1 = _verser(s_GRIDZ10_NET_100af024,param_1), (int)uVar1 != -1)) {
    uVar1 = uVar1 | 0x40000000;
  }
  _c2pstr(param_1);
  for (sVar3 = 1; sVar3 <= (short)(ushort)*param_1; sVar3 = sVar3 + 1) {
    param_1[sVar3] = param_1[sVar3] ^ 0x53;
  }
  return uVar1;
}


// ==== .__ct__5LFileFv @ 1000e3b0 ====

void .debug::___ct__5LFileFv(undefined4 *param_1)

{
  *param_1 = &DAT_100af030;
  *(undefined2 *)(param_1 + 1) = 0;
  *(undefined4 *)((int)param_1 + 6) = 0;
  *(undefined1 *)((int)param_1 + 10) = 0;
  *(undefined2 *)((int)param_1 + 0x4a) = 0xffff;
  *(undefined2 *)(param_1 + 0x13) = 0xffff;
  return;
}


// ==== .__dt__5LFileFv @ 1000e400 ====

undefined4 * .debug::___dt__5LFileFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100af030;
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200();
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200(param_1);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetSpecifier__5LFileFR6FSSpec @ 1000e4a0 ====

void .debug::_SetSpecifier__5LFileFR6FSSpec(int param_1,undefined2 *param_2)

{
  undefined8 uVar1;
  
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
  FUN_100a3200();
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(param_1);
  *(undefined2 *)(param_1 + 4) = *param_2;
  *(undefined4 *)(param_1 + 6) = *(undefined4 *)(param_2 + 1);
  uVar1 = *(undefined8 *)(param_2 + 7);
  *(undefined8 *)(param_1 + 10) = *(undefined8 *)(param_2 + 3);
  *(undefined8 *)(param_1 + 0x12) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0xf);
  *(undefined8 *)(param_1 + 0x1a) = *(undefined8 *)(param_2 + 0xb);
  *(undefined8 *)(param_1 + 0x22) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x17);
  *(undefined8 *)(param_1 + 0x2a) = *(undefined8 *)(param_2 + 0x13);
  *(undefined8 *)(param_1 + 0x32) = uVar1;
  uVar1 = *(undefined8 *)(param_2 + 0x1f);
  *(undefined8 *)(param_1 + 0x3a) = *(undefined8 *)(param_2 + 0x1b);
  *(undefined8 *)(param_1 + 0x42) = uVar1;
  return;
}


// ==== .MakeAlias__5LFileFP6FSSpec @ 1000e580 ====

undefined4 .debug::_MakeAlias__5LFileFP6FSSpec(longlong param_1,undefined8 param_2)

{
  undefined4 local_10 [4];
  
  .glue::NewAlias(param_2,param_1 + 4,local_10);
  return local_10[0];
}


// ==== .CreateNewFile__5LFileFUlUls @ 1000e5f0 ====

void .debug::_CreateNewFile__5LFileFUlUls(longlong param_1)

{
  short sVar1;
  uint local_3c;
  undefined1 local_10 [16];
  
  .glue::FSpCreateResFile(param_1 + 4);
  sVar1 = .glue::ResError();
  if (sVar1 != 0) {
    FUN_1009bcd0((ulonglong)local_3c - 0x336c,local_10,0);
  }
  return;
}


// ==== .CreateNewDataFile__5LFileFUlUls @ 1000e680 ====

void .debug::_CreateNewDataFile__5LFileFUlUls(longlong param_1)

{
  short sVar1;
  uint local_3c;
  undefined1 local_10 [16];
  
  sVar1 = .glue::FSpCreate(param_1 + 4);
  if (sVar1 != 0) {
    FUN_1009bcd0((ulonglong)local_3c - 0x336c,local_10,0);
  }
  return;
}


// ==== .OpenDataFork__5LFileFs @ 1000e700 ====

undefined2 .debug::_OpenDataFork__5LFileFs(int param_1,undefined1 param_2)

{
  short sVar1;
  uint local_4c;
  undefined1 local_20 [32];
  
  sVar1 = .glue::FSpOpenDF(param_1 + 4,param_2,param_1 + 0x4a);
  if (sVar1 != 0) {
    *(undefined2 *)(param_1 + 0x4a) = 0xffff;
    FUN_1009bcd0((ulonglong)local_4c - 0x336c,local_20,0);
  }
  return *(undefined2 *)(param_1 + 0x4a);
}


// ==== .CloseDataFork__5LFileFv @ 1000e7a0 ====

void .debug::_CloseDataFork__5LFileFv(int param_1)

{
  short sVar1;
  uint local_4c;
  undefined1 local_20 [32];
  
  if (*(short *)(param_1 + 0x4a) != -1) {
    sVar1 = .glue::FSClose();
    *(undefined2 *)(param_1 + 0x4a) = 0xffff;
    if (sVar1 != 0) {
      FUN_1009bcd0((ulonglong)local_4c - 0x336c,local_20,0);
    }
    .glue::FlushVol(0,*(undefined2 *)(param_1 + 4));
  }
  return;
}


// ==== .ReadDataFork__5LFileFv @ 1000e850 ====

undefined4 * .debug::_ReadDataFork__5LFileFv(int param_1)

{
  short sVar2;
  undefined4 *puVar1;
  undefined4 local_30;
  undefined1 local_2c [4];
  undefined1 local_28 [4];
  undefined1 local_24 [4];
  undefined1 local_20 [32];
  
  sVar2 = .glue::GetEOF(*(undefined2 *)(param_1 + 0x4a),&local_30);
  if (sVar2 != 0) {
    FUN_1009bcd0(&DAT_100af064,local_2c,0);
  }
  puVar1 = (undefined4 *).glue::NewHandle(local_30);
  if (puVar1 == (undefined4 *)0x0) {
    .glue::MemError();
    FUN_1009bcd0(&DAT_100af064,local_28,0);
  }
  sVar2 = .glue::SetFPos(*(undefined2 *)(param_1 + 0x4a),1,0);
  if (sVar2 != 0) {
    FUN_1009bcd0(&DAT_100af064,local_24,0);
  }
  sVar2 = .glue::FSRead(*(undefined2 *)(param_1 + 0x4a),&local_30,*puVar1);
  if (sVar2 != 0) {
    FUN_1009bcd0(&DAT_100af064,local_20,0);
  }
  return puVar1;
}


// ==== .WriteDataFork__5LFileFPCvl @ 1000e9b0 ====

undefined4 .debug::_WriteDataFork__5LFileFPCvl(int param_1,undefined8 param_2,undefined4 param_3)

{
  short sVar1;
  undefined1 local_20 [4];
  undefined1 local_1c [4];
  undefined1 local_18 [24];
  
  sVar1 = .glue::SetFPos(*(undefined2 *)(param_1 + 0x4a),1,0);
  if (sVar1 != 0) {
    FUN_1009bcd0(&DAT_100af064,local_1c,0);
  }
  sVar1 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x4a),local_20,param_2);
  .glue::SetEOF(*(undefined2 *)(param_1 + 0x4a),param_3);
  if (sVar1 != 0) {
    FUN_1009bcd0(&DAT_100af064,local_18,0);
  }
  return param_3;
}


// ==== .OpenResourceFork__5LFileFs @ 1000eab0 ====

undefined2 .debug::_OpenResourceFork__5LFileFs(int param_1,undefined1 param_2)

{
  short sVar1;
  uint local_4c;
  undefined1 local_20 [32];
  
  sVar1 = .glue::FSpOpenResFile(param_1 + 4,param_2);
  *(short *)(param_1 + 0x4c) = sVar1;
  if (sVar1 == -1) {
    sVar1 = .glue::ResError();
    if (sVar1 != 0) {
      FUN_1009bcd0((ulonglong)local_4c - 0x336c,local_20,0);
    }
  }
  return *(undefined2 *)(param_1 + 0x4c);
}


// ==== .CloseResourceFork__5LFileFv @ 1000eb60 ====

void .debug::_CloseResourceFork__5LFileFv(int param_1)

{
  if (*(short *)(param_1 + 0x4c) != -1) {
    .glue::CloseResFile();
    *(undefined2 *)(param_1 + 0x4c) = 0xffff;
    .glue::FlushVol(0,*(undefined2 *)(param_1 + 4));
  }
  return;
}


// ==== .DoAboutDialog @ 1000ebf0 ====

bool .debug::_DoAboutDialog(void)

{
  ulonglong uVar1;
  short sVar2;
  bool bVar3;
  ulonglong uVar4;
  int local_4c;
  short local_20 [2];
  undefined4 local_1c [7];
  
  uVar4 = 0;
  sVar2 = 1;
  bVar3 = false;
  _UseArrowCursor();
  .glue::GetPort(local_1c);
  uVar1 = .glue::NewModalFilterUPP(*(undefined4 *)(local_4c + -0x72fc));
  if ((uVar1 != 0) && (uVar4 = _OpenThisDialog__Fv(), uVar4 != 0)) {
    while (sVar2 != 0) {
      .glue::ModalDialog(uVar1,local_20);
      sVar2 = _DoDialogItem__FP15OpaqueDialogPtrs(uVar4,local_20[0]);
    }
    bVar3 = local_20[0] == 1;
  }
  if ((uVar4 & 0xffffffff) != 0) {
    _CloseThisDialog__FP15OpaqueDialogPtr(uVar4);
  }
  if ((uVar1 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar1);
  }
  .glue::SetPort(local_1c[0]);
  return bVar3;
}


// ==== .MyFilter @ 1000ed10 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyFilter(undefined8 param_1,ushort *param_2,undefined2 *param_3)

{
  ushort uVar1;
  bool bVar2;
  undefined **ppuVar3;
  undefined **ppuVar4;
  uint uVar5;
  short sVar8;
  int iVar6;
  uint uVar7;
  undefined8 uVar9;
  undefined **local_5c;
  short local_30 [2];
  undefined4 local_2c;
  undefined1 auStack_28 [40];
  
  ppuVar3 = &_toc;
  ppuVar4 = &_toc;
  uVar9 = 0;
  bVar2 = false;
  uVar1 = *param_2;
  uVar7 = *(uint *)(param_2 + 1);
  if (uVar1 == 6) {
    uVar5 = .glue::GetDialogWindow();
    ppuVar4 = local_5c;
    if (uVar7 == uVar5) {
      _DoDialogUpdate__FP15OpaqueDialogPtr(param_1);
      *param_3 = 0;
      uVar9 = 1;
    }
  }
  else if (uVar1 < 6) {
    if (uVar1 == 3) {
      uVar7 = uVar7 & 0xff;
      if ((uVar7 == 0xd) || (uVar7 == 3)) {
        *param_3 = 1;
        uVar9 = 1;
        bVar2 = true;
      }
      else if ((param_2[7] & 0x100) != 0) {
        ppuVar4 = &_toc;
        switch(uVar7) {
        case 0x41:
        case 0x61:
          sVar8 = .glue::GetDialogKeyboardFocusItem(param_1);
          if (-1 < sVar8) {
            uVar9 = .glue::GetDialogKeyboardFocusItem(param_1);
            .glue::SelectDialogItemText(param_1,uVar9,0,0x7fff);
          }
          *param_3 = 0;
          ppuVar4 = local_5c;
          break;
        case 0x43:
        case 99:
          sVar8 = _TextSelected(param_1);
          ppuVar4 = ppuVar3;
          if (sVar8 != 0) {
            .glue::DialogCopy(param_1);
            .glue::TEToScrap();
            ppuVar4 = local_5c;
          }
          break;
        case 0x56:
        case 0x76:
          iVar6 = _CanPaste(1,0x54455854);
          ppuVar4 = ppuVar3;
          if (iVar6 != 0) {
            .glue::TEFromScrap();
            .glue::DialogPaste(param_1);
            ppuVar4 = local_5c;
          }
          break;
        case 0x58:
        case 0x78:
          sVar8 = _TextSelected(param_1);
          ppuVar4 = ppuVar3;
          if (sVar8 != 0) {
            .glue::DialogCut(param_1);
            .glue::TEToScrap();
            ppuVar4 = local_5c;
          }
        }
        uVar9 = 1;
      }
    }
    else if ((uVar1 < 3) && (uVar1 != 0)) {
      _DAT_100ab4f4 = param_2[5];
      uRam100ab4f6 = param_2[6];
      .glue::GlobalToLocal();
      local_5c[-0x1bb8] = (undefined *)(uint)param_2[7];
      ppuVar4 = local_5c;
      uVar9 = _CheckUserItems__F5PointPs(local_5c[-0x1bb7],param_3);
    }
  }
  else if ((uVar1 == 8) && (uVar5 = .glue::GetDialogWindow(), ppuVar4 = local_5c, uVar7 == uVar5)) {
    _DoDialogActivate__FP15OpaqueDialogPtri(param_1,param_2[7] & 1);
    *param_3 = 0;
  }
  if ((bVar2) &&
     (.glue::GetDialogItem(param_1,*param_3,local_30,&local_2c,auStack_28), ppuVar4 = local_5c,
     local_30[0] == 4)) {
    iVar6 = .glue::TickCount();
    .glue::HiliteControl(local_2c,1);
    do {
      uVar7 = .glue::TickCount();
    } while (uVar7 < iVar6 + 7U);
  }
  if (ppuVar4[0x14d4] != (undefined *)0x0) {
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
  }
  return uVar9;
}


// ==== .CheckUserItems__F5PointPs @ 1000efd0 ====

undefined8 .debug::_CheckUserItems__F5PointPs(void)

{
  return 0;
}


// ==== .DoDialogUpdate__FP15OpaqueDialogPtr @ 1000f010 ====

void .debug::_DoDialogUpdate__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined8 uVar1;
  undefined4 local_20 [8];
  
  .glue::GetPort(local_20);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  _FrameDefault(param_1,1,1);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_20[0]);
  return;
}


// ==== .DoDialogActivate__FP15OpaqueDialogPtri @ 1000f100 ====

void .debug::_DoDialogActivate__FP15OpaqueDialogPtri(void)

{
  .glue::GetDialogPort();
  .glue::SetPort();
  return;
}


// ==== .OpenThisDialog__Fv @ 1000f170 ====

longlong .debug::_OpenThisDialog__Fv(void)

{
  longlong lVar1;
  int local_4c;
  undefined1 auStack_20 [32];
  
  .glue::GetPort(auStack_20);
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  lVar1 = .glue::GetNewDialog(0x7d2,0,0xffffffffffffffff);
  if (lVar1 == 0) {
    .glue::SysBeep(1);
    lVar1 = 0;
  }
  else {
    .glue::GetDialogPort();
    .glue::SetPort();
    .glue::GetDialogWindow(lVar1);
    .glue::ShowWindow();
  }
  return lVar1;
}


// ==== .CloseThisDialog__FP15OpaqueDialogPtr @ 1000f230 ====

void .debug::_CloseThisDialog__FP15OpaqueDialogPtr(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposeDialog();
  }
  return;
}


// ==== .DoDialogItem__FP15OpaqueDialogPtrs @ 1000f2a0 ====

undefined2 .debug::_DoDialogItem__FP15OpaqueDialogPtrs(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  undefined2 uVar2;
  short sVar3;
  short local_20 [2];
  undefined1 auStack_1c [4];
  undefined1 auStack_18 [24];
  
  uVar2 = 1;
  bVar1 = false;
  sVar3 = (short)param_2;
  if ((sVar3 < 1) || (9 < sVar3)) {
    uVar2 = 1;
  }
  else {
    .glue::GetDialogItem(param_1,param_2,local_20,auStack_1c,auStack_18);
    if ((((local_20[0] != 0x10) && (local_20[0] < 0x10)) && (local_20[0] == 4)) && (sVar3 == 1)) {
      uVar2 = 0;
      bVar1 = true;
    }
    if (bVar1) {
      uVar2 = _AnyBadValues__FP15OpaqueDialogPtr(param_1);
    }
  }
  return uVar2;
}


// ==== .AnyBadValues__FP15OpaqueDialogPtr @ 1000f3d0 ====

undefined8 .debug::_AnyBadValues__FP15OpaqueDialogPtr(void)

{
  return 0;
}


// ==== .TextSelected @ 1000f410 ====

undefined8 .debug::_TextSelected(undefined8 param_1)

{
  int iVar1;
  int *piVar2;
  undefined8 uVar3;
  
  uVar3 = 0;
  piVar2 = (int *).glue::GetDialogTextEditHandle();
  iVar1 = *piVar2;
  if ((iVar1 != 0) && (*(short *)(iVar1 + 0x20) != *(short *)(iVar1 + 0x22))) {
    uVar3 = .glue::GetDialogKeyboardFocusItem(param_1);
  }
  return uVar3;
}


// ==== .PutDlgString @ 1000f4a0 ====

void .debug::_PutDlgString(undefined8 param_1,undefined8 param_2,undefined8 param_3,short param_4)

{
  undefined8 uVar1;
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  .glue::SetDialogItemText(local_1c,param_3);
  if (local_20[0] == 0x10) {
    .glue::SelectDialogItemText
              (param_1,param_2,
               ~((short)((ushort)((uint)-(int)param_4 >> 0x10) | param_4 >> 0xf) >> 0xf) & 0x7fff,
               0x7fff);
  }
  uVar1 = .glue::GetDialogWindow(param_1);
  .glue::InvalWindowRect(uVar1,auStack_18);
  return;
}


// ==== .PutDlgChkRadio @ 1000f590 ====

void .debug::_PutDlgChkRadio(undefined8 param_1,undefined8 param_2,short param_3)

{
  undefined1 auStack_20 [4];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,auStack_20,&local_1c,auStack_18);
  .glue::SetControlValue
            (local_1c,(short)(((-(longlong)param_3 | (longlong)param_3) & 0xffffffffU) >> 0x1f));
  return;
}


// ==== .GetDlgChkRadio @ 1000f610 ====

undefined2 .debug::_GetDlgChkRadio(undefined8 param_1,undefined8 param_2)

{
  short sVar1;
  undefined1 auStack_10 [4];
  undefined4 local_c;
  undefined1 auStack_8 [8];
  
  .glue::GetDialogItem(param_1,param_2,auStack_10,&local_c,auStack_8);
  sVar1 = .glue::GetControlValue(local_c);
  return (short)(((-(longlong)sVar1 | (longlong)sVar1) & 0xffffffffU) >> 0x1f);
}


// ==== .GetDlgString @ 1000f690 ====

ulonglong .debug::_GetDlgString(undefined8 param_1,undefined8 param_2,byte *param_3)

{
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  if (local_20[0] == 0x10) {
    .glue::GetDialogItemText(local_1c,param_3);
  }
  else {
    *param_3 = 0;
  }
  return (-(ulonglong)*param_3 & 0xffffffff) >> 0x1f;
}


// ==== .FrameDefault @ 1000f730 ====

void .debug::_FrameDefault(void)

{
  return;
}


// ==== .SetUpMenus @ 1000f760 ====

void .debug::_SetUpMenus(void)

{
  int iVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined2 uVar4;
  char cVar7;
  short sVar5;
  ushort uVar6;
  int local_3c;
  
  uVar2 = .glue::GetMenu(0x80);
  *(int *)(local_3c + -0x6ec0) = (int)uVar2;
  .glue::InsertMenu(uVar2,0);
  .glue::AppendResMenu(*(undefined4 *)(local_3c + -0x6ec0),0x44525652);
  uVar2 = .glue::GetMenu(0x81);
  *(int *)(local_3c + -0x6ec4) = (int)uVar2;
  .glue::InsertMenu(uVar2,0);
  uVar2 = .glue::GetMenu(0x82);
  *(int *)(local_3c + -0x6ec8) = (int)uVar2;
  .glue::InsertMenu(uVar2,0);
  uVar3 = .glue::GetMenu(0x83);
  *(int *)(local_3c + -0x6ecc) = (int)uVar3;
  if (((uVar3 & 0xffffffff) != 0) && (.glue::InsertMenu(uVar3,0), *(int *)(local_3c + 0x5350) != 0))
  {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
    uVar4 = FUN_100a3200();
    *(undefined2 *)(local_3c + -0x6ed8) = uVar4;
    .glue::SetItemMark(*(undefined4 *)(local_3c + -0x6ecc),uVar4,0x12);
    if (DAT_100b76b8 != 0) {
      iVar1 = local_3c;
      cVar7 = _GetInterlaceMode__8GDCPrefsFv();
      if (cVar7 != '\0') {
        .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ecc),7,0xd7);
        iVar1 = local_3c;
      }
      cVar7 = _GetExtraCameraMode__8GDCPrefsFv(DAT_100b76b8);
      if (cVar7 != '\0') {
        .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ecc),10,0xd7);
        iVar1 = local_3c;
      }
      cVar7 = _GetExtraInterlaceMode__8GDCPrefsFv(DAT_100b76b8);
      if (cVar7 != '\0') {
        .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ecc),0xb,0xd7);
        iVar1 = local_3c;
      }
      cVar7 = _GetTilePixelDoublingMode__8GDCPrefsFv(DAT_100b76b8);
      if (cVar7 != '\0') {
        .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ecc),8,0xd7);
        iVar1 = local_3c;
      }
      cVar7 = _GetScaledResMode__8GDCPrefsFv(DAT_100b76b8);
      if (cVar7 != '\0') {
        .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ecc),0xd,0xd7);
        iVar1 = local_3c;
      }
      sVar5 = _GetMemoryMode__8GDCPrefsFv(DAT_100b76b8);
      if (sVar5 != 1) {
        .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ecc),0xe,0xd7);
      }
    }
  }
  uVar3 = .glue::GetMenu(0x84);
  *(int *)(local_3c + -0x6ed0) = (int)uVar3;
  if ((uVar3 & 0xffffffff) != 0) {
    .glue::InsertMenu(uVar3,0);
    iVar1 = local_3c;
    cVar7 = _GetSoundMode__8GDCPrefsFv(DAT_100b76b8);
    if (cVar7 != '\0') {
      .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ed0),1,0xd7);
      iVar1 = local_3c;
    }
    cVar7 = _GetMusicMode__8GDCPrefsFv(DAT_100b76b8);
    if (cVar7 == '\x02') {
      .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ed0),4,0x12);
      iVar1 = local_3c;
    }
    else if ((cVar7 < '\x02') && ('\0' < cVar7)) {
      .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ed0),3,0x12);
      iVar1 = local_3c;
    }
    uVar6 = _GetEffectVolume__8GDCPrefsFv(DAT_100b76b8);
    .glue::SetItemMark(*(undefined4 *)(iVar1 + -0x6ed0),(uVar6 & 0xff) + 6,0x12);
  }
  uVar3 = .glue::GetMenu(0x85);
  *(int *)(local_3c + -0x6ed4) = (int)uVar3;
  if ((uVar3 & 0xffffffff) != 0) {
    .glue::InsertMenu(uVar3,0);
    cVar7 = _IsISpInstalled();
    if (cVar7 == '\0') {
      .glue::DisableMenuItem(*(undefined4 *)(local_3c + -0x6ed4),4);
    }
    else {
      .glue::EnableMenuItem(*(undefined4 *)(local_3c + -0x6ed4),4);
    }
  }
  .glue::DrawMenuBar();
  return;
}


// ==== .enable__FP16OpaqueMenuHandless @ 1000faa0 ====

void .debug::_enable__FP16OpaqueMenuHandless(undefined8 param_1,undefined2 param_2,short param_3)

{
  if (param_3 == 0) {
    .glue::DisableMenuItem(param_1,param_2);
  }
  else {
    .glue::EnableMenuItem(param_1,param_2);
  }
  return;
}


// ==== .AdjustMenus @ 1000fb20 ====

void .debug::_AdjustMenus(void)

{
  ulonglong uVar1;
  short sVar2;
  int local_3c;
  
  .glue::FrontWindow();
  sVar2 = .glue::GetWindowKind();
  uVar1 = ((longlong)sVar2 & 0xffffffffU) >> 0x1f;
  _enable__FP16OpaqueMenuHandless(*(undefined4 *)(local_3c + -0x6ec8),1,uVar1);
  _enable__FP16OpaqueMenuHandless(*(undefined4 *)(local_3c + -0x6ec8),3,uVar1);
  _enable__FP16OpaqueMenuHandless(*(undefined4 *)(local_3c + -0x6ec8),4,uVar1);
  _enable__FP16OpaqueMenuHandless(*(undefined4 *)(local_3c + -0x6ec8),5,uVar1);
  _enable__FP16OpaqueMenuHandless(*(undefined4 *)(local_3c + -0x6ec8),6,uVar1);
  _enable__FP16OpaqueMenuHandless(*(undefined4 *)(local_3c + -0x6ec8),8,(int)uVar1 == 0);
  return;
}


// ==== .HandleMenu @ 1000fbe0 ====

undefined8 .debug::_HandleMenu(undefined4 param_1)

{
  bool bVar1;
  int iVar2;
  short sVar3;
  undefined **ppuVar5;
  undefined **ppuVar4;
  short sVar6;
  char cVar8;
  ushort uVar7;
  int iVar9;
  int local_5c;
  short local_30 [24];
  
  ppuVar5 = &_toc;
  ppuVar4 = &_toc;
  sVar6 = (short)param_1;
  iVar9 = (int)sVar6;
  sVar3 = (short)((uint)param_1 >> 0x10);
  if (sVar3 == 0x83) {
    switch(sVar6) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
      if (DAT_100ab504 != 0) {
        .glue::SetItemMark(DAT_100ab504,DAT_100ab4f8,0);
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ecc),iVar9,0x12);
        iVar2 = DAT_100b7720;
        *(short *)(local_5c + -0x6ed8) = sVar6;
        if (iVar2 != 0) {
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
          FUN_100a3200(iVar2,iVar9);
        }
      }
      break;
    case 7:
    case 8:
    case 10:
    case 0xb:
    case 0xd:
    case 0xe:
      .glue::GetItemMark(DAT_100ab504,iVar9,local_30);
      if (local_30[0] == 0) {
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ecc),iVar9,0xd7);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
        FUN_100a3200(DAT_100b7720,iVar9,1);
      }
      else {
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ecc),iVar9,0);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
        FUN_100a3200(DAT_100b7720,iVar9,0);
      }
    }
  }
  else if (sVar3 < 0x83) {
    if (sVar3 == 0x81) {
      if (sVar6 != 2) {
        if (sVar6 < 2) {
          if (0 < sVar6) {
            cVar8 = _IsGamePaused__4GameFv(DAT_100b7720);
            if (cVar8 == '\0') {
              .glue::SetItemMark(ppuVar5[-0x1bb1],1,0x12);
              _SetPaused__4GameFUc(DAT_100b7720,1);
              _SetNetworkPause__4GameFUc(DAT_100b7720,1);
              DAT_100b7713 = DAT_100b7716;
              DAT_100b7716 = 0;
              .glue::ShowCursor();
            }
            else {
              .glue::SetItemMark(ppuVar5[-0x1bb1],1,0);
              _SetPaused__4GameFUc(DAT_100b7720,0);
              _SetNetworkPause__4GameFUc(DAT_100b7720,0);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
              FUN_100a3200();
              DAT_100b7716 = DAT_100b7713;
              .glue::ShowCursor();
            }
          }
        }
        else if (sVar6 < 4) {
          cVar8 = _IsGamePaused__4GameFv(DAT_100b7720);
          if (cVar8 != '\0') {
            _SetPaused__4GameFUc(DAT_100b7720,0);
          }
          iVar9 = _GetNetGame__4GameFv(DAT_100b7720);
          if (iVar9 != 0) {
            _GetNetGame__4GameFv(DAT_100b7720);
            cVar8 = _IsGameRanger__7NetGameFv();
            if (cVar8 != '\0') {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
              FUN_100a3200(DAT_100b7720,0x35a);
              goto switchD_1000fe64_caseD_0;
            }
          }
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
          FUN_100a3200(DAT_100b7720,0x353);
        }
      }
    }
    else if (sVar3 < 0x81) {
      if (((0x7f < sVar3) && (sVar6 == 1)) && (DAT_100b7720 != 0)) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
        FUN_100a3200();
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200();
        _AdjustMenus();
      }
    }
    else if ((sVar6 == 8) && (DAT_100b76b8 != 0)) {
      _InvalidateSerialNumber__8GDCPrefsFv();
      iVar9 = DAT_100b7720;
      bVar1 = DAT_100b7720 != 0;
      *(undefined2 *)(ppuVar4 + 0x1625) = 10;
      if (bVar1) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
        FUN_100a3200(iVar9,9);
      }
    }
  }
  else if (sVar3 == 0x85) {
                    /* VCALL slot 0x68: BuildAnimationSequence | CannotBuildPost | DoTurnLeft |
                       HandleOptionMenu | OffsetToView | PaintRect | UseWindow */
    FUN_100a3200(DAT_100b7720,sVar6 + 200);
  }
  else if (sVar3 < 0x85) {
    if (sVar6 == 3) {
      .glue::GetItemMark(DAT_100ab500,3,local_30);
      if (local_30[0] == 0) {
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),4,0);
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),3,0x12);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
        FUN_100a3200(DAT_100b7720,0x67,1);
      }
      else {
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),3,0);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
        FUN_100a3200(DAT_100b7720,0x67,0);
      }
    }
    else {
      if (sVar6 < 3) {
        if (sVar6 == 1) {
          .glue::GetItemMark(DAT_100ab500,1,local_30);
          if (local_30[0] == 0) {
            .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),1,0xd7);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
            FUN_100a3200(DAT_100b7720,0x65,1);
          }
          else {
            .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),1,0);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
            FUN_100a3200(DAT_100b7720,0x65,0);
          }
          goto switchD_1000fe64_caseD_0;
        }
      }
      else if (sVar6 < 5) {
        .glue::GetItemMark(DAT_100ab500,iVar9,local_30);
        if (local_30[0] == 0) {
          .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),3,0);
          .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),4,0x12);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
          FUN_100a3200(DAT_100b7720,sVar6 + 100,1);
        }
        else {
          .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),4,0);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
          FUN_100a3200(DAT_100b7720,sVar6 + 100,0);
        }
        goto switchD_1000fe64_caseD_0;
      }
      if ((DAT_100b76b8 != 0) && (DAT_100b7724 != 0)) {
        uVar7 = _GetEffectVolume__8GDCPrefsFv();
        .glue::SetItemMark(ppuVar4[-0x1bb4],(uVar7 & 0xff) + 6,0);
        _SetEffectVolume__8GDCPrefsFUc(DAT_100b76b8,iVar9 - 6U & 0xff);
        _SetEffectVolume__11SoundSystemFs(DAT_100b7724,sVar6 + -6);
        .glue::SetItemMark(*(undefined4 *)(local_5c + -0x6ed0),iVar9,0x12);
      }
    }
  }
switchD_1000fe64_caseD_0:
  .glue::HiliteMenu(0);
  return 100;
}


// ==== .GetMachineID @ 10010230 ====

uint * .debug::_GetMachineID(short *param_1)

{
  uint *puVar1;
  int *piVar2;
  ulonglong uVar3;
  int *piVar4;
  short sVar5;
  int local_50 [20];
  
  sVar5 = 0;
  piVar4 = local_50;
  piVar2 = piVar4;
  while( true ) {
    if (*piVar2 == 0x7a7a7a7a) break;
    piVar2 = piVar2 + 1;
    sVar5 = sVar5 + 1;
  }
  *param_1 = sVar5;
  puVar1 = (uint *).glue::NewHandle(((longlong)sVar5 & 0x3fffffffU) << 2);
  if (puVar1 != (uint *)0x0) {
    .glue::HLock();
    uVar3 = (ulonglong)*puVar1;
    for (sVar5 = 0; sVar5 < *param_1; sVar5 = sVar5 + 1) {
      .glue::Gestalt(*piVar4,uVar3);
      piVar4 = piVar4 + 1;
      uVar3 = uVar3 + 4;
    }
    .glue::HUnlock(puVar1);
  }
  return puVar1;
}


// ==== .CheckMachineID @ 10010340 ====

bool .debug::_CheckMachineID(void)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  short sVar3;
  bool bVar4;
  short local_20 [16];
  
  puVar1 = (undefined4 *)_GetMachineID(local_20);
  if (puVar1 == (undefined4 *)0x0) {
    bVar4 = true;
  }
  else {
    .glue::HNoPurge();
    .glue::HLock(puVar1);
    puVar2 = (undefined4 *).glue::GetResource(0x736d6964,999);
    if (puVar2 == (undefined4 *)0x0) {
      _SaveMachineID();
      bVar4 = true;
    }
    else {
      .glue::HNoPurge();
      .glue::HLock(puVar2);
      sVar3 = FUN_1009dcb0(*puVar2,*puVar1,((longlong)local_20[0] & 0x3fffffffU) << 2);
      if (sVar3 != 0) {
        _SaveMachineID();
      }
      bVar4 = sVar3 == 0;
      .glue::HPurge(puVar2);
      .glue::HUnlock(puVar2);
    }
    .glue::HPurge(puVar1);
    .glue::HUnlock(puVar1);
    .glue::DisposeHandle(puVar1);
  }
  return bVar4;
}


// ==== .SaveMachineID @ 10010480 ====

bool .debug::_SaveMachineID(void)

{
  ulonglong uVar1;
  longlong lVar2;
  uint local_4c;
  undefined1 auStack_20 [32];
  
  lVar2 = .glue::GetResource(0x736d6964,999);
  if (lVar2 != 0) {
    .glue::RemoveResource();
    .glue::DisposeHandle(lVar2);
  }
  uVar1 = (ulonglong)local_4c;
  lVar2 = _GetMachineID(auStack_20);
  if (lVar2 != 0) {
    .glue::AddResource(lVar2,0x736d6964,999,uVar1 - 0x324c);
    .glue::WriteResource(lVar2);
  }
  return lVar2 != 0;
}


// ==== .UseArrowCursor @ 10010540 ====

void .debug::_UseArrowCursor(void)

{
  undefined4 *puVar1;
  
  DAT_100b7710 = 2000;
  puVar1 = (undefined4 *).glue::GetCursor(2000);
  if (puVar1 != (undefined4 *)0x0) {
    .glue::SetCursor(*puVar1);
  }
  return;
}


// ==== .SetUpCursors @ 100105b0 ====

void .debug::_SetUpCursors(undefined8 param_1)

{
  ushort *puVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  int *piVar5;
  int local_3c;
  
  if (DAT_100ab522 != '\0') {
    if (DAT_100ab520 == (short)param_1) {
      return;
    }
    _TearDownCursors();
  }
  iVar2 = .glue::GetResource(0x61637572,param_1);
  *(int *)(local_3c + -0x6eb8) = iVar2;
  if (iVar2 != 0) {
    *(undefined1 *)(local_3c + -0x6ebc) = 1;
    .glue::DetachResource();
    if (0x14 < *(ushort *)**(undefined4 **)(local_3c + -0x6eb8)) {
      *(ushort *)**(undefined4 **)(local_3c + -0x6eb8) = 0x14;
    }
    piVar5 = (int *)(local_3c + 0x52f0);
    sVar4 = 0;
    iVar2 = 0;
    while( true ) {
      puVar1 = (ushort *)**(int **)(local_3c + -0x6eb8);
      if ((int)(uint)*puVar1 <= (int)sVar4) break;
      if (*(char *)(local_3c + -0x6ebc) != '\0') {
        iVar3 = .glue::GetCCursor((short)((uint)*(undefined4 *)((int)puVar1 + iVar2 + 4) >> 0x10));
        *piVar5 = iVar3;
        if ((sVar4 == 0) && (*piVar5 == 0)) {
          *(undefined1 *)(local_3c + -0x6ebc) = 0;
        }
      }
      if (*(char *)(local_3c + -0x6ebc) == '\0') {
        iVar3 = .glue::GetCursor((short)((uint)*(undefined4 *)
                                                (**(int **)(local_3c + -0x6eb8) + iVar2 + 4) >> 0x10
                                        ));
        *piVar5 = iVar3;
        if (iVar3 != 0) {
          .glue::HUnlock();
          .glue::MoveHHi(*piVar5);
          .glue::HLock(*piVar5);
        }
      }
      iVar2 = iVar2 + 4;
      piVar5 = piVar5 + 1;
      sVar4 = sVar4 + 1;
    }
    *(undefined4 *)(local_3c + -0x6eb4) = 0;
    *(undefined2 *)(**(int **)(local_3c + -0x6eb8) + 2) = 0;
    _BumpCursor();
    *(undefined1 *)(local_3c + -0x6eae) = 1;
  }
  return;
}


// ==== .BumpCursor @ 10010770 ====

void .debug::_BumpCursor(void)

{
  ushort uVar1;
  ushort *puVar2;
  undefined4 *puVar3;
  ushort uVar4;
  undefined4 uVar5;
  int local_2c;
  
  if (DAT_100ab518 != 0) {
    uVar5 = .glue::TickCount();
    *(undefined4 *)(local_2c + -0x6eb4) = uVar5;
    *(undefined2 *)(local_2c + 0x5340) = 0xffff;
    puVar2 = (ushort *)**(undefined4 **)(local_2c + -0x6eb8);
    uVar1 = puVar2[1];
    uVar4 = uVar1 + 1;
    puVar2[1] = uVar4;
    *(ushort *)(**(int **)(local_2c + -0x6eb8) + 2) = uVar4 - (uVar4 / *puVar2) * *puVar2;
    puVar3 = *(undefined4 **)(local_2c + 0x52f0 + (short)uVar1 * 4);
    if (puVar3 != (undefined4 *)0x0) {
      if (*(char *)(local_2c + -0x6ebc) == '\0') {
        .glue::SetCursor(*puVar3);
      }
      else {
        .glue::SetCCursor();
      }
    }
  }
  return;
}


// ==== .TearDownCursors @ 10010840 ====

void .debug::_TearDownCursors(void)

{
  short sVar1;
  undefined **ppuVar2;
  short sVar3;
  int *piVar4;
  undefined **local_3c;
  
  ppuVar2 = &_toc;
  if (DAT_100ab518 != (undefined4 *)0x0) {
    piVar4 = &DAT_100b76c0;
    sVar1 = *(short *)*DAT_100ab518;
    for (sVar3 = 0; sVar3 < sVar1; sVar3 = sVar3 + 1) {
      if (*piVar4 != 0) {
        if (*(char *)(ppuVar2 + -0x1baf) != '\0') {
          .glue::DisposeCCursor();
        }
        .glue::ReleaseResource(*piVar4);
        ppuVar2 = local_3c;
      }
      *piVar4 = 0;
      piVar4 = piVar4 + 1;
    }
    .glue::DisposeHandle(ppuVar2[-0x1bae]);
    local_3c[-0x1bae] = (undefined *)0x0;
  }
  return;
}


// ==== .InitMacintosh @ 10010930 ====

void .debug::_InitMacintosh(void)

{
  short sVar1;
  
  for (sVar1 = 0; sVar1 < 0x96; sVar1 = sVar1 + 1) {
    .glue::MoreMasters();
  }
  _CheckSystemVersion();
  return;
}


// ==== .HandleMouseDown @ 100109a0 ====

longlong .debug::_HandleMouseDown(int param_1)

{
  short sVar3;
  int iVar2;
  ulonglong uVar1;
  char cVar4;
  longlong lVar5;
  int local_5c;
  undefined1 local_30 [12];
  undefined1 auStack_24 [6];
  undefined1 auStack_1e [30];
  
  sVar3 = .glue::FindWindow(*(undefined4 *)(param_1 + 10),local_30);
  lVar5 = 0;
  if (sVar3 == 4) {
    .glue::GetQDGlobalsScreenBits(auStack_24);
    .glue::DragWindow(0,*(undefined4 *)(param_1 + 10),auStack_1e);
  }
  else if (sVar3 < 4) {
    if (sVar3 == 2) {
      lVar5 = 100;
    }
    else if (sVar3 < 2) {
      if (0 < sVar3) {
        _AdjustMenus();
        .glue::MenuSelect(*(undefined4 *)(param_1 + 10));
        lVar5 = _HandleMenu();
        lVar5 = lVar5 + 3;
      }
    }
    else {
      iVar2 = .glue::FrontWindow();
      if (iVar2 != 0) {
        .glue::SelectWindow(0);
      }
      uVar1 = .glue::GetWRefCon(0);
      if ((uVar1 & 0xffffffff) != 0) {
        _InContent__6WindowF5Point(uVar1,*(undefined4 *)(param_1 + 10));
        FUN_100a3200(*(undefined4 *)(local_5c + 0x5350),*(undefined4 *)(param_1 + 10));
      }
    }
  }
  else if ((sVar3 == 6) &&
          (cVar4 = .glue::TrackGoAway(0,*(undefined4 *)(param_1 + 10)), cVar4 != '\0')) {
    .glue::HideWindow(0);
  }
  return lVar5;
}


// ==== .HandleKeyDown @ 10010b50 ====

void .debug::_HandleKeyDown(int param_1)

{
  if (DAT_100b7720 != 0) {
    FUN_100a3200(DAT_100b7720,(char)((uint)*(undefined4 *)(param_1 + 2) >> 8),
                 (char)*(undefined4 *)(param_1 + 2));
  }
  return;
}


// ==== .HandleEvent @ 10010bd0 ====

undefined8 .debug::_HandleEvent(undefined2 *param_1)

{
  char cVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  switch(*param_1) {
  case 1:
    uVar2 = _HandleMouseDown();
    break;
  case 3:
  case 5:
    if ((param_1[7] & 0x100) == 0) {
      _HandleKeyDown(param_1);
    }
    else {
      _AdjustMenus();
      .glue::MenuKey((char)*(undefined4 *)(param_1 + 1));
      uVar2 = _HandleMenu();
    }
    break;
  case 6:
    if (DAT_100b7720 != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200();
    }
    break;
  case 8:
    if (DAT_100b7720 != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
    }
    break;
  case 0xf:
    if ((*(uint *)(param_1 + 1) & 0x1000000) != 0) {
      if ((*(uint *)(param_1 + 1) & 1) == 0) {
        .glue::DrawMenuBar();
        cVar1 = _IsGamePaused__4GameFv(DAT_100b7720);
        if (cVar1 == '\0') {
          _SetPaused__4GameFUc(DAT_100b7720,1);
          DAT_100b7713 = DAT_100b7716;
          DAT_100b7716 = 0;
          DAT_100b7712 = '\x01';
        }
        DAT_100af18f = 0;
        if (DAT_100b7d90 != 0) {
                    /* VCALL slot 0xb4: Hide | QuitGame */
          FUN_100a3200();
        }
      }
      else {
        DAT_100af18f = 1;
        if (DAT_100b7d90 != 0) {
                    /* VCALL slot 0xb0: IsLocationVisible | Show | StartGame */
          FUN_100a3200();
        }
        if (DAT_100b7712 == '\0') {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
          FUN_100a3200();
        }
        else {
          _SetPaused__4GameFUc(DAT_100b7720,0);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
          FUN_100a3200();
          DAT_100b7712 = '\0';
          DAT_100b7716 = DAT_100b7713;
        }
        uVar2 = 3;
      }
    }
  }
  return uVar2;
}


// ==== .EventLoopCarbon__Fv @ 10010df0 ====

void .debug::_EventLoopCarbon__Fv(void)

{
  bool bVar1;
  uint uVar2;
  char cVar5;
  int iVar3;
  short sVar4;
  uint uVar6;
  char unaff_r30;
  short sVar7;
  undefined1 auStack_30 [48];
  
  sVar7 = 0;
  uVar6 = 0;
  while (DAT_100b7717 == '\0') {
    bVar1 = DAT_100b7716 == '\0';
    uVar2 = .glue::TickCount();
    _GiveISpTime();
    if ((0 < sVar7 || (uVar6 < uVar2 || bVar1)) ||
       (cVar5 = .glue::EventAvail(0xffff,auStack_30), cVar5 != '\0')) {
      unaff_r30 = .glue::WaitNextEvent(0xffff,auStack_30,bVar1,0);
      sVar7 = sVar7 + -1;
      iVar3 = .glue::TickCount();
      uVar6 = iVar3 + 0x36;
    }
    if ((unaff_r30 != '\0') && (sVar4 = _HandleEvent(auStack_30), sVar7 < sVar4)) {
      sVar7 = sVar4;
    }
    if ((DAT_100b7717 == '\0') && (DAT_100b7720 != 0)) {
      _Update__4GameFv();
    }
  }
  return;
}


// ==== .main @ 10010f40 ====

void .debug::_main(void)

{
  undefined2 uVar1;
  undefined1 auStack_20 [32];
  
  _InitMacintosh();
  _SaveSoundVolume();
  _PreventSleepMode();
  .glue::WaitNextEvent(0,auStack_20,0x1e,0);
  _InitObjects__9GDCObjectFv();
  DAT_100b7714 = _InstallVBL();
  if (DAT_100b7714 != 0) {
    _ErrorTerminate(DAT_100b7714,s___main__could_not_install_VBL_co_100af1d0);
  }
  DAT_100b7720 = _CreateNewGame__Fv();
  if (DAT_100b7720 == 0) {
    uVar1 = .glue::MemError();
    _ErrorTerminate(uVar1,s___main__could_not_install_VBL_co_100af1d0 + 0x22);
  }
  else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
  }
  _SetUpMenus();
  _EventLoopCarbon__Fv();
  _Terminate();
  return;
}


// ==== .DebugBreak @ 10012eb0 ====

void .debug::_DebugBreak(void)

{
  _FadeGammaIn();
  .glue::Debugger();
  return;
}


// ==== .DebugBreakMsg @ 10012f00 ====

void .debug::_DebugBreakMsg(undefined8 param_1)

{
  _FadeGammaIn();
  .glue::DebugStr(param_1);
  return;
}


// ==== .SetWorldPerTile @ 10012f60 ====

void .debug::_SetWorldPerTile(double param_1)

{
  DAT_100b7748 = (float)((double)*DAT_100ab108 * param_1);
  DAT_100b7744 = (float)((double)DAT_100ab108[1] * param_1);
  DAT_100b774c = (float)param_1;
  _SetWorldLimits(DAT_100b7740);
  return;
}


// ==== .SetWorldLimits @ 10012fe0 ====

void .debug::_SetWorldLimits(uint param_1)

{
  DAT_100b7734 = (float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                        *(double *)PTR_DAT_100ab104) * DAT_100b774c;
  DAT_100b7740 = param_1;
  DAT_100b7728 = *(undefined4 *)(DAT_100ab108 + 8);
  DAT_100b772c = *(undefined4 *)(DAT_100ab108 + 0xc);
  DAT_100b7730 = *(undefined4 *)(DAT_100ab108 + 8);
  DAT_100b7738 = *(undefined4 *)(DAT_100ab108 + 0xc);
  DAT_100b773c = DAT_100b7734;
  return;
}


// ==== .GetWorldLimits @ 10013070 ====

void .debug::_GetWorldLimits(undefined4 *param_1,undefined4 *param_2)

{
  *param_1 = DAT_100b7728;
  param_1[1] = DAT_100b772c;
  param_1[2] = DAT_100b7730;
  *param_2 = DAT_100b7734;
  param_2[1] = DAT_100b7738;
  param_2[2] = DAT_100b773c;
  return;
}


// ==== .SetScale @ 100130d0 ====

void .debug::_SetScale(double param_1,double param_2,double param_3)

{
  DAT_100b7764 = (float)param_1;
  DAT_100b7760 = (float)param_2;
  DAT_100b775c = (float)param_3;
  DAT_100b7754 = (short)(int)param_1;
  DAT_100b7752 = (short)(int)param_2;
  DAT_100b7750 = (short)(int)param_3;
  return;
}


// ==== .SetCameraDistance @ 10013150 ====

void .debug::_SetCameraDistance(double param_1)

{
  DAT_100b7758 = (float)param_1;
  return;
}


// ==== .GetRandom @ 10013180 ====

undefined2 .debug::_GetRandom(short param_1)

{
  short sVar2;
  int iVar1;
  
  sVar2 = .glue::Random();
  iVar1 = (int)sVar2;
  if (sVar2 < 0) {
    iVar1 = -(int)sVar2;
  }
  return (short)(((longlong)iVar1 * (longlong)(int)param_1 & 0xffffffffU) >> 0xf);
}


// ==== .GetRandomFromSeed @ 100131f0 ====

undefined2 .debug::_GetRandomFromSeed(short param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  short sVar4;
  undefined4 uVar2;
  int iVar3;
  
  uVar1 = .glue::GetQDGlobalsRandomSeed();
  .glue::SetQDGlobalsRandomSeed(*param_2);
  sVar4 = .glue::Random();
  uVar2 = .glue::GetQDGlobalsRandomSeed();
  *param_2 = uVar2;
  .glue::SetQDGlobalsRandomSeed(uVar1);
  iVar3 = (int)sVar4;
  if (sVar4 < 0) {
    iVar3 = -(int)sVar4;
  }
  return (short)(((longlong)iVar3 * (longlong)(int)param_1 & 0xffffffffU) >> 0xf);
}


// ==== .absolutepathfromfilespec @ 100132c0 ====

undefined1 * .debug::_absolutepathfromfilespec(int param_1,undefined1 *param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  int iVar4;
  undefined8 uVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  longlong lVar8;
  int local_1fc;
  undefined1 auStack_1d0 [104];
  undefined4 uStack_168;
  int iStack_162;
  char cStack_15e;
  char acStack_15d [69];
  undefined1 auStack_118 [280];
  
  lVar8 = 8;
  puVar2 = (undefined4 *)(param_1 + -4);
  puVar3 = &uStack_168;
  do {
    puVar7 = puVar3;
    puVar6 = puVar2;
    uVar1 = puVar6[2];
    puVar7[1] = puVar6[1];
    puVar7[2] = uVar1;
    lVar8 = lVar8 + -1;
    puVar2 = puVar6 + 2;
    puVar3 = puVar7 + 2;
  } while (lVar8 != 0);
  puVar7[3] = puVar6[3];
  *(undefined2 *)(puVar7 + 4) = *(undefined2 *)(puVar6 + 4);
  *param_2 = 0;
  do {
    .glue::PBGetCatInfoSync(auStack_1d0);
    iVar4 = local_1fc;
    uVar5 = _p2cstr(auStack_118);
    FUN_100a0770(uVar5,&DAT_100af394);
    FUN_100a0770(auStack_118,param_2);
    FUN_100a0700(param_2,auStack_118);
  } while (iStack_162 != 2);
  _p2cstr(&cStack_15e);
  if ((cStack_15e == *(char *)(iVar4 + -0x303a)) && (acStack_15d[0] != *(char *)(iVar4 + -0x303a)))
  {
    FUN_100a0770(param_2,acStack_15d);
  }
  else {
    FUN_100a0770(param_2,&cStack_15e);
  }
  return param_2;
}


// ==== .ErrorCodeAlert @ 10013440 ====

void .debug::_ErrorCodeAlert(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined1 auStack_110 [272];
  
  .glue::NumToString(param_1,auStack_110);
  .glue::ParamText(auStack_110,param_2,&DAT_100af398,&DAT_100af398);
  uVar1 = .glue::GetGDevice();
  .glue::GetMainDevice();
  .glue::SetGDevice();
  .glue::ShowCursor();
  _FadeGammaIn();
  .glue::Alert(5000,0);
  .glue::SetGDevice(uVar1);
  return;
}


// ==== .FadeGammaOut @ 10013510 ====

void .debug::_FadeGammaOut(void)

{
  return;
}


// ==== .FadeGammaIn @ 10013540 ====

void .debug::_FadeGammaIn(void)

{
  return;
}


// ==== .StoreValueAsFixed @ 10013570 ====

void .debug::_StoreValueAsFixed(double param_1,undefined8 param_2,int *param_3)

{
  *param_3 = (int)param_1 * 0x10000 + (int)(param_1 * (double)*(float *)(DAT_100ab108 + 0x10));
  return;
}


// ==== .LoadValueFromFixed @ 100135d0 ====

double .debug::_LoadValueFromFixed(uint *param_1)

{
  return (double)((float)((double)CONCAT44(0x43300000,(int)*param_1 >> 0x10 ^ 0x80000000) -
                         *(double *)PTR_DAT_100ab104) +
                 (float)((double)CONCAT44(0x43300000,*param_1 & 0xffff ^ 0x80000000) -
                        *(double *)PTR_DAT_100ab104) / *(float *)(DAT_100ab108 + 0x10));
}


// ==== .SetVector @ 10013650 ====

void .debug::_SetVector(double param_1,double param_2,double param_3,float *param_4)

{
  *param_4 = (float)param_1;
  param_4[1] = (float)param_2;
  param_4[2] = (float)param_3;
  return;
}


// ==== .LimitVector @ 10013680 ====

void .debug::_LimitVector(double param_1,float *param_2)

{
  float fVar1;
  int iVar2;
  double dVar3;
  
  iVar2 = DAT_100ab108;
  dVar3 = .glue::sqrt((double)(param_2[2] * param_2[2] +
                              *param_2 * *param_2 + param_2[1] * param_2[1]));
  dVar3 = (double)(float)dVar3;
  if (param_1 < dVar3) {
    fVar1 = *(float *)(iVar2 + 8);
    if (dVar3 <= (double)fVar1) {
      *param_2 = fVar1;
      param_2[1] = fVar1;
      param_2[2] = fVar1;
    }
    else {
      fVar1 = (float)(param_1 / dVar3);
      *param_2 = *param_2 * fVar1;
      param_2[1] = param_2[1] * fVar1;
      param_2[2] = param_2[2] * fVar1;
    }
  }
  return;
}


// ==== .TileCorner2World @ 10013750 ====

void .debug::_TileCorner2World(short param_1,short param_2,float *param_3)

{
  float fVar1;
  double dVar2;
  
  dVar2 = *(double *)PTR_DAT_100ab104;
  fVar1 = *(float *)(DAT_100ab108 + 8);
  *param_3 = (float)((double)CONCAT44(0x43300000,(int)param_1 ^ 0x80000000) - dVar2) * DAT_100b774c;
  param_3[1] = fVar1;
  param_3[2] = (float)((double)CONCAT44(0x43300000,(int)param_2 ^ 0x80000000) - dVar2) *
               DAT_100b774c;
  return;
}


// ==== .TileCenter2World @ 100137e0 ====

void .debug::_TileCenter2World(short param_1,short param_2,float *param_3)

{
  float fVar1;
  double dVar2;
  
  dVar2 = *(double *)PTR_DAT_100ab104;
  fVar1 = *(float *)(DAT_100ab108 + 8);
  *param_3 = (float)((double)CONCAT44(0x43300000,(int)param_1 ^ 0x80000000) - dVar2) * DAT_100b774c
             + DAT_100b7748;
  param_3[1] = fVar1;
  param_3[2] = (float)((double)CONCAT44(0x43300000,(int)param_2 ^ 0x80000000) - dVar2) *
               DAT_100b774c + DAT_100b7748;
  return;
}


// ==== .World2Tile @ 10013880 ====

void .debug::_World2Tile(float *param_1,undefined2 *param_2,undefined2 *param_3)

{
  float fVar1;
  
  fVar1 = param_1[2] / DAT_100b774c;
  *param_2 = (short)(int)(*param_1 / DAT_100b774c);
  *param_3 = (short)(int)fVar1;
  return;
}


// ==== .CopyPascalString @ 100138e0 ====

void .debug::_CopyPascalString(int param_1,byte *param_2)

{
  short sVar1;
  
  for (sVar1 = 0; sVar1 <= (short)(ushort)*param_2; sVar1 = sVar1 + 1) {
    *(byte *)(param_1 + sVar1) = param_2[sVar1];
  }
  return;
}


// ==== .RwEqualPoint @ 10013930 ====

undefined8 .debug::_RwEqualPoint(float *param_1,float *param_2)

{
  if (((*param_1 == *param_2) && (param_1[1] == param_2[1])) && (param_1[2] == param_2[2])) {
    return 1;
  }
  return 0;
}


// ==== .AddAngle @ 10013990 ====

double .debug::_AddAngle(double param_1,double param_2)

{
  double dVar1;
  double dVar2;
  
  dVar1 = (double)(float)(param_1 + param_2);
  if (dVar1 < (double)*(float *)(DAT_100ab108 + 8)) {
    dVar1 = (double)(float)((double)*(float *)(DAT_100ab108 + 0x14) *
                            (double)(*(float *)(DAT_100ab108 + 0x18) -
                                    (float)((double)CONCAT44(0x43300000,
                                                             (int)(dVar1 / (double)*(float *)(
                                                  DAT_100ab108 + 0x14)) ^ 0x80000000) -
                                           *(double *)PTR_DAT_100ab104)) + dVar1);
  }
  dVar2 = (double)*(float *)(DAT_100ab108 + 0x14);
  if (dVar1 < dVar2) {
    return dVar1;
  }
  return -(double)(float)(dVar2 * (double)(float)((double)CONCAT44(0x43300000,
                                                                   (int)(dVar1 / dVar2) ^ 0x80000000
                                                                  ) - *(double *)PTR_DAT_100ab104) -
                         dVar1);
}


// ==== .SetTextTraits @ 10013a50 ====

void .debug::_SetTextTraits(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  .glue::TextFont();
  .glue::TextSize(param_2);
  .glue::TextFace(param_3);
  return;
}


// ==== .DisposeTheHandle @ 10013ad0 ====

undefined8 .debug::_DisposeTheHandle(longlong param_1)

{
  if (param_1 != 0) {
    .glue::HUnlock();
    .glue::HPurge(param_1);
    .glue::DisposeHandle(param_1);
  }
  return 0;
}


// ==== .SaveSoundVolume @ 10013b50 ====

void .debug::_SaveSoundVolume(void)

{
  return;
}


// ==== .RestoreSoundVolume @ 10013b80 ====

void .debug::_RestoreSoundVolume(void)

{
  return;
}


// ==== .GetDistanceTo @ 10013bb0 ====

void .debug::_GetDistanceTo(undefined8 param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  float local_10;
  float local_c;
  float local_8;
  
  ppuVar1 = &_toc;
  _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(param_2,param_1,&local_10);
  if (*(float *)ppuVar1[-0x1cb1] == local_c) {
    .glue::sqrt((double)(local_10 * local_10 + local_8 * local_8));
  }
  else {
    .glue::sqrt((double)(local_10 * local_10 + local_c * local_c) + (double)(local_8 * local_8));
  }
  return;
}


// ==== .ValidateObjectID__FP9GDCObjects @ 10013c60 ====

undefined8 .debug::_ValidateObjectID__FP9GDCObjects(int param_1,short param_2)

{
  short sVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (((param_2 != -1) && (param_1 != 0)) &&
     (sVar1 = _GetObjectID__9GDCObjectFv(), param_2 == sVar1)) {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== .AngleToTarget @ 10013d00 ====

double .debug::_AngleToTarget(undefined8 param_1,undefined8 param_2)

{
  undefined *puVar1;
  double dVar2;
  float local_20 [2];
  float local_18;
  
  puVar1 = PTR_DAT_100ab10c;
  _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(param_2,param_1,local_20);
  dVar2 = (double)*(float *)puVar1;
  if (dVar2 == (double)local_18) {
    if ((double)local_20[0] <= dVar2) {
      dVar2 = (double)*(float *)(puVar1 + 8);
    }
  }
  else {
    dVar2 = .glue::atan((double)(float)((double)local_20[0] / (double)local_18));
    dVar2 = (double)_AddAngle((double)((float)dVar2 * *(float *)(puVar1 + 0x14)),
                              (double)*(float *)puVar1);
    if (*(float *)puVar1 < local_18) {
      dVar2 = (double)_AddAngle(dVar2,(double)*(float *)(puVar1 + 8));
    }
  }
  return dVar2;
}


// ==== .MatchAnimListID__Fll @ 10013de0 ====

uint .debug::_MatchAnimListID__Fll(int *param_1,int param_2)

{
  return (uint)param_1 &
         ~(*(short *)(*param_1 + 4) - param_2 | param_2 - *(short *)(*param_1 + 4)) >> 0x1f;
}


// ==== .MatchStateID__Fll @ 10013e30 ====

uint .debug::_MatchStateID__Fll(int *param_1,int param_2)

{
  return (uint)param_1 &
         ~(*(short *)(*param_1 + 2) - param_2 | param_2 - *(short *)(*param_1 + 2)) >> 0x1f;
}


// ==== .DisposeTheObject__Fll @ 10013e80 ====

undefined8 .debug::_DisposeTheObject__Fll(ulonglong param_1)

{
  short sVar1;
  
  if (((param_1 != 0) && (sVar1 = _GetObjectID__9GDCObjectFv(), sVar1 != -1)) &&
     ((param_1 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(param_1,1);
  }
  return 0;
}


// ==== .UnuseTheObject__Fll @ 10013f10 ====

undefined8 .debug::_UnuseTheObject__Fll(ulonglong param_1)

{
  short sVar1;
  
  if (((param_1 != 0) && (sVar1 = _GetObjectID__9GDCObjectFv(), sVar1 != -1)) &&
     (_UseThing__5ThingFUc(param_1,0), (param_1 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(param_1,1);
  }
  return 0;
}


// ==== .UnuseKeepTheObject__Fll @ 10013fb0 ====

undefined8 .debug::_UnuseKeepTheObject__Fll(longlong param_1)

{
  short sVar1;
  
  if ((param_1 != 0) && (sVar1 = _GetObjectID__9GDCObjectFv(), sVar1 != -1)) {
    _UseThing__5ThingFUc(param_1,0);
  }
  return 0;
}


// ==== .Terminate @ 10014030 ====

void .debug::_Terminate(void)

{
  int iVar1;
  
  if (DAT_100b7714 == 0) {
    DAT_100b7714 = _RemoveVBL();
  }
  iVar1 = DAT_100b7720;
  if (DAT_100b7720 != 0) {
    DAT_100b7720 = 0;
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(iVar1,1);
  }
  iVar1 = DAT_100b7724;
  if (DAT_100b7724 != 0) {
    DAT_100b7724 = 0;
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(iVar1,1);
  }
  _RestoreDeviceDepth();
  _RestoreSoundVolume();
  _AllowSleepMode();
  _TearDownISp();
  .glue::ExitToShell();
  return;
}


// ==== .ErrorTerminate @ 10014130 ====

void .debug::_ErrorTerminate(void)

{
  _PErrorTerminate();
  return;
}


// ==== .PErrorTerminate @ 10014180 ====

void .debug::_PErrorTerminate(undefined8 param_1,undefined8 param_2)

{
  .glue::ShowCursor();
  _ErrorCodeAlert(param_1,param_2);
  _Terminate();
  return;
}


// ==== .SetProgramDone__Fv @ 10014200 ====

void .debug::_SetProgramDone__Fv(void)

{
  DAT_100b7717 = 1;
  return;
}


// ==== .SetRealTimeMode__FUc @ 10014240 ====

void .debug::_SetRealTimeMode__FUc(undefined1 param_1)

{
  DAT_100b7716 = param_1;
  return;
}


// ==== .CreateNewGame__Fv @ 10014280 ====

longlong .debug::_CreateNewGame__Fv(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xbf8);
  if (lVar1 != 0) {
    ___ct__13PowerGridGameFv();
  }
  return lVar1;
}


// ==== .BuildMathTables @ 100142f0 ====

void .debug::_BuildMathTables(void)

{
  return;
}


// ==== .FastSinDegrees @ 10014320 ====

double .debug::_FastSinDegrees(double param_1)

{
  double dVar1;
  
  dVar1 = .glue::sin((double)(float)((double)*(float *)PTR_DAT_100ab110 * param_1));
  return (double)(float)dVar1;
}


// ==== .FastCosDegrees @ 10014380 ====

double .debug::_FastCosDegrees(double param_1)

{
  double dVar1;
  
  dVar1 = .glue::cos((double)(float)((double)*(float *)PTR_DAT_100ab110 * param_1));
  return (double)(float)dVar1;
}


// ==== .ClearMyKeyMap @ 100143e0 ====

void .debug::_ClearMyKeyMap(void)

{
  undefined1 *puVar1;
  short sVar2;
  
  DAT_100b77b8 = 0;
  puVar1 = &DAT_100b7768;
  for (sVar2 = 0; sVar2 < 0x10; sVar2 = sVar2 + 8) {
    *puVar1 = 0;
    (&DAT_100b7768)[(short)(sVar2 + 1)] = 0;
    (&DAT_100b7768)[(short)(sVar2 + 2)] = 0;
    (&DAT_100b7768)[(short)(sVar2 + 3)] = 0;
    (&DAT_100b7768)[(short)(sVar2 + 4)] = 0;
    (&DAT_100b7768)[(short)(sVar2 + 5)] = 0;
    (&DAT_100b7768)[(short)(sVar2 + 6)] = 0;
    (&DAT_100b7768)[(short)(sVar2 + 7)] = 0;
    puVar1 = puVar1 + 8;
  }
  return;
}


// ==== .KeyboardSnapShot @ 10014490 ====

undefined1 * .debug::_KeyboardSnapShot(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  short sVar5;
  
  if (DAT_100b77b8 != '\0') {
    puVar4 = &DAT_100b7768;
    puVar3 = &DAT_100b7788;
    for (sVar5 = 0; sVar5 < 0x10; sVar5 = sVar5 + 8) {
      *puVar3 = *puVar4;
      (&DAT_100b7788)[(short)(sVar5 + 1)] = (&DAT_100b7768)[(short)(sVar5 + 1)];
      (&DAT_100b7788)[(short)(sVar5 + 2)] = (&DAT_100b7768)[(short)(sVar5 + 2)];
      uVar1 = (&DAT_100b7768)[(short)(sVar5 + 4)];
      (&DAT_100b7788)[(short)(sVar5 + 3)] = (&DAT_100b7768)[(short)(sVar5 + 3)];
      uVar2 = (&DAT_100b7768)[(short)(sVar5 + 5)];
      (&DAT_100b7788)[(short)(sVar5 + 4)] = uVar1;
      uVar1 = (&DAT_100b7768)[(short)(sVar5 + 6)];
      (&DAT_100b7788)[(short)(sVar5 + 5)] = uVar2;
      puVar4 = puVar4 + 8;
      uVar2 = (&DAT_100b7768)[(short)(sVar5 + 7)];
      puVar3 = puVar3 + 8;
      (&DAT_100b7788)[(short)(sVar5 + 6)] = uVar1;
      (&DAT_100b7788)[(short)(sVar5 + 7)] = uVar2;
    }
    _ClearMyKeyMap();
  }
  return &DAT_100b7788;
}


// ==== .GetCurrentKeyboardSnapShot @ 100145a0 ====

undefined1 * .debug::_GetCurrentKeyboardSnapShot(void)

{
  return &DAT_100b7788;
}


// ==== .MPKeyTask @ 100145e0 ====

void .debug::_MPKeyTask(void)

{
  undefined4 local_10 [4];
  
  .glue::MPCreateSemaphore(1,0,local_10);
  do {
    .glue::MPWaitOnSemaphore(local_10[0],0x20);
    _CopyKeys();
  } while( true );
}


// ==== .InstallVBL @ 10014640 ====

undefined8 .debug::_InstallVBL(void)

{
  undefined **ppuVar1;
  char cVar3;
  undefined8 uVar2;
  int local_3c;
  
  ppuVar1 = &_toc;
  _ClearMyKeyMap();
  if ((ppuVar1[-0x1ef2] == (undefined *)0x0) ||
     (cVar3 = .glue::_MPIsFullyInitialized(), cVar3 == '\0')) {
    _ErrorTerminate(0xfffffffffffffff7,&DAT_100af3bc);
  }
  uVar2 = .glue::MPCreateQueue(&DAT_100b77c0);
  if ((int)uVar2 == 0) {
    uVar2 = .glue::MPCreateTask(*(undefined4 *)(local_3c + -0x79c0),0,0,DAT_100b77c0,
                                local_3c + -0x301c,local_3c + -0x3018,0,local_3c + 0x53ec);
    if ((int)uVar2 != 0) {
      _ErrorTerminate(uVar2,&DAT_100af3d2);
    }
  }
  else {
    _ErrorTerminate(uVar2,&DAT_100af3e6);
  }
  return 0;
}


// ==== .RemoveVBL @ 10014730 ====

undefined8 .debug::_RemoveVBL(void)

{
  if (DAT_100b77c0 != 0) {
    .glue::MPTerminateTask(DAT_100b77bc,DAT_100af3b4);
    .glue::MPDeleteQueue(DAT_100b77c0);
  }
  return 0;
}


// ==== .CopyKeys @ 100147b0 ====

void .debug::_CopyKeys(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  byte *pbVar9;
  byte *pbVar10;
  short sVar11;
  short sVar12;
  int local_3c;
  
  .glue::GetKeys(&DAT_100b7778);
  pbVar10 = &DAT_100b7778;
  pbVar9 = &DAT_100b7768;
  for (sVar11 = 0; sVar11 < 0x10; sVar11 = sVar11 + 8) {
    sVar5 = sVar11 + 1;
    sVar6 = sVar11 + 2;
    bVar1 = (&DAT_100b7778)[sVar5];
    *pbVar9 = *pbVar9 | *pbVar10;
    sVar7 = sVar11 + 3;
    bVar2 = (&DAT_100b7778)[sVar6];
    bVar3 = (&DAT_100b7778)[sVar7];
    (&DAT_100b7768)[sVar5] = (&DAT_100b7768)[sVar5] | bVar1;
    sVar5 = sVar11 + 4;
    sVar8 = sVar11 + 5;
    bVar1 = (&DAT_100b7778)[sVar5];
    bVar4 = (&DAT_100b7778)[sVar8];
    (&DAT_100b7768)[sVar6] = (&DAT_100b7768)[sVar6] | bVar2;
    sVar12 = sVar11 + 6;
    sVar6 = sVar11 + 7;
    bVar2 = (&DAT_100b7778)[sVar12];
    pbVar10 = pbVar10 + 8;
    (&DAT_100b7768)[sVar7] = (&DAT_100b7768)[sVar7] | bVar3;
    bVar3 = (&DAT_100b7778)[sVar6];
    pbVar9 = pbVar9 + 8;
    (&DAT_100b7768)[sVar5] = (&DAT_100b7768)[sVar5] | bVar1;
    (&DAT_100b7768)[sVar8] = (&DAT_100b7768)[sVar8] | bVar4;
    (&DAT_100b7768)[sVar12] = (&DAT_100b7768)[sVar12] | bVar2;
    (&DAT_100b7768)[sVar6] = (&DAT_100b7768)[sVar6] | bVar3;
  }
  *(undefined1 *)(local_3c + 0x53e8) = 1;
  return;
}


// ==== .DoNetGameSetupDialog @ 10014910 ====

undefined2
.debug::_DoNetGameSetupDialog(char *param_1,short *param_2,undefined2 *param_3,undefined1 *param_4)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong uVar3;
  short sVar4;
  undefined2 uVar5;
  ulonglong uVar6;
  uint local_16c;
  short local_140;
  undefined1 auStack_13e [2];
  undefined4 local_13c;
  undefined4 local_138 [2];
  undefined1 auStack_130 [8];
  byte local_128 [296];
  
  uVar5 = 0;
  sVar4 = 1;
  uVar6 = 0;
  _UseArrowCursor();
  .glue::GetPort(&local_13c);
  uVar3 = .glue::NewModalFilterUPP(*(undefined4 *)(local_16c - 0x72b8));
  if ((uVar3 != 0) && (uVar6 = _OpenThisDialog(), uVar6 != 0)) {
    _PutDlgString(uVar6,10,param_1,1);
    .glue::GetDialogItem(uVar6,1,auStack_13e,local_138,auStack_130);
    if (*param_1 == '\0') {
      .glue::HiliteControl(local_138[0],0xff);
    }
    else {
      .glue::HiliteControl(local_138[0],0);
    }
    .glue::GetDialogItem(uVar6,3,auStack_13e,local_138,auStack_130);
    if (*param_1 == '\0') {
      .glue::HiliteControl(local_138[0],0xff);
      uVar1 = (ulonglong)local_16c;
    }
    else {
      .glue::HiliteControl(local_138[0],0);
      uVar1 = (ulonglong)local_16c;
    }
    while (iVar2 = (int)uVar1, sVar4 != 0) {
      .glue::ModalDialog(uVar3,&local_140);
      uVar1 = (ulonglong)local_16c;
      sVar4 = _DoDialogItem(uVar6,local_140);
    }
    sVar4 = _GetDlgChkRadio(uVar6,0xb);
    if (sVar4 != 0) {
      *param_4 = 1;
    }
    _GetDlgString(uVar6,10,local_128);
    if (0x3f < local_128[0]) {
      local_128[0] = 0x3f;
    }
    if (local_128[0] == 0) {
      local_140 = 2;
    }
    if (local_140 == 1) {
      *param_2 = *(short *)(iVar2 + -0x6ea4) + -5;
      *param_3 = 1;
      _PL_strcpy(param_1,local_128);
      uVar5 = 1;
    }
    else if (local_140 == 3) {
      *param_2 = *(short *)(iVar2 + -0x6ea4) + -5;
      *param_3 = 2;
      _PL_strcpy(param_1,local_128);
      uVar5 = 1;
    }
    else {
      *param_2 = -1;
      uVar5 = 0;
      *param_3 = 0xffff;
      *param_4 = 0;
    }
  }
  if ((uVar6 & 0xffffffff) != 0) {
    _CloseThisDialog(uVar6);
  }
  if ((uVar3 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar3);
  }
  .glue::SetPort(local_13c);
  return uVar5;
}


// ==== .MyFilter @ 10014ba0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyFilter(undefined8 param_1,ushort *param_2,undefined2 *param_3)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  short sVar6;
  int iVar4;
  uint uVar5;
  undefined8 uVar7;
  int local_15c;
  short local_130 [2];
  undefined4 local_12c;
  undefined1 auStack_128 [8];
  char local_120 [288];
  
  uVar7 = 0;
  bVar2 = false;
  uVar1 = *param_2;
  uVar5 = *(uint *)(param_2 + 1);
  if (uVar1 == 6) {
    uVar3 = .glue::GetDialogWindow();
    if (uVar5 == uVar3) {
      _DoDialogUpdate(param_1);
      *param_3 = 0;
      uVar7 = 1;
    }
    goto LAB_10014e18;
  }
  if (5 < uVar1) {
    if ((uVar1 == 8) && (uVar3 = .glue::GetDialogWindow(), uVar5 == uVar3)) {
      _DoDialogActivate(param_1,param_2[7] & 1);
      *param_3 = 0;
    }
    goto LAB_10014e18;
  }
  if (uVar1 != 3) {
    if ((uVar1 < 3) && (uVar1 != 0)) {
      _DAT_100ab524 = *(undefined4 *)(param_2 + 5);
      .glue::GlobalToLocal(&DAT_100ab524);
      *(uint *)(local_15c + -0x6ea8) = (uint)param_2[7];
      uVar7 = _CheckUserItems(*(undefined4 *)(local_15c + -0x6eac),param_3);
    }
    goto LAB_10014e18;
  }
  uVar5 = uVar5 & 0xff;
  if ((uVar5 == 0xd) || (uVar5 == 3)) {
    *param_3 = 1;
    uVar7 = 1;
    bVar2 = true;
    goto LAB_10014e18;
  }
  if ((param_2[7] & 0x100) == 0) goto LAB_10014e18;
  if (uVar5 == 0x58) {
LAB_10014d38:
    sVar6 = _TextSelected(param_1);
    if (sVar6 != 0) {
      .glue::DialogCut(param_1);
      .glue::TEToScrap();
    }
  }
  else if (uVar5 < 0x58) {
    if (uVar5 != 0x42) {
      if (uVar5 < 0x42) {
        if (uVar5 == 0x2e) {
          *param_3 = 2;
          bVar2 = true;
        }
        else if ((0x2d < uVar5) && (0x40 < uVar5)) {
LAB_10014dc4:
          sVar6 = .glue::GetDialogKeyboardFocusItem(param_1);
          if (-1 < sVar6) {
            uVar7 = .glue::GetDialogKeyboardFocusItem(param_1);
            .glue::SelectDialogItemText(param_1,uVar7,0,0x7fff);
          }
          *param_3 = 0;
        }
      }
      else {
        if (uVar5 == 0x56) goto LAB_10014d90;
        if ((uVar5 < 0x56) && (uVar5 < 0x44)) {
LAB_10014d64:
          sVar6 = _TextSelected(param_1);
          if (sVar6 != 0) {
            .glue::DialogCopy(param_1);
            .glue::TEToScrap();
          }
        }
      }
    }
  }
  else if (uVar5 == 0x76) {
LAB_10014d90:
    iVar4 = _CanPaste(1,0x54455854);
    if (iVar4 != 0) {
      .glue::TEFromScrap();
      .glue::DialogPaste(param_1);
    }
  }
  else if (uVar5 < 0x76) {
    if (uVar5 != 0x62) {
      if (uVar5 < 0x62) {
        if (0x60 < uVar5) goto LAB_10014dc4;
      }
      else if (uVar5 < 100) goto LAB_10014d64;
    }
  }
  else if (uVar5 == 0x78) goto LAB_10014d38;
  uVar7 = 1;
LAB_10014e18:
  _GetDlgString(param_1,10,local_120);
  .glue::GetDialogItem(param_1,1,local_130,&local_12c,auStack_128);
  if (local_120[0] == '\0') {
    .glue::HiliteControl(local_12c,0xff);
  }
  else {
    .glue::HiliteControl(local_12c,0);
  }
  .glue::GetDialogItem(param_1,3,local_130,&local_12c,auStack_128);
  if (local_120[0] == '\0') {
    .glue::HiliteControl(local_12c,0xff);
  }
  else {
    .glue::HiliteControl(local_12c,0);
  }
  if ((bVar2) &&
     (.glue::GetDialogItem(param_1,*param_3,local_130,&local_12c,auStack_128), local_130[0] == 4)) {
    iVar4 = .glue::TickCount();
    .glue::HiliteControl(local_12c,1);
    do {
      uVar5 = .glue::TickCount();
    } while (uVar5 < iVar4 + 7U);
  }
  return uVar7;
}


// ==== .CanPaste @ 10014f60 ====

undefined8 .debug::_CanPaste(void)

{
  return 0;
}


// ==== .CheckUserItems @ 10014fa0 ====

undefined8 .debug::_CheckUserItems(void)

{
  return 0;
}


// ==== .DoDialogUpdate @ 10014fd0 ====

void .debug::_DoDialogUpdate(undefined8 param_1)

{
  undefined8 uVar1;
  undefined4 local_20 [8];
  
  .glue::GetPort(local_20);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  _FrameDefault(param_1,1,1);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_20[0]);
  return;
}


// ==== .DoDialogActivate @ 100150b0 ====

void .debug::_DoDialogActivate(void)

{
  .glue::GetDialogPort();
  .glue::SetPort();
  return;
}


// ==== .OpenThisDialog @ 10015100 ====

longlong .debug::_OpenThisDialog(void)

{
  longlong lVar1;
  int local_4c;
  undefined1 auStack_20 [32];
  
  .glue::GetPort(auStack_20);
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  lVar1 = .glue::GetNewDialog(0x7d3,0,0xffffffffffffffff);
  if (lVar1 == 0) {
    .glue::SysBeep(1);
    lVar1 = 0;
  }
  else {
    .glue::GetDialogPort();
    .glue::SetPort();
    _PutDlgChkRadio(lVar1,6,0);
    _PutDlgChkRadio(lVar1,7,0);
    _PutDlgChkRadio(lVar1,8,1);
    _PutDlgChkRadio(lVar1,9,0);
    _PutDlgChkRadio(lVar1,0xb,1);
    *(undefined2 *)(local_4c + -0x6ea4) = 8;
    .glue::GetDialogWindow(lVar1);
    .glue::ShowWindow();
  }
  return lVar1;
}


// ==== .CloseThisDialog @ 10015230 ====

void .debug::_CloseThisDialog(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposeDialog();
  }
  return;
}


// ==== .DoDialogItem @ 10015280 ====

undefined2 .debug::_DoDialogItem(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  undefined2 uVar4;
  int local_4c;
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  uVar4 = 1;
  bVar1 = false;
  sVar2 = (short)param_2;
  if ((sVar2 < 1) || (0xb < sVar2)) {
    uVar4 = 1;
  }
  else {
    .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
    if (local_20[0] < 9) {
      if (local_20[0] == 4) {
        if (sVar2 == 2) {
          uVar4 = 0;
        }
        else if (sVar2 < 2) {
          if (0 < sVar2) {
            uVar4 = 0;
            bVar1 = true;
          }
        }
        else if (sVar2 < 4) {
          uVar4 = 0;
          bVar1 = true;
        }
      }
      else if (3 < local_20[0]) {
        if (local_20[0] == 6) {
          if (((sVar2 < 10) && (5 < sVar2)) && (sVar2 != *(short *)(local_4c + -0x6ea4))) {
            sVar3 = .glue::GetControlValue(local_1c);
            .glue::SetControlValue(local_1c,sVar3 == 0);
            .glue::GetDialogItem
                      (param_1,*(undefined2 *)(local_4c + -0x6ea4),local_20,&local_1c,auStack_18);
            .glue::SetControlValue(local_1c,0);
            *(short *)(local_4c + -0x6ea4) = sVar2;
            .glue::GetDialogItem(param_1,0xb,local_20,&local_1c,auStack_18);
            if (*(short *)(local_4c + -0x6ea4) == 8) {
              .glue::HiliteControl(local_1c,0);
            }
            else {
              .glue::HiliteControl(local_1c,0xff);
            }
          }
        }
        else if ((local_20[0] < 6) && (sVar2 == 0xb)) {
          sVar2 = .glue::GetControlValue(local_1c);
          .glue::SetControlValue(local_1c,sVar2 == 0);
        }
      }
    }
    if (bVar1) {
      uVar4 = _AnyBadValues(param_1);
    }
  }
  return uVar4;
}


// ==== .AnyBadValues @ 100154e0 ====

undefined8 .debug::_AnyBadValues(void)

{
  return 0;
}


// ==== .DoHostListDialog @ 1001ffc0 ====

undefined2 .debug::_DoHostListDialog(void)

{
  ulonglong uVar1;
  int iVar2;
  ulonglong uVar3;
  short sVar4;
  undefined2 uVar5;
  ulonglong uVar6;
  uint local_6c;
  short local_40;
  undefined1 local_3e [2];
  undefined4 local_3c [2];
  uint local_34 [13];
  
  uVar5 = 0;
  sVar4 = 1;
  uVar6 = 0;
  .glue::GetPort(local_3c);
  uVar3 = .glue::NewModalFilterUPP(*(undefined4 *)(local_6c - 0x7280));
  uVar1 = (ulonglong)local_6c;
  if (uVar3 != 0) {
    if (DAT_100b76b8 == 0) {
      _ErrorTerminate(0xffffffffffffffff,s_The_preferences_object_doesn_t_e_100afbd8);
    }
    else {
      _OpenIPPrefs__8GDCPrefsFv();
    }
    uVar6 = _OpenThisDialog__Fv();
    if (uVar6 != 0) {
      DAT_100b7a30 = (undefined4)uVar6;
      _CheckPrevNextHilites(0,0,1);
      while (iVar2 = (int)uVar1, sVar4 != 0) {
        .glue::ModalDialog(uVar3,&local_40);
        uVar1 = (ulonglong)local_6c;
        sVar4 = _DoDialogItem__FP15OpaqueDialogPtrs(uVar6,local_40);
      }
      DAT_100b7a30 = 0;
      _StopListeningToGameServer__7NetGameFv(*(undefined4 *)(iVar2 + 0x53f4));
      if (local_40 == 1) {
        if (*(short *)(iVar2 + -0x6e92) == 0x11) {
          .glue::LGetCell(&DAT_100b78d1,local_3e,(ulonglong)DAT_100b7a2c << 0x10,DAT_100b7a00);
        }
        else {
          .glue::LGetCell(&DAT_100b78d1,local_3e,(ulonglong)DAT_100b79fc << 0x10,DAT_100b79d0);
        }
        DAT_100b78d0 = 0xff;
        local_34[0] = .glue::Get1Resource(0x67727a48,1000);
        if (local_34[0] != 0) {
          .glue::RemoveResource();
          .glue::DisposeHandle(local_34[0]);
          local_34[0] = 0;
        }
        sVar4 = .glue::PtrToHand(&DAT_100b78d0,local_34,(ulonglong)DAT_100b78d0 + 1);
        if ((sVar4 == 0) && (local_34[0] != 0)) {
          .glue::AddResource(local_34[0],0x67727a48,1000,&DAT_100afbfe);
          .glue::WriteResource(local_34[0]);
        }
        _p2cstr(&DAT_100b78d0);
        uVar5 = 1;
      }
    }
  }
  if (DAT_100b76b8 == 0) {
    _ErrorTerminate(0xffffffffffffffff,s_The_preferences_object_doesn_t_e_100afbd8);
  }
  else {
    _CloseIPPrefs__8GDCPrefsFv();
  }
  if ((uVar6 & 0xffffffff) != 0) {
    _CloseThisDialog__FP15OpaqueDialogPtr(uVar6);
  }
  if ((uVar3 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar3);
  }
  .glue::SetPort(local_3c[0]);
  return uVar5;
}


// ==== .MyFilterHD @ 10020250 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyFilterHD(undefined8 param_1,undefined2 *param_2,undefined2 *param_3)

{
  bool bVar1;
  undefined4 uVar2;
  undefined **ppuVar4;
  undefined **ppuVar3;
  undefined **ppuVar5;
  uint uVar6;
  char cVar10;
  short sVar9;
  int iVar7;
  uint uVar8;
  undefined8 uVar11;
  undefined **local_16c;
  short local_140 [2];
  undefined4 local_13c;
  undefined1 auStack_138 [4];
  undefined1 auStack_134 [4];
  undefined1 auStack_130 [8];
  undefined1 auStack_128 [296];
  
  ppuVar4 = &_toc;
  ppuVar3 = &_toc;
  uVar11 = 0;
  bVar1 = false;
  uVar8 = *(uint *)(param_2 + 1);
  ppuVar5 = &_toc;
  switch(*param_2) {
  case 0:
    uVar2 = *(undefined4 *)(param_2 + 5);
    .glue::GlobalToLocal(auStack_138);
    sVar9 = .glue::FindDialogItem(param_1,uVar2);
    if ((sVar9 == -1) && (*(short *)((int)local_16c + -0x6e96) != -1)) {
      *(undefined2 *)((int)local_16c + -0x6e96) = 0xffff;
      .glue::GetIndString(auStack_128,0x4b0,0x13);
      ppuVar5 = local_16c;
      _PutDlgString__FP15OpaqueDialogPtriPUci(param_1,9,auStack_128,0);
    }
    else {
      ppuVar5 = local_16c;
      if (sVar9 != *(short *)((int)local_16c + -0x6e96)) {
        *(short *)((int)local_16c + -0x6e96) = sVar9;
        .glue::GetIndString(auStack_128,0x4b0,sVar9 + 1);
        _PutDlgString__FP15OpaqueDialogPtriPUci(param_1,9,auStack_128,0);
      }
    }
    break;
  case 1:
  case 2:
    _DAT_100ab544 = param_2[5];
    uRam100ab546 = param_2[6];
    .glue::GlobalToLocal();
    local_16c[-0x1ba4] = (undefined *)(uint)(ushort)param_2[7];
    ppuVar5 = local_16c;
    uVar11 = _CheckUserItems__F5PointPs(local_16c[-0x1ba3],param_3);
    break;
  case 3:
    uVar8 = uVar8 & 0xff;
    if ((uVar8 == 0xd) || (uVar8 == 3)) {
      .glue::SetPt(auStack_134,0,0);
      cVar10 = .glue::LGetSelect(1,auStack_134,local_16c[0x158c]);
      ppuVar5 = local_16c;
      if (cVar10 != '\0') {
        *param_3 = 1;
        uVar11 = 1;
        bVar1 = true;
      }
      break;
    }
    if ((param_2[7] & 0x100) == 0) break;
    if (uVar8 == 0x58) {
LAB_100204f0:
      sVar9 = _TextSelected(param_1);
      ppuVar3 = ppuVar4;
      if (sVar9 != 0) {
        .glue::DialogCut(param_1);
        .glue::TEToScrap();
        ppuVar3 = local_16c;
      }
    }
    else if (uVar8 < 0x58) {
      if (uVar8 != 0x42) {
        if (uVar8 < 0x42) {
          if (uVar8 == 0x2e) {
            *param_3 = 5;
            bVar1 = true;
          }
          else if ((0x2d < uVar8) && (0x40 < uVar8)) {
LAB_1002057c:
            sVar9 = .glue::GetDialogKeyboardFocusItem(param_1);
            if (-1 < sVar9) {
              uVar11 = .glue::GetDialogKeyboardFocusItem(param_1);
              .glue::SelectDialogItemText(param_1,uVar11,0,0x7fff);
            }
            *param_3 = 0;
            ppuVar3 = local_16c;
          }
        }
        else {
          if (uVar8 == 0x56) goto LAB_10020548;
          if ((uVar8 < 0x56) && (uVar8 < 0x44)) {
LAB_1002051c:
            sVar9 = _TextSelected(param_1);
            ppuVar3 = ppuVar4;
            if (sVar9 != 0) {
              .glue::DialogCopy(param_1);
              .glue::TEToScrap();
              ppuVar3 = local_16c;
            }
          }
        }
      }
    }
    else if (uVar8 == 0x76) {
LAB_10020548:
      iVar7 = _CanPaste(1,0x54455854);
      ppuVar3 = ppuVar4;
      if (iVar7 != 0) {
        .glue::TEFromScrap();
        .glue::DialogPaste(param_1);
        ppuVar3 = local_16c;
      }
    }
    else if (uVar8 < 0x76) {
      if (uVar8 != 0x62) {
        if (uVar8 < 0x62) {
          if (0x60 < uVar8) goto LAB_1002057c;
        }
        else if (uVar8 < 100) goto LAB_1002051c;
      }
    }
    else if (uVar8 == 0x78) goto LAB_100204f0;
    uVar11 = 1;
    ppuVar5 = ppuVar3;
    break;
  case 6:
    uVar6 = .glue::GetDialogWindow();
    if (uVar8 == uVar6) {
      ppuVar5 = local_16c;
      _DoDialogUpdate__FP15OpaqueDialogPtr(param_1);
      *param_3 = 0;
      uVar11 = 1;
    }
    else {
      ppuVar5 = local_16c;
      if (uVar8 != 0) {
        .glue::BeginUpdate(uVar8);
        .glue::EndUpdate(uVar8);
      }
    }
    break;
  case 8:
    uVar6 = .glue::GetDialogWindow();
    ppuVar5 = local_16c;
    if (uVar8 == uVar6) {
      _DoDialogActivate__FP15OpaqueDialogPtri(param_1,param_2[7] & 1);
      *param_3 = 0;
    }
  }
  if ((bVar1) &&
     (.glue::GetDialogItem(param_1,*param_3,local_140,&local_13c,auStack_130), ppuVar5 = local_16c,
     local_140[0] == 4)) {
    iVar7 = .glue::TickCount();
    .glue::HiliteControl(local_13c,1);
    do {
      uVar8 = .glue::TickCount();
    } while (uVar8 < iVar7 + 7U);
  }
  if (ppuVar5[0x14fd] != (undefined *)0x0) {
    _CheckNetGame__7NetGameFv();
  }
  return uVar11;
}


// ==== .CheckUserItems__F5PointPs @ 10020680 ====

undefined8 .debug::_CheckUserItems__F5PointPs(void)

{
  return 0;
}


// ==== .DoDialogUpdate__FP15OpaqueDialogPtr @ 100206c0 ====

void .debug::_DoDialogUpdate__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined1 uVar4;
  undefined8 uVar3;
  int local_5c;
  undefined4 local_30 [12];
  
  .glue::GetPort(local_30);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  _FrameDefault(param_1,1,1);
  .glue::FrameRect(&DAT_100b7a04);
  .glue::GetDialogPort(param_1);
  uVar1 = .glue::GetPortTextFont();
  .glue::GetDialogPort(param_1);
  uVar2 = .glue::GetPortTextSize();
  .glue::GetDialogPort(param_1);
  uVar4 = .glue::GetPortTextFace();
  .glue::TextFont(3);
  .glue::TextSize(9);
  .glue::TextFace(0);
  uVar3 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar3,0);
  if (*(short *)(local_5c + -0x6e92) == 0x11) {
    .glue::LUpdate(0,DAT_100b7a00);
  }
  else {
    .glue::LUpdate(0,*(undefined4 *)(local_5c + 0x5600));
  }
  .glue::TextFont(uVar1);
  .glue::TextSize(uVar2);
  .glue::TextFace(uVar4);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_30[0]);
  return;
}


// ==== .DoDialogActivate__FP15OpaqueDialogPtri @ 100208a0 ====

void .debug::_DoDialogActivate__FP15OpaqueDialogPtri(undefined8 param_1,undefined1 param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined1 uVar3;
  int local_3c;
  
  .glue::GetDialogPort();
  .glue::SetPort();
  .glue::GetDialogPort(param_1);
  uVar1 = .glue::GetPortTextFont();
  .glue::GetDialogPort(param_1);
  uVar2 = .glue::GetPortTextSize();
  .glue::GetDialogPort(param_1);
  uVar3 = .glue::GetPortTextFace();
  .glue::TextFont(3);
  .glue::TextSize(9);
  .glue::TextFace(0);
  .glue::LActivate(param_2,*(undefined4 *)(local_3c + 0x5630));
  .glue::TextFont(uVar1);
  .glue::TextSize(uVar2);
  .glue::TextFace(uVar3);
  return;
}


// ==== .OpenThisDialog__Fv @ 100209e0 ====

longlong .debug::_OpenThisDialog__Fv(void)

{
  ulonglong uVar1;
  longlong lVar2;
  int iVar3;
  uint local_14c;
  undefined4 local_120 [2];
  undefined1 auStack_118 [280];
  
  .glue::GetPort(local_120);
  .glue::SetGDevice(*(undefined4 *)(local_14c + 0x6738));
  lVar2 = .glue::GetNewDialog(0x3e9,0,0xffffffffffffffff);
  if (lVar2 == 0) {
    .glue::SysBeep(1);
    lVar2 = 0;
  }
  else {
    .glue::GetDialogPort();
    .glue::SetPort();
    uVar1 = (ulonglong)local_14c;
    iVar3 = _BuildList__FP15OpaqueDialogPtriiP8UserListUc(lVar2,4,0x10,uVar1 + 0x5630,1);
    if ((iVar3 == 0) ||
       (iVar3 = _BuildList__FP15OpaqueDialogPtriiP8UserListUc(lVar2,0xe,0x10,uVar1 + 0x5600,0),
       iVar3 == 0)) {
      _CloseThisDialog__FP15OpaqueDialogPtr(lVar2);
      .glue::SetPort(local_120[0]);
      lVar2 = 0;
    }
    else {
      .glue::OTInetHostToString(DAT_100b7a38,auStack_118);
      _c2pstr(auStack_118);
      _PutDlgString__FP15OpaqueDialogPtriPUci(lVar2,0xd,auStack_118,0);
      .glue::OTSetSynchronous(DAT_100b77c8);
      iVar3 = .glue::OTInetAddressToName(DAT_100b77c8,DAT_100b7a38,auStack_118);
      .glue::OTSetAsynchronous(DAT_100b77c8);
      uVar1 = (ulonglong)local_14c;
      if (iVar3 == 0) {
        _c2pstr(auStack_118);
        iVar3 = (int)uVar1;
        _PutDlgString__FP15OpaqueDialogPtriPUci(lVar2,0xc,auStack_118,0);
      }
      else {
        _PutDlgString__FP15OpaqueDialogPtriPUci(lVar2,0xc,uVar1 - 0x27c5,0);
        iVar3 = (int)uVar1;
      }
      *(undefined2 *)(iVar3 + -0x6e92) = 0x11;
      _PutDlgChkRadio(lVar2,0x11,1);
      _PutDlgChkRadio(lVar2,0x12,0);
      .glue::HideDialogItem(lVar2,0xe);
      .glue::HideDialogItem(lVar2,0xf);
      .glue::HideDialogItem(lVar2,0x10);
      .glue::GetDialogWindow(lVar2);
      .glue::ShowWindow();
    }
  }
  return lVar2;
}


// ==== .CheckPrevNextHilites @ 10020c20 ====

void .debug::_CheckPrevNextHilites(undefined2 param_1,char param_2,char param_3)

{
  undefined1 auStack_20 [4];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  if (DAT_100b7a30 != 0) {
    DAT_100ab53c = param_1;
    .glue::GetDialogItem(DAT_100b7a30,0xf,auStack_20,&local_1c,auStack_18);
    if (param_2 == '\0') {
      .glue::HiliteControl(local_1c,0xff);
    }
    else {
      .glue::HiliteControl(local_1c,0);
    }
    .glue::GetDialogItem(DAT_100b7a30,0x10,auStack_20,&local_1c,auStack_18);
    if (param_3 == '\0') {
      .glue::HiliteControl(local_1c,0xff);
    }
    else {
      .glue::HiliteControl(local_1c,0);
    }
  }
  return;
}


// ==== .CloseThisDialog__FP15OpaqueDialogPtr @ 10020d30 ====

void .debug::_CloseThisDialog__FP15OpaqueDialogPtr(longlong param_1)

{
  if (param_1 != 0) {
    if (DAT_100b7a00 != 0) {
      .glue::LDispose();
      DAT_100b7a00 = 0;
    }
    if (DAT_100b79d0 != 0) {
      .glue::LDispose();
      DAT_100b79d0 = 0;
    }
    .glue::DisposeDialog(param_1);
  }
  return;
}


// ==== .AddNewGameDesc @ 10020df0 ====

void .debug::_AddNewGameDesc(undefined8 param_1,undefined1 *param_2)

{
  ulonglong uVar1;
  ushort uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined1 uVar6;
  int iVar5;
  undefined4 local_130;
  undefined1 local_128;
  undefined1 auStack_127 [295];
  
  if (DAT_100b7a30 != 0) {
    .glue::GetDialogPort();
    uVar3 = .glue::GetPortTextFont();
    .glue::GetDialogPort(DAT_100b7a30);
    uVar4 = .glue::GetPortTextSize();
    .glue::GetDialogPort(DAT_100b7a30);
    uVar6 = .glue::GetPortTextFace();
    .glue::TextFont(3);
    .glue::TextSize(9);
    .glue::TextFace(0);
    .glue::OTSetSynchronous(DAT_100b77c8);
    iVar5 = .glue::OTInetAddressToName(DAT_100b77c8,param_1,&local_128);
    .glue::OTSetAsynchronous(DAT_100b77c8);
    if (iVar5 != 0) {
      .glue::OTInetHostToString(param_1,&local_128);
    }
    _c2pstr(&local_128);
    .glue::LAddRow(1,DAT_100b79fe,DAT_100b79d0);
    uVar2 = DAT_100b79fe;
    uVar1 = (ulonglong)DAT_100b79fe;
    DAT_100b79fe = DAT_100b79fe + 1;
    .glue::LSetCell(auStack_127,local_128,uVar1 << 0x10,DAT_100b79d0);
    local_130 = CONCAT22(uVar2,1);
    .glue::LSetCell(param_2 + 1,*param_2,local_130,DAT_100b79d0);
    .glue::TextFont(uVar3);
    .glue::TextSize(uVar4);
    .glue::TextFace(uVar6);
  }
  return;
}


// ==== .AddNewEntry @ 10020fb0 ====

void .debug::_AddNewEntry
               (undefined8 param_1,undefined1 *param_2,undefined1 *param_3,char param_4,
               undefined1 *param_5)

{
  ulonglong uVar1;
  ushort uVar2;
  short sVar6;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined1 uVar7;
  char cVar8;
  longlong lVar5;
  int local_7c;
  undefined1 auStack_50 [4];
  undefined1 local_4c [4];
  undefined1 local_48 [4];
  undefined4 local_44;
  undefined1 auStack_3c [4];
  undefined1 auStack_38 [56];
  
  sVar6 = _DoEnterNewAddressDialog(param_2,param_3);
  if (sVar6 != 0) {
    .glue::GetDialogPort(param_1);
    uVar3 = .glue::GetPortTextFont();
    .glue::GetDialogPort(param_1);
    uVar4 = .glue::GetPortTextSize();
    .glue::GetDialogPort(param_1);
    uVar7 = .glue::GetPortTextFace();
    .glue::TextFont(3);
    .glue::TextSize(9);
    .glue::TextFace(0);
    cVar8 = .glue::LSearch(param_2 + 1,*param_2,0,local_4c,DAT_100b7a00);
    if (cVar8 != '\0') {
      .glue::LDelRow(1,0,DAT_100b7a00);
      DAT_100b7a2e = DAT_100b7a2e - 1;
      if (0 < DAT_100b7a2c) {
        DAT_100b7a2c = 0;
      }
    }
    lVar5 = .glue::Get1NamedResource(0x53545220,param_2);
    if (lVar5 != 0) {
      .glue::RemoveResource();
      .glue::DisposeHandle(lVar5);
    }
    if (param_4 != '\0') {
      cVar8 = .glue::LSearch(param_5 + 1,*param_5,0,local_48,DAT_100b7a00);
      if (cVar8 != '\0') {
        .glue::LDelRow(1,0,DAT_100b7a00);
        DAT_100b7a2e = DAT_100b7a2e - 1;
        if (0 < DAT_100b7a2c) {
          DAT_100b7a2c = 0;
        }
      }
      lVar5 = .glue::Get1NamedResource(0x53545220,param_5);
      if (lVar5 != 0) {
        .glue::RemoveResource();
        .glue::DisposeHandle(lVar5);
      }
    }
    .glue::LAddRow(1,DAT_100b7a2e,DAT_100b7a00);
    uVar2 = DAT_100b7a2e;
    uVar1 = (ulonglong)DAT_100b7a2e;
    DAT_100b7a2e = DAT_100b7a2e + 1;
    .glue::LSetCell(param_2 + 1,*param_2,uVar1 << 0x10,DAT_100b7a00);
    local_44 = CONCAT22(uVar2,1);
    .glue::LSetCell(param_3 + 1,*param_3,local_44,DAT_100b7a00);
    .glue::TextFont(uVar3);
    .glue::TextSize(uVar4);
    .glue::TextFace(uVar7);
    if (*(int *)(local_7c + 0x52e8) == 0) {
      _ErrorTerminate(0xffffffffffffffff,local_7c + -0x27f8);
    }
    else {
      _AddHostToPrefs__8GDCPrefsFPUcPUc(*(int *)(local_7c + 0x52e8),param_2,param_3);
    }
    .glue::LSetSelect(1,(ulonglong)(ushort)(DAT_100b7a2e - 1) << 0x10,DAT_100b7a00);
    _CheckList__FP8UserList(&DAT_100b7a00);
    .glue::GetDialogItem(param_1,4,auStack_50,auStack_3c,auStack_38);
    uVar3 = .glue::GetDialogWindow(param_1);
    .glue::InvalWindowRect(uVar3,auStack_38);
  }
  return;
}


// ==== .EditEntry @ 10021310 ====

void .debug::_EditEntry(undefined8 param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  char cVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  longlong lVar6;
  undefined1 local_320 [4];
  undefined4 local_31c;
  undefined1 local_318;
  undefined1 auStack_317 [251];
  undefined4 uStack_21c;
  undefined1 local_218;
  undefined1 auStack_217 [251];
  undefined4 uStack_11c;
  undefined1 local_118 [280];
  
  lVar6 = 0x20;
  puVar4 = (undefined4 *)(PTR_DAT_100ab13c + -4);
  puVar5 = &local_31c;
  do {
    puVar2 = puVar4 + 1;
    puVar4 = puVar4 + 2;
    uVar1 = *puVar4;
    puVar5[1] = *puVar2;
    puVar5 = puVar5 + 2;
    *puVar5 = uVar1;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  lVar6 = 0x20;
  puVar5 = &uStack_21c;
  puVar4 = (undefined4 *)(PTR_DAT_100ab138 + -4);
  do {
    puVar2 = puVar4 + 1;
    puVar4 = puVar4 + 2;
    uVar1 = *puVar4;
    puVar5[1] = *puVar2;
    puVar5 = puVar5 + 2;
    *puVar5 = uVar1;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  lVar6 = 0x20;
  puVar4 = &uStack_11c;
  do {
    puVar4[1] = 0;
    puVar4 = puVar4 + 2;
    *puVar4 = 0;
    lVar6 = lVar6 + -1;
  } while (lVar6 != 0);
  cVar3 = .glue::LGetSelect(1,&local_31c,DAT_100b7a00);
  if (cVar3 != '\0') {
    .glue::LGetCell(auStack_317,local_320,0,DAT_100b7a00);
    .glue::LGetCell(auStack_217,local_320,1,DAT_100b7a00);
    FUN_1009d960(local_118,&local_318,0x100);
    _AddNewEntry(param_1,&local_318,&local_218,1,local_118);
  }
  return;
}


// ==== .SendNextRequest__Fv @ 10021480 ====

void .debug::_SendNextRequest__Fv(void)

{
  ulonglong uVar1;
  longlong lVar2;
  uint local_3c;
  
  uVar1 = ZEXT48(&_toc);
  _CheckList__FP8UserList(&DAT_100b79d0);
  lVar2 = (longlong)DAT_100b79fe;
  while( true ) {
    if ((short)lVar2 < 1) break;
    lVar2 = lVar2 + -1;
    .glue::LDelRow(1,lVar2,DAT_100b79d0);
    uVar1 = (ulonglong)local_3c;
  }
  DAT_100b79fe = 0;
  DAT_100b79fc = 0;
  _RequestGameDescriptions__7NetGameFss
            (*(undefined4 *)((int)uVar1 + 0x53f4),*(undefined2 *)((int)uVar1 + -0x6e94),10);
  return;
}


// ==== .DoDialogItem__FP15OpaqueDialogPtrs @ 10021540 ====

/* WARNING: Removing unreachable block (ram,0x10021be4) */

undefined8 .debug::_DoDialogItem__FP15OpaqueDialogPtrs(undefined8 param_1,undefined8 param_2)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  short sVar4;
  char cVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  short sVar8;
  longlong lVar9;
  int local_27c;
  short local_250 [2];
  undefined1 auStack_24c [4];
  undefined4 local_248 [2];
  undefined4 local_240;
  undefined1 auStack_23c [4];
  undefined1 auStack_238 [8];
  undefined1 auStack_230 [4];
  undefined4 auStack_22c [64];
  undefined4 auStack_12c [75];
  
  puVar6 = (undefined4 *)(PTR_DAT_100ab134 + -4);
  lVar9 = 0x20;
  puVar7 = auStack_22c;
  do {
    puVar2 = puVar6 + 1;
    puVar6 = puVar6 + 2;
    uVar1 = *puVar6;
    puVar7[1] = *puVar2;
    puVar7 = puVar7 + 2;
    *puVar7 = uVar1;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  lVar9 = 0x20;
  puVar7 = auStack_12c;
  puVar6 = (undefined4 *)(PTR_DAT_100ab130 + -4);
  do {
    puVar2 = puVar6 + 1;
    puVar6 = puVar6 + 2;
    uVar1 = *puVar6;
    puVar7[1] = *puVar2;
    puVar7 = puVar7 + 2;
    *puVar7 = uVar1;
    lVar9 = lVar9 + -1;
  } while (lVar9 != 0);
  sVar8 = (short)param_2;
  if ((0 < sVar8) && (sVar8 < 0x13)) {
    .glue::GetDialogItem(param_1,param_2,local_250,local_248,auStack_238);
    if (local_250[0] < 9) {
      if (local_250[0] == 4) {
        if ((uint)(int)sVar8 < 0x11) {
                    /* WARNING: Could not recover jumptable at 0x10021664. Too many branches */
                    /* WARNING: Treating indirect jump as call */
          uVar3 = (**(code **)(local_27c + -0x283c + sVar8 * 4))();
          return uVar3;
        }
      }
      else if (local_250[0] < 4) {
        if (local_250[0] == 0) {
          if (sVar8 == 0xe) {
            cVar5 = .glue::LClick(*(undefined4 *)(local_27c + -0x6e8c),
                                  *(uint *)(local_27c + -0x6e90) & 0xffff,DAT_100b79d0);
            if (cVar5 == '\0') {
              _CheckList__FP8UserList(&DAT_100b79d0);
            }
          }
          else if ((sVar8 < 0xe) && (sVar8 == 4)) {
            cVar5 = .glue::LClick(*(undefined4 *)(local_27c + -0x6e8c),
                                  *(uint *)(local_27c + -0x6e90) & 0xffff,DAT_100b7a00);
            if (cVar5 == '\0') {
              _CheckList__FP8UserList(&DAT_100b7a00);
            }
            else {
              _EditEntry(param_1);
            }
          }
        }
      }
      else if ((((local_250[0] == 6) && (sVar8 < 0x13)) && (0x10 < sVar8)) &&
              (sVar8 != *(short *)(local_27c + -0x6e92))) {
        sVar4 = .glue::GetControlValue(local_248[0]);
        .glue::SetControlValue(local_248[0],sVar4 == 0);
        .glue::GetDialogItem
                  (param_1,*(undefined2 *)(local_27c + -0x6e92),local_250,local_248,auStack_238);
        .glue::SetControlValue(local_248[0],0);
        *(short *)(local_27c + -0x6e92) = sVar8;
        if (sVar8 == 0x11) {
          .glue::HideDialogItem(param_1,0xe);
          .glue::HideDialogItem(param_1,0xf);
          .glue::HideDialogItem(param_1,0x10);
          .glue::ShowDialogItem(param_1,4);
          .glue::ShowDialogItem(param_1,2);
          .glue::ShowDialogItem(param_1,3);
          .glue::ShowDialogItem(param_1,6);
        }
        else {
          .glue::HideDialogItem(param_1,4);
          .glue::HideDialogItem(param_1,2);
          .glue::HideDialogItem(param_1,3);
          .glue::HideDialogItem(param_1,6);
          .glue::ShowDialogItem(param_1,0xe);
          .glue::ShowDialogItem(param_1,0xf);
          .glue::ShowDialogItem(param_1,0x10);
          _CheckPrevNextHilites(0,0,1);
          _SendNextRequest__Fv();
        }
      }
    }
    .glue::SetPt(auStack_23c,0,0);
    if (*(short *)(local_27c + -0x6e92) == 0x11) {
      cVar5 = .glue::LGetSelect(1,auStack_23c,DAT_100b7a00);
    }
    else {
      cVar5 = .glue::LGetSelect(1,auStack_23c,DAT_100b79d0);
    }
    .glue::GetDialogItem(param_1,1,auStack_24c,&local_240,auStack_230);
    if (cVar5 == '\0') {
      .glue::HiliteControl(local_240,0xff);
    }
    else {
      .glue::HiliteControl(local_240,0);
    }
    if (*(short *)(local_27c + -0x6e92) == 0x11) {
      .glue::GetDialogItem(param_1,2,auStack_24c,&local_240,auStack_230);
      if (cVar5 == '\0') {
        .glue::HiliteControl(local_240,0xff);
      }
      else {
        .glue::HiliteControl(local_240,0);
      }
      .glue::GetDialogItem(param_1,6,auStack_24c,&local_240,auStack_230);
      if (cVar5 == '\0') {
        .glue::HiliteControl(local_240,0xff);
      }
      else {
        .glue::HiliteControl(local_240,0);
      }
    }
  }
  return 1;
}


// ==== .AnyBadValues__FP15OpaqueDialogPtr @ 10021c40 ====

undefined8 .debug::_AnyBadValues__FP15OpaqueDialogPtr(void)

{
  return 0;
}


// ==== .PutDlgString__FP15OpaqueDialogPtriPUci @ 10021c80 ====

void .debug::_PutDlgString__FP15OpaqueDialogPtriPUci
               (undefined8 param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  .glue::SetDialogItemText(local_1c,param_3);
  if (local_20[0] == 0x10) {
    .glue::SelectDialogItemText
              (param_1,param_2,
               ~((short)((ushort)((uint)-(int)param_4 >> 0x10) |
                        (ushort)((ulonglong)param_4 >> 0x10)) >> 0xf) & 0x7fff,0x7fff);
  }
  uVar1 = .glue::GetDialogWindow(param_1);
  .glue::InvalWindowRect(uVar1,auStack_18);
  return;
}


// ==== .GetLengthList__FP8UserList @ 10021d80 ====

undefined2 .debug::_GetLengthList__FP8UserList(undefined4 *param_1)

{
  if (param_1 == &DAT_100b7a00) {
    DAT_100b7a2e = .glue::Count1Resources(0x53545220);
  }
  else {
    *(undefined2 *)((int)param_1 + 0x2e) = 0;
  }
  return *(undefined2 *)((int)param_1 + 0x2e);
}


// ==== .GetCellData__FP8UserListsPs @ 10021e10 ====

void .debug::_GetCellData__FP8UserListsPs(undefined4 *param_1,short param_2)

{
  ushort uVar1;
  undefined4 *puVar2;
  undefined1 auStack_120 [4];
  undefined4 local_11c;
  undefined1 auStack_118 [8];
  undefined1 local_110;
  undefined1 auStack_10f [271];
  
  puVar2 = (undefined4 *).glue::Get1IndResource(0x53545220,param_2 + 1);
  if (puVar2 != (undefined4 *)0x0) {
    .glue::HLock();
    uVar1 = *(ushort *)(param_1 + 10);
    local_11c = CONCAT22(uVar1,1);
    .glue::LSetCell((undefined1 *)*puVar2 + 1,*(undefined1 *)*puVar2,local_11c,*param_1);
    local_11c = (uint)uVar1 << 0x10;
    .glue::GetResInfo(puVar2,auStack_120,auStack_118,&local_110);
    .glue::LSetCell(auStack_10f,local_110,local_11c,*param_1);
    .glue::HUnlock(puVar2);
  }
  return;
}


// ==== .BuildList__FP15OpaqueDialogPtriiP8UserListUc @ 10021f10 ====

ulonglong .debug::_BuildList__FP15OpaqueDialogPtriiP8UserListUc
                    (undefined8 param_1,undefined2 param_2,undefined8 param_3,uint *param_4,
                    char param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined1 uVar5;
  undefined8 uVar3;
  int *piVar4;
  char cVar6;
  longlong lVar7;
  undefined1 auStack_50 [2];
  undefined1 auStack_4e [2];
  undefined1 auStack_4c [4];
  undefined1 local_48 [8];
  undefined2 local_40;
  undefined2 local_3e;
  undefined2 local_3c;
  short local_3a;
  
  .glue::GetDialogPort();
  uVar1 = .glue::GetPortTextFont();
  .glue::GetDialogPort(param_1);
  uVar2 = .glue::GetPortTextSize();
  .glue::GetDialogPort(param_1);
  uVar5 = .glue::GetPortTextFace();
  .glue::TextFont(3);
  .glue::TextSize(9);
  .glue::TextFace(0);
  .glue::GetDialogItem(param_1,param_2,auStack_4e,auStack_4c,&local_40);
  *(undefined2 *)(param_4 + 1) = local_40;
  *(undefined2 *)((int)param_4 + 6) = local_3e;
  *(undefined2 *)(param_4 + 2) = local_3c;
  *(short *)((int)param_4 + 10) = local_3a;
  .glue::InsetRect(param_4 + 1,0xffffffffffffffff,0xffffffffffffffff);
  .glue::SetDialogItem(param_1,param_2,0,0,param_4 + 1);
  *(undefined2 *)(param_4 + 3) = local_40;
  *(undefined2 *)((int)param_4 + 0xe) = local_3e;
  *(undefined2 *)(param_4 + 4) = local_3c;
  *(short *)((int)param_4 + 0x12) = local_3a;
  *(short *)((int)param_4 + 0xe) = local_3a + -0xf;
  *(undefined2 *)(param_4 + 5) = local_40;
  *(undefined2 *)((int)param_4 + 0x16) = local_3e;
  *(undefined2 *)(param_4 + 6) = local_3c;
  *(short *)((int)param_4 + 0x1a) = local_3a + -0xf;
  .glue::SetRect(param_4 + 7,0,0,2,0);
  *(undefined2 *)(param_4 + 9) = 0;
  *(short *)((int)param_4 + 0x26) =
       (short)(((int)*(short *)((int)param_4 + 0x1a) - (int)*(short *)((int)param_4 + 0x16)) / 2);
  uVar3 = .glue::GetDialogWindow(param_1);
  piVar4 = (int *).glue::LNew(param_4 + 5,param_4 + 7,param_4[9],0,uVar3,0,0,0);
  *param_4 = (uint)piVar4;
  if (piVar4 != (int *)0x0) {
    *(undefined1 *)(*piVar4 + 0x24) = 0x80;
    _GetLengthList__FP8UserList(param_4);
    .glue::LAddRow(*(undefined2 *)((int)param_4 + 0x2e),0,*param_4);
    for (lVar7 = 0; (short)lVar7 < *(short *)((int)param_4 + 0x2e); lVar7 = lVar7 + 1) {
      *(undefined2 *)((int)param_4 + 0x2a) = 0;
      *(short *)(param_4 + 10) = (short)lVar7;
      _GetCellData__FP8UserListsPs(param_4,lVar7,auStack_50);
    }
    *(undefined2 *)(param_4 + 10) = 0;
    *(undefined2 *)(param_4 + 0xb) = 0;
    if (((param_5 != '\0') && (DAT_100b78d0 != '\0')) &&
       (cVar6 = .glue::LSearch(&DAT_100b78d1,DAT_100b78d0,0,local_48,*param_4), cVar6 != '\0')) {
      *(undefined2 *)(param_4 + 0xb) = 0;
    }
    _CheckList__FP8UserList(param_4);
    .glue::EraseRect(param_4 + 5);
    uVar3 = .glue::GetDialogWindow(param_1);
    .glue::InvalWindowRect(uVar3,param_4 + 1);
    .glue::LSetDrawingMode(1,*param_4);
  }
  .glue::TextFont(uVar1);
  .glue::TextSize(uVar2);
  .glue::TextFace(uVar5);
  return (-(ulonglong)*param_4 & 0xffffffff | (ulonglong)*param_4) >> 0x1f;
}


// ==== .CheckList__FP8UserList @ 10022260 ====

void .debug::_CheckList__FP8UserList(undefined4 *param_1)

{
  ushort uVar1;
  char cVar2;
  undefined4 local_20;
  
  uVar1 = *(ushort *)(param_1 + 0xb);
  .glue::LSetSelect(0,(ulonglong)uVar1 << 0x10,*param_1);
  local_20 = CONCAT22(uVar1,1);
  .glue::LSetSelect(0,local_20,*param_1);
  cVar2 = .glue::LGetSelect(1,&local_20,*param_1);
  if (cVar2 != '\0') {
    *(undefined2 *)(param_1 + 0xb) = 0;
  }
  uVar1 = *(ushort *)(param_1 + 0xb);
  .glue::LSetSelect(1,(ulonglong)uVar1 << 0x10,*param_1);
  local_20 = CONCAT22(uVar1,1);
  .glue::LSetSelect(1,local_20,*param_1);
  .glue::LAutoScroll(*param_1);
  return;
}


// ==== .DoEnterNewAddressDialog @ 10022370 ====

bool .debug::_DoEnterNewAddressDialog(undefined8 param_1,undefined8 param_2)

{
  ulonglong uVar1;
  short sVar2;
  bool bVar3;
  ulonglong uVar4;
  int local_5c;
  short local_30 [2];
  undefined4 local_2c [11];
  
  bVar3 = false;
  sVar2 = 1;
  uVar4 = 0;
  .glue::GetPort(local_2c);
  uVar1 = .glue::NewModalFilterUPP(*(undefined4 *)(local_5c + -0x7278));
  if ((uVar1 != 0) && (uVar4 = _OpenThisDialog__FPUcPUc(param_1,param_2), uVar4 != 0)) {
    while (sVar2 != 0) {
      .glue::ModalDialog(uVar1,local_30);
      sVar2 = _DoDialogItem__FP15OpaqueDialogPtrs(uVar4,local_30[0]);
    }
    bVar3 = local_30[0] == 1;
    if (bVar3) {
      _GetDlgString__FP15OpaqueDialogPtriPUc(uVar4,5,param_1);
      _GetDlgString__FP15OpaqueDialogPtriPUc(uVar4,6,param_2);
    }
  }
  if ((uVar4 & 0xffffffff) != 0) {
    _CloseThisDialog__FP15OpaqueDialogPtr(uVar4);
  }
  if ((uVar1 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar1);
  }
  .glue::SetPort(local_2c[0]);
  return bVar3;
}


// ==== .MyFilter @ 100224b0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyFilter(undefined8 param_1,ushort *param_2,undefined2 *param_3)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  short sVar6;
  int iVar4;
  uint uVar5;
  undefined8 uVar7;
  int local_5c;
  short local_30 [2];
  undefined4 local_2c;
  undefined1 auStack_28 [40];
  
  uVar7 = 0;
  bVar2 = false;
  uVar1 = *param_2;
  uVar5 = *(uint *)(param_2 + 1);
  if (uVar1 == 6) {
    uVar3 = .glue::GetDialogWindow();
    if (uVar5 == uVar3) {
      _DoDialogUpdate__FP15OpaqueDialogPtr(param_1);
      *param_3 = 0;
      uVar7 = 1;
    }
    goto LAB_10022730;
  }
  if (5 < uVar1) {
    if ((uVar1 == 8) && (uVar3 = .glue::GetDialogWindow(), uVar5 == uVar3)) {
      _DoDialogActivate__FP15OpaqueDialogPtri(param_1,param_2[7] & 1);
      *param_3 = 0;
    }
    goto LAB_10022730;
  }
  if (uVar1 != 3) {
    if ((uVar1 < 3) && (uVar1 != 0)) {
      _DAT_100ab54c = param_2[5];
      uRam100ab54e = param_2[6];
      .glue::GlobalToLocal();
      *(uint *)(local_5c + -0x6e88) = (uint)param_2[7];
      uVar7 = _CheckUserItems__F5PointPs(*(undefined4 *)(local_5c + -0x6e84),param_3);
    }
    goto LAB_10022730;
  }
  uVar5 = uVar5 & 0xff;
  if ((uVar5 == 0xd) || (uVar5 == 3)) {
    *param_3 = 1;
    uVar7 = 1;
    bVar2 = true;
    goto LAB_10022730;
  }
  if ((param_2[7] & 0x100) == 0) goto LAB_10022730;
  if (uVar5 == 0x58) {
LAB_10022650:
    sVar6 = _TextSelected(param_1);
    if (sVar6 != 0) {
      .glue::DialogCut(param_1);
      .glue::TEToScrap();
    }
  }
  else if (uVar5 < 0x58) {
    if (uVar5 != 0x42) {
      if (uVar5 < 0x42) {
        if (uVar5 == 0x2e) {
          *param_3 = 2;
          bVar2 = true;
        }
        else if ((0x2d < uVar5) && (0x40 < uVar5)) {
LAB_100226dc:
          sVar6 = .glue::GetDialogKeyboardFocusItem(param_1);
          if (-1 < sVar6) {
            uVar7 = .glue::GetDialogKeyboardFocusItem(param_1);
            .glue::SelectDialogItemText(param_1,uVar7,0,0x7fff);
          }
          *param_3 = 0;
        }
      }
      else {
        if (uVar5 == 0x56) goto LAB_100226a8;
        if ((uVar5 < 0x56) && (uVar5 < 0x44)) {
LAB_1002267c:
          sVar6 = _TextSelected(param_1);
          if (sVar6 != 0) {
            .glue::DialogCopy(param_1);
            .glue::TEToScrap();
          }
        }
      }
    }
  }
  else if (uVar5 == 0x76) {
LAB_100226a8:
    iVar4 = _CanPaste(1,0x54455854);
    if (iVar4 != 0) {
      .glue::TEFromScrap();
      .glue::DialogPaste(param_1);
    }
  }
  else if (uVar5 < 0x76) {
    if (uVar5 != 0x62) {
      if (uVar5 < 0x62) {
        if (0x60 < uVar5) goto LAB_100226dc;
      }
      else if (uVar5 < 100) goto LAB_1002267c;
    }
  }
  else if (uVar5 == 0x78) goto LAB_10022650;
  uVar7 = 1;
LAB_10022730:
  if ((bVar2) &&
     (.glue::GetDialogItem(param_1,*param_3,local_30,&local_2c,auStack_28), local_30[0] == 4)) {
    iVar4 = .glue::TickCount();
    .glue::HiliteControl(local_2c,1);
    do {
      uVar5 = .glue::TickCount();
    } while (uVar5 < iVar4 + 7U);
  }
  return uVar7;
}


// ==== .CheckUserItems__F5PointPs @ 100227d0 ====

undefined8 .debug::_CheckUserItems__F5PointPs(void)

{
  return 0;
}


// ==== .DoDialogUpdate__FP15OpaqueDialogPtr @ 10022810 ====

void .debug::_DoDialogUpdate__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined8 uVar1;
  undefined4 local_20 [8];
  
  .glue::GetPort(local_20);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  _FrameDefault(param_1,1,1);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_20[0]);
  return;
}


// ==== .DoDialogActivate__FP15OpaqueDialogPtri @ 10022900 ====

void .debug::_DoDialogActivate__FP15OpaqueDialogPtri(void)

{
  .glue::GetDialogPort();
  .glue::SetPort();
  return;
}


// ==== .OpenThisDialog__FPUcPUc @ 10022970 ====

longlong .debug::_OpenThisDialog__FPUcPUc(undefined8 param_1,undefined8 param_2)

{
  longlong lVar1;
  int local_4c;
  undefined1 auStack_20 [32];
  
  .glue::GetPort(auStack_20);
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  lVar1 = .glue::GetNewDialog(0x3f2,0,0xffffffffffffffff);
  if (lVar1 == 0) {
    .glue::SysBeep(1);
    lVar1 = 0;
  }
  else {
    .glue::GetDialogPort();
    .glue::SetPort();
    _PutDlgString__FP15OpaqueDialogPtriPUci(lVar1,6,param_2,0);
    _PutDlgString__FP15OpaqueDialogPtriPUci(lVar1,5,param_1,1);
    .glue::GetDialogWindow(lVar1);
    .glue::ShowWindow();
  }
  return lVar1;
}


// ==== .CloseThisDialog__FP15OpaqueDialogPtr @ 10022a80 ====

void .debug::_CloseThisDialog__FP15OpaqueDialogPtr(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposeDialog();
  }
  return;
}


// ==== .DoDialogItem__FP15OpaqueDialogPtrs @ 10022af0 ====

undefined2 .debug::_DoDialogItem__FP15OpaqueDialogPtrs(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  int iVar2;
  short sVar3;
  undefined2 uVar4;
  short local_260 [2];
  undefined1 auStack_25c [4];
  undefined1 auStack_258 [8];
  undefined1 auStack_250 [256];
  undefined1 auStack_150 [336];
  
  bVar1 = false;
  uVar4 = 1;
  sVar3 = (short)param_2;
  if ((sVar3 < 1) || (7 < sVar3)) {
    uVar4 = 1;
  }
  else {
    .glue::GetDialogItem(param_1,param_2,local_260,auStack_25c,auStack_258);
    if (((local_260[0] != 0x10) && (local_260[0] < 0x10)) && (local_260[0] == 4)) {
      if (sVar3 == 2) {
        uVar4 = 0;
      }
      else if ((sVar3 < 2) && (0 < sVar3)) {
        uVar4 = 0;
        bVar1 = true;
        _GetDlgString__FP15OpaqueDialogPtriPUc(param_1,5,auStack_250);
        .glue::ParamText(auStack_250,&DAT_100afc28,&DAT_100afc28,&DAT_100afc28);
        _p2cstr(auStack_250);
        .glue::OTSetSynchronous(DAT_100b77c8);
        iVar2 = .glue::OTInetStringToAddress(DAT_100b77c8,auStack_250,auStack_150);
        .glue::OTSetAsynchronous(DAT_100b77c8);
        if ((iVar2 != 0) && (sVar3 = .glue::CautionAlert(0x5dd,0), sVar3 != 1)) {
          uVar4 = 1;
          bVar1 = false;
        }
      }
    }
    if (bVar1) {
      uVar4 = _AnyBadValues__FP15OpaqueDialogPtr(param_1);
    }
  }
  return uVar4;
}


// ==== .AnyBadValues__FP15OpaqueDialogPtr @ 10022cb0 ====

undefined8 .debug::_AnyBadValues__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined1 auStack_110 [272];
  
  _GetDlgString__FP15OpaqueDialogPtriPUc(param_1,5,auStack_110);
  _GetDlgString__FP15OpaqueDialogPtriPUc(param_1,6,auStack_110);
  return 0;
}


// ==== .PutDlgString__FP15OpaqueDialogPtriPUci @ 10022d30 ====

void .debug::_PutDlgString__FP15OpaqueDialogPtriPUci
               (undefined8 param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined8 uVar1;
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  .glue::SetDialogItemText(local_1c,param_3);
  if (local_20[0] == 0x10) {
    .glue::SelectDialogItemText
              (param_1,param_2,
               ~((short)((ushort)((uint)-(int)param_4 >> 0x10) |
                        (ushort)((ulonglong)param_4 >> 0x10)) >> 0xf) & 0x7fff,0x7fff);
  }
  uVar1 = .glue::GetDialogWindow(param_1);
  .glue::InvalWindowRect(uVar1,auStack_18);
  return;
}


// ==== .GetDlgString__FP15OpaqueDialogPtriPUc @ 10022e30 ====

ulonglong .debug::_GetDlgString__FP15OpaqueDialogPtriPUc
                    (undefined8 param_1,undefined2 param_2,byte *param_3)

{
  short local_20 [2];
  undefined4 local_1c;
  undefined1 auStack_18 [24];
  
  .glue::GetDialogItem(param_1,param_2,local_20,&local_1c,auStack_18);
  if (local_20[0] == 0x10) {
    .glue::GetDialogItemText(local_1c,param_3);
  }
  else {
    *param_3 = 0;
  }
  return (-(ulonglong)*param_3 & 0xffffffff) >> 0x1f;
}


// ==== .HandleEndpointEventsUDP @ 10023a20 ====

/* WARNING: Removing unreachable block (ram,0x10023ba0) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void .debug::_HandleEndpointEventsUDP(int param_1,int param_2)

{
  bool bVar1;
  int iVar4;
  int iVar5;
  short sVar7;
  int iVar6;
  undefined8 uVar2;
  char cVar8;
  ulonglong uVar3;
  undefined1 local_60 [8];
  undefined1 auStack_58 [4];
  undefined4 local_54;
  undefined1 local_48 [28];
  undefined4 local_2c;
  
  bVar1 = false;
  if (param_1 == 0) {
    return;
  }
  if (param_2 != 0x200) {
    if (param_2 < 0x200) {
      if (param_2 != 0x20) {
        if (param_2 < 0x20) {
          if (param_2 != 8) {
            if (param_2 < 8) {
              if (param_2 != 3) {
                if (param_2 < 3) {
                  if (0 < param_2) goto LAB_10023dac;
                }
                else {
                  iVar6 = param_1;
                  if (param_2 < 5) {
                    do {
                      iVar4 = _GetBuffer__20OTInternetConnectionFv(param_1);
                      iVar5 = .glue::OTRcvUData(*(undefined4 *)(param_1 + 0x18),local_48,local_60);
                      if (iVar5 == -0xc56) {
                        iVar4 = .glue::OTLook(*(undefined4 *)(param_1 + 0x18));
                        if (iVar4 == 0x80) {
                          bVar1 = true;
                        }
                        else {
                          iVar5 = .glue::OTGetEndpointState(*(undefined4 *)(param_1 + 0x18));
                          if ((iVar4 == -0xc53) && (iVar5 == 7)) {
                            bVar1 = true;
                          }
                          if (iVar5 == 2) {
                            bVar1 = true;
                          }
                        }
                      }
                      else if (iVar5 < -0xc56) {
                        if (iVar5 == -0xc5a) {
                          bVar1 = true;
                        }
                      }
                      else if (iVar5 == 0) {
                        sVar7 = _GetClassType__9GDCObjectFv(param_1);
                        if (((sVar7 == 0x75) &&
                            (iVar6 = _GetListenConnection__18IPDirectConnectionFv(param_1),
                            iVar6 != 0)) && (sVar7 = _GetObjectID__9GDCObjectFv(), sVar7 == -1)) {
                          iVar6 = 0;
                        }
                        if ((param_1 != 0) && (iVar6 != 0)) {
                          iVar5 = _GetRecievedAddressPtr__20OTInternetConnectionFv(iVar6);
                          uVar2 = _GetRecievedAddressPtr__20OTInternetConnectionFv(param_1);
                          FUN_1009d960(auStack_58,iVar4,0x10);
                          if ((*(int *)(iVar5 + 4) == 0) ||
                             (sVar7 = _GetClassType__9GDCObjectFv(iVar6), sVar7 == 0x76)) {
                            FUN_1009d960(uVar2,auStack_58,0x10);
                          }
                          else {
                            cVar8 = _IsListening__20OTInternetConnectionFv(param_1);
                            if (cVar8 != '\0') {
                              FUN_1009d960(uVar2,auStack_58,0x10);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
                              FUN_100a3200(param_1);
                              _SetConnectionOpen__13NetConnectionFUc(param_1,1);
                            }
                          }
                          iVar5 = FUN_1009dcb0(uVar2,auStack_58,0x10);
                          if (iVar5 == 0) {
                            if (*(char *)(iVar4 + 0x11) == '\x03') {
                              *(undefined4 *)(iVar4 + 0x5c) = local_54;
                            }
                            uVar3 = _GetQueue__20OTInternetConnectionFv(param_1);
                            if ((uVar3 & 0xffffffff) != 0) {
                              _otq_put__FP5otq_tPUcUl(uVar3,iVar4 + 0x10,local_2c);
                            }
                          }
                        }
                      }
                    } while (!bVar1);
                    return;
                  }
                }
              }
            }
            else if (param_2 == 0x10) goto LAB_10023dac;
LAB_10023dbc:
            _DAT_100ab554 = _DAT_100ab554 + 1;
            return;
          }
        }
        else if (param_2 != 0x80) {
          if (param_2 < 0x80) {
            if (param_2 == 0x40) {
              _HandleErrorUDERR__FP9TEndpoint(*(undefined4 *)(param_1 + 0x18));
              return;
            }
          }
          else if (param_2 == 0x100) goto LAB_10023dac;
          goto LAB_10023dbc;
        }
      }
    }
    else if (param_2 != 0x2000) {
      if (param_2 < 0x2000) {
        if (param_2 != 0x800) {
          if (param_2 < 0x800) {
            if (param_2 != 0x400) goto LAB_10023dbc;
          }
          else if (param_2 != 0x1000) goto LAB_10023dbc;
        }
      }
      else if (param_2 < 0x24000003) {
        if (param_2 < 0x20000011) {
          if (param_2 < 0x20000001) goto LAB_10023dbc;
        }
        else if (param_2 < 0x24000001) goto LAB_10023dbc;
      }
      else if (param_2 != 0x26000001) goto LAB_10023dbc;
    }
  }
LAB_10023dac:
  _DAT_100ab558 = _DAT_100ab558 + 1;
  return;
}


// ==== .HandleErrorUDERR__FP9TEndpoint @ 10023e10 ====

void .debug::_HandleErrorUDERR__FP9TEndpoint(undefined8 param_1)

{
  undefined1 auStack_90 [16];
  undefined4 local_80 [2];
  undefined1 *local_78;
  undefined4 local_74;
  undefined1 *local_6c;
  undefined1 auStack_64 [100];
  
  local_78 = auStack_90;
  local_74 = 100;
  local_6c = auStack_64;
  local_80[0] = 0x10;
  .glue::OTRcvUDErr(param_1,local_80);
  return;
}


// ==== .otq_put__FP5otq_tPUcUl @ 10023e90 ====

void .debug::_otq_put__FP5otq_tPUcUl(uint *param_1,undefined8 param_2,ulonglong param_3)

{
  if ((param_1 != (uint *)0x0) &&
     ((param_3 & 0xffffffff) < (0x10000 - (ulonglong)param_1[1] & 0xffffffff))) {
    FUN_1009d960((ulonglong)*param_1 + (ulonglong)param_1[1]);
    param_1[1] = param_1[1] + (int)param_3;
  }
  return;
}


// ==== .otq_get__FP5otq_tPUcUl @ 10023f30 ====

undefined8 .debug::_otq_get__FP5otq_tPUcUl(uint *param_1,undefined8 param_2,ulonglong param_3)

{
  undefined8 uVar1;
  ulonglong uVar2;
  
  if (param_1 == (uint *)0x0) {
    uVar1 = 0xfffffffffffffffc;
  }
  else {
    uVar2 = (ulonglong)param_1[2];
    if (param_1[1] == uVar2) {
      param_1[1] = 0;
      uVar1 = 0xfffffffffffffffe;
      param_1[2] = 0;
    }
    else if ((param_1[1] - uVar2 & 0xffffffff) < (param_3 & 0xffffffff)) {
      uVar1 = 0xfffffffffffffffd;
    }
    else {
      FUN_1009d960(param_2,*param_1 + uVar2);
      uVar1 = 0;
      param_1[2] = param_1[2] + (int)param_3;
    }
  }
  return uVar1;
}


// ==== .otq_create__Fv @ 10024000 ====

int * .debug::_otq_create__Fv(void)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *).glue::NewPtr(0xc);
  if (piVar1 != (int *)0x0) {
    iVar2 = .glue::NewPtr(0x10004);
    *piVar1 = iVar2;
    piVar1[1] = 0;
    piVar1[2] = 0;
    if (iVar2 == 0) {
      .glue::DisposePtr(piVar1);
      piVar1 = (int *)0x0;
    }
  }
  return piVar1;
}


// ==== .otq_destroy__FP5otq_t @ 100240a0 ====

void .debug::_otq_destroy__FP5otq_t(int *param_1)

{
  if (param_1 != (int *)0x0) {
    if (*param_1 != 0) {
      .glue::DisposePtr();
      *param_1 = 0;
    }
    .glue::DisposePtr(param_1);
  }
  return;
}


// ==== .otq_clear__FP5otq_t @ 10024120 ====

void .debug::_otq_clear__FP5otq_t(int param_1)

{
  if (param_1 == 0) {
    return;
  }
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  return;
}


// ==== .__ct__8DataFileFv @ 10048020 ====

undefined4 * .debug::___ct__8DataFileFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0x23c;
  *(undefined2 *)((int)param_1 + 0x52) = 0xffff;
  return param_1;
}


// ==== .__dt__8DataFileFv @ 10048090 ====

undefined4 * .debug::___dt__8DataFileFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1ae0;
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeFileSpec__8DataFileFPUcP6FSSpecP6FSSpec @ 10048130 ====

void .debug::_MakeFileSpec__8DataFileFPUcP6FSSpecP6FSSpec
               (undefined8 param_1,undefined2 *param_2,undefined2 *param_3)

{
  short sVar1;
  undefined8 uVar2;
  undefined1 uStack_1b0;
  undefined1 auStack_1af [3];
  undefined1 auStack_1ac [4];
  undefined1 auStack_1a8 [8];
  undefined1 local_1a0 [60];
  undefined2 local_164;
  undefined4 local_162;
  undefined1 auStack_118 [280];
  
  sVar1 = .glue::GetCurrentProcess(auStack_1a8);
  if (sVar1 == 0) {
    FUN_1009dc40(local_1a0,0,0x3c);
    sVar1 = .glue::GetProcessInformation(auStack_1a8,local_1a0);
    if (sVar1 == 0) {
      sVar1 = .glue::FSMakeFSSpec(local_164,local_162,param_1,param_2);
      if (sVar1 == -0x2b) {
        sVar1 = .glue::FSpDirCreate(param_2,0xffffffffffffffff,auStack_1ac);
      }
      if (sVar1 == 0) {
        .glue::ResolveAliasFile(param_2,1,auStack_1af,&uStack_1b0);
        if (param_3 != (undefined2 *)0x0) {
          *param_3 = *param_2;
          *(undefined4 *)(param_3 + 1) = *(undefined4 *)(param_2 + 1);
          uVar2 = *(undefined8 *)(param_2 + 7);
          *(undefined8 *)(param_3 + 3) = *(undefined8 *)(param_2 + 3);
          *(undefined8 *)(param_3 + 7) = uVar2;
          uVar2 = *(undefined8 *)(param_2 + 0xf);
          *(undefined8 *)(param_3 + 0xb) = *(undefined8 *)(param_2 + 0xb);
          *(undefined8 *)(param_3 + 0xf) = uVar2;
          uVar2 = *(undefined8 *)(param_2 + 0x17);
          *(undefined8 *)(param_3 + 0x13) = *(undefined8 *)(param_2 + 0x13);
          *(undefined8 *)(param_3 + 0x17) = uVar2;
          uVar2 = *(undefined8 *)(param_2 + 0x1f);
          *(undefined8 *)(param_3 + 0x1b) = *(undefined8 *)(param_2 + 0x1b);
          *(undefined8 *)(param_3 + 0x1f) = uVar2;
        }
        _PL_strcpy(auStack_118,&DAT_100b1af8);
        _PL_strcat(auStack_118,param_2 + 3);
        _PL_strcat(auStack_118,s____FILENAME_100b1af9 + 1);
        .glue::FSMakeFSSpec(*param_2,*(undefined4 *)(param_2 + 1),auStack_118,param_2);
      }
    }
  }
  return;
}


// ==== .OpenFile__8DataFileFs @ 10048310 ====

void .debug::_OpenFile__8DataFileFs(longlong param_1,undefined1 param_2)

{
  short sVar1;
  undefined1 uStack_20;
  undefined1 auStack_1f [31];
  
  sVar1 = .glue::ResolveAliasFile(param_1 + 0xc,1,&uStack_20,auStack_1f);
  if (sVar1 == 0) {
    .glue::FSpOpenDF(param_1 + 0xc,param_2,param_1 + 0x52);
  }
  return;
}


// ==== .CloseFile__8DataFileFv @ 100483a0 ====

undefined8 .debug::_CloseFile__8DataFileFv(int param_1)

{
  if (*(short *)(param_1 + 0x52) != -1) {
    .glue::FSClose();
    *(undefined2 *)(param_1 + 0x52) = 0xffff;
  }
  return 0;
}


// ==== .__ct__13SavedGameFileFv @ 10048420 ====

int * .debug::___ct__13SavedGameFileFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__8DataFileFv();
  *param_1 = (int)(ppuVar1 + -0x232);
  param_1[0x15] = 0x44454144;
  param_1[0x16] = 0x42454546;
  *(undefined1 *)(param_1 + 0x17) = 0;
  *(undefined2 *)((int)param_1 + 0x15e) = 0;
  *(undefined2 *)(param_1 + 0x57) = 0;
  return param_1;
}


// ==== .__dt__13SavedGameFileFv @ 100484b0 ====

undefined4 * .debug::___dt__13SavedGameFileFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1b08;
    ___dt__8DataFileFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetPath__13SavedGameFileFPUc @ 10048540 ====

undefined8 .debug::_SetPath__13SavedGameFileFPUc(undefined8 param_1)

{
  _MakeFileSpec__8DataFileFPUcP6FSSpecP6FSSpec(param_1,&DAT_100b7cb0,&DAT_100b7c68);
  return 0;
}


// ==== .WriteSavedGameData__13SavedGameFileFv @ 100485a0 ====

undefined8 .debug::_WriteSavedGameData__13SavedGameFileFv(void)

{
  _ErrorTerminate(0xffffffffffffffff,s_4Override_WriteSavedGameData_to_w_100b1b28);
  return 0;
}


// ==== .ReadSavedGameData__13SavedGameFileFv @ 10048610 ====

undefined8 .debug::_ReadSavedGameData__13SavedGameFileFv(void)

{
  _ErrorTerminate(0xffffffffffffffff,s_4Override_WriteSavedGameData_to_w_100b1b28 + 0x35);
  return 0;
}


// ==== .NewSavedGameFile__13SavedGameFileFPUcs @ 10048680 ====

undefined8
.debug::_NewSavedGameFile__13SavedGameFileFPUcs(int param_1,int param_2,undefined2 param_3)

{
  ulonglong uVar1;
  undefined8 uVar2;
  uint local_4c;
  undefined4 local_20 [8];
  
  _PL_strcpy(param_1 + 0x5c);
  *(undefined2 *)(param_1 + 0x15e) = param_3;
  .glue::GetDateTime(local_20);
  uVar1 = (ulonglong)local_4c;
  if (*(char *)(param_2 + 1) == '.') {
    *(undefined1 *)(param_2 + 1) = 0x40;
  }
  *(undefined1 *)(param_2 + 0x17) = 0;
  _p2cstr(param_2);
  FUN_100a05e0(param_2,uVar1 - 0x840,param_2,local_20[0]);
  _c2pstr(param_2);
  uVar2 = .glue::FSMakeFSSpec(DAT_100b7cb0,DAT_100b7cb2,param_2,param_1 + 0xc);
  if ((short)uVar2 == -0x2b) {
    uVar2 = .glue::FSpCreate(param_1 + 0xc,*(undefined4 *)(param_1 + 0x54),
                             *(undefined4 *)(param_1 + 0x58),0xffffffffffffffff);
    .glue::SecondsToDate(local_20[0],param_1 + 0x160);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(param_1);
  }
  else if ((short)uVar2 == 0) {
    uVar2 = 0xffffffffffffffd0;
  }
  return uVar2;
}


// ==== .GetLastLevel__13SavedGameFileFv @ 10048800 ====

undefined2 .debug::_GetLastLevel__13SavedGameFileFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x15c);
}


// ==== .NextLevel__13SavedGameFileFv @ 10048840 ====

void .debug::_NextLevel__13SavedGameFileFv(int param_1)

{
  *(short *)(param_1 + 0x15c) = *(short *)(param_1 + 0x15c) + 1;
  return;
}


// ==== .ReadSavedGameFile__13SavedGameFileFPUc @ 10048880 ====

void .debug::_ReadSavedGameFile__13SavedGameFileFPUc(longlong param_1,int param_2)

{
  short sVar1;
  
  if (*(char *)(param_2 + 1) == '.') {
    *(undefined1 *)(param_2 + 1) = 0x40;
  }
  sVar1 = .glue::FSMakeFSSpec(DAT_100b7cb0,DAT_100b7cb2,param_2,param_1 + 0xc);
  if (sVar1 == 0) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(param_1);
  }
  return;
}


// ==== .GetPlayerName__13SavedGameFileFPUc @ 10048930 ====

void .debug::_GetPlayerName__13SavedGameFileFPUc(longlong param_1,undefined8 param_2)

{
  _PL_strcpy(param_2,param_1 + 0x5c);
  return;
}


// ==== .GetStartTime__13SavedGameFileFP11DateTimeRec @ 100489a0 ====

void .debug::_GetStartTime__13SavedGameFileFP11DateTimeRec(int param_1,undefined2 *param_2)

{
  *param_2 = *(undefined2 *)(param_1 + 0x160);
  param_2[1] = *(undefined2 *)(param_1 + 0x162);
  param_2[2] = *(undefined2 *)(param_1 + 0x164);
  param_2[3] = *(undefined2 *)(param_1 + 0x166);
  param_2[4] = *(undefined2 *)(param_1 + 0x168);
  param_2[5] = *(undefined2 *)(param_1 + 0x16a);
  param_2[6] = *(undefined2 *)(param_1 + 0x16c);
  return;
}


// ==== .GetLastTime__13SavedGameFileFP11DateTimeRec @ 10048a20 ====

void .debug::_GetLastTime__13SavedGameFileFP11DateTimeRec(int param_1,undefined2 *param_2)

{
  *param_2 = *(undefined2 *)(param_1 + 0x16e);
  param_2[1] = *(undefined2 *)(param_1 + 0x170);
  param_2[2] = *(undefined2 *)(param_1 + 0x172);
  param_2[3] = *(undefined2 *)(param_1 + 0x174);
  param_2[4] = *(undefined2 *)(param_1 + 0x176);
  param_2[5] = *(undefined2 *)(param_1 + 0x178);
  param_2[6] = *(undefined2 *)(param_1 + 0x17a);
  return;
}


// ==== .GetPlayerColor__13SavedGameFileFv @ 10048aa0 ====

undefined2 .debug::_GetPlayerColor__13SavedGameFileFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x15e);
}


// ==== .DisposePixOffsets__Fv @ 1004cba0 ====

void .debug::_DisposePixOffsets__Fv(void)

{
  if (DAT_100b8798 != 0) {
    .glue::DisposePtr();
    DAT_100b8798 = 0;
  }
  return;
}


// ==== .PixMapCopyHFlip__FiiiPUciiiPUc @ 1004cc10 ====

void .debug::_PixMapCopyHFlip__FiiiPUciiiPUc
               (int param_1,undefined8 param_2,int param_3,int param_4,uint param_5,int param_6,
               int param_7,undefined1 *param_8)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  int iVar6;
  ulonglong uVar7;
  uint uVar8;
  
  puVar5 = (undefined1 *)(param_4 + param_1);
  iVar2 = 0;
  do {
    if (param_6 <= iVar2) {
      return;
    }
    uVar8 = param_5 >> 4;
    puVar3 = param_8;
    puVar4 = puVar5;
    uVar1 = param_5;
    if (0xf < (int)param_5) {
      uVar7 = (ulonglong)(param_5 >> 5);
      iVar6 = uVar8 * -0x10;
      if (uVar7 == 0) goto LAB_1004cd64;
      do {
        *puVar3 = puVar4[-1];
        puVar3[1] = puVar4[-2];
        puVar3[2] = puVar4[-3];
        puVar3[3] = puVar4[-4];
        puVar3[4] = puVar4[-5];
        puVar3[5] = puVar4[-6];
        puVar3[6] = puVar4[-7];
        puVar3[7] = puVar4[-8];
        puVar3[8] = puVar4[-9];
        puVar3[9] = puVar4[-10];
        puVar3[10] = puVar4[-0xb];
        puVar3[0xb] = puVar4[-0xc];
        puVar3[0xc] = puVar4[-0xd];
        puVar3[0xd] = puVar4[-0xe];
        puVar3[0xe] = puVar4[-0xf];
        puVar3[0xf] = puVar4[-0x10];
        puVar3[0x10] = puVar4[-0x11];
        puVar3[0x11] = puVar4[-0x12];
        puVar3[0x12] = puVar4[-0x13];
        puVar3[0x13] = puVar4[-0x14];
        puVar3[0x14] = puVar4[-0x15];
        puVar3[0x15] = puVar4[-0x16];
        puVar3[0x16] = puVar4[-0x17];
        puVar3[0x17] = puVar4[-0x18];
        puVar3[0x18] = puVar4[-0x19];
        puVar3[0x19] = puVar4[-0x1a];
        puVar3[0x1a] = puVar4[-0x1b];
        puVar3[0x1b] = puVar4[-0x1c];
        puVar3[0x1c] = puVar4[-0x1d];
        puVar3[0x1d] = puVar4[-0x1e];
        puVar3[0x1e] = puVar4[-0x1f];
        puVar4 = puVar4 + -0x20;
        puVar3[0x1f] = *puVar4;
        puVar3 = puVar3 + 0x20;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
      for (uVar8 = uVar8 & 1; uVar8 != 0; uVar8 = uVar8 - 1) {
LAB_1004cd64:
        *puVar3 = puVar4[-1];
        puVar3[1] = puVar4[-2];
        puVar3[2] = puVar4[-3];
        puVar3[3] = puVar4[-4];
        puVar3[4] = puVar4[-5];
        puVar3[5] = puVar4[-6];
        puVar3[6] = puVar4[-7];
        puVar3[7] = puVar4[-8];
        puVar3[8] = puVar4[-9];
        puVar3[9] = puVar4[-10];
        puVar3[10] = puVar4[-0xb];
        puVar3[0xb] = puVar4[-0xc];
        puVar3[0xc] = puVar4[-0xd];
        puVar3[0xd] = puVar4[-0xe];
        puVar3[0xe] = puVar4[-0xf];
        puVar4 = puVar4 + -0x10;
        puVar3[0xf] = *puVar4;
        puVar3 = puVar3 + 0x10;
      }
      uVar1 = param_5 + iVar6;
    }
    switch(uVar1) {
    case 0xf:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 0xe:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 0xd:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 0xc:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 0xb:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 10:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 9:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 8:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 7:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 6:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 5:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 4:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 3:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 2:
      puVar4 = puVar4 + -1;
      *puVar3 = *puVar4;
      puVar3 = puVar3 + 1;
    case 1:
      *puVar3 = puVar4[-1];
    default:
      puVar5 = puVar5 + param_3;
      param_8 = param_8 + param_7;
      iVar2 = iVar2 + 1;
    }
  } while( true );
}


// ==== .BuildRemapTable__FPUcsPUcP9AnimWorlds @ 1004cf10 ====

void .debug::_BuildRemapTable__FPUcsPUcP9AnimWorlds
               (int param_1,short param_2,int param_3,undefined8 param_4,short param_5)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  short sVar4;
  short local_30 [2];
  short local_2c;
  
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  iVar2 = FUN_100a3200(param_4);
  uVar3 = _GetRowBytes__9OffScreenFv(param_4);
  uVar3 = uVar3 & 0xffff;
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(param_4,0,local_30);
  sVar4 = 0;
  iVar2 = iVar2 + uVar3 * (int)param_5 * ((int)local_2c - (int)local_30[0]);
  if (0 < param_2) {
    if (8 < param_2) {
      for (; sVar4 < (short)(param_2 + -8); sVar4 = sVar4 + 8) {
        bVar1 = *(byte *)(param_1 + sVar4);
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 1));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 2));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 3));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 4));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 5));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 6));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
        bVar1 = *(byte *)(param_1 + (short)(sVar4 + 7));
        *(undefined1 *)(param_3 + (uint)bVar1) =
             *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
      }
    }
    for (; sVar4 < param_2; sVar4 = sVar4 + 1) {
      bVar1 = *(byte *)(param_1 + sVar4);
      *(undefined1 *)(param_3 + (uint)bVar1) =
           *(undefined1 *)((bVar1 & 0xf) * 9 + iVar2 + ((uint)(bVar1 >> 4) * 9 + 2) * uVar3 + 2);
    }
  }
  return;
}


// ==== .InitPixelReMaps__Fv @ 1004d200 ====

void .debug::_InitPixelReMaps__Fv(void)

{
  undefined1 *puVar2;
  ulonglong uVar1;
  undefined1 *puVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  undefined1 *puVar11;
  undefined1 uVar13;
  short sVar12;
  undefined1 local_80 [128];
  
  puVar2 = &DAT_100b7d98;
  puVar4 = &DAT_100b7f98;
  puVar6 = &DAT_100b8198;
  puVar7 = &DAT_100b8298;
  puVar10 = &DAT_100b8598;
  puVar11 = &DAT_100b8698;
  puVar3 = &DAT_100b7e98;
  puVar9 = &DAT_100b8498;
  puVar8 = &DAT_100b8398;
  puVar5 = &DAT_100b8098;
  for (sVar12 = 0; sVar12 < 0x100; sVar12 = sVar12 + 1) {
    uVar13 = (undefined1)sVar12;
    *puVar11 = uVar13;
    puVar11 = puVar11 + 1;
    *puVar10 = uVar13;
    puVar10 = puVar10 + 1;
    *puVar9 = uVar13;
    puVar9 = puVar9 + 1;
    *puVar8 = uVar13;
    puVar8 = puVar8 + 1;
    *puVar7 = uVar13;
    puVar7 = puVar7 + 1;
    *puVar6 = uVar13;
    puVar6 = puVar6 + 1;
    *puVar5 = uVar13;
    puVar5 = puVar5 + 1;
    *puVar4 = uVar13;
    puVar4 = puVar4 + 1;
    *puVar3 = uVar13;
    puVar3 = puVar3 + 1;
    *puVar2 = uVar13;
    puVar2 = puVar2 + 1;
  }
  uVar1 = _NewAnimWorld__9AnimWorldFPcssUc(s_ColorSwatches_PICR_100b20f0,0,0,0);
  if (uVar1 != 0) {
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b8598,uVar1,1);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b8498,uVar1,2);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b8398,uVar1,3);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b8298,uVar1,4);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b8198,uVar1,5);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b8098,uVar1,6);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b7f98,uVar1,7);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b7e98,uVar1,8);
    _BuildRemapTable__FPUcsPUcP9AnimWorlds(local_80,0x2a,&DAT_100b7d98,uVar1,9);
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(uVar1,1);
    }
  }
  return;
}


// ==== .PixMapCopy__FiiiPUciiiPUc @ 1004d480 ====

void .debug::_PixMapCopy__FiiiPUciiiPUc
               (undefined8 param_1,undefined8 param_2,int param_3,undefined8 *param_4,
               longlong param_5,int param_6,int param_7,undefined8 *param_8)

{
  undefined1 uVar1;
  uint uVar2;
  undefined1 *puVar3;
  longlong lVar4;
  int iVar5;
  uint uVar7;
  longlong lVar6;
  int iVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  ulonglong uVar12;
  uint uVar13;
  undefined8 uVar14;
  
  uVar2 = (int)param_5 >> 3;
  param_5 = param_5 + ((ulonglong)uVar2 & 0x1fffffff) * -8;
  for (iVar8 = 0; iVar8 < param_6; iVar8 = iVar8 + 1) {
    uVar13 = uVar2 >> 4;
    puVar10 = param_4;
    puVar11 = param_8;
    uVar7 = uVar2;
    if (0xf < (int)uVar2) {
      uVar12 = (ulonglong)(uVar2 >> 5);
      iVar5 = uVar13 * -0x10;
      puVar9 = param_4;
      if (uVar12 == 0) goto LAB_1004d5e0;
      do {
        *puVar11 = *puVar10;
        puVar11[1] = puVar10[1];
        puVar11[2] = puVar10[2];
        puVar11[3] = puVar10[3];
        puVar11[4] = puVar10[4];
        puVar11[5] = puVar10[5];
        puVar11[6] = puVar10[6];
        puVar11[7] = puVar10[7];
        puVar11[8] = puVar10[8];
        puVar11[9] = puVar10[9];
        puVar11[10] = puVar10[10];
        puVar11[0xb] = puVar10[0xb];
        puVar11[0xc] = puVar10[0xc];
        puVar11[0xd] = puVar10[0xd];
        puVar11[0xe] = puVar10[0xe];
        puVar11[0xf] = puVar10[0xf];
        puVar11[0x10] = puVar10[0x10];
        puVar11[0x11] = puVar10[0x11];
        puVar11[0x12] = puVar10[0x12];
        puVar11[0x13] = puVar10[0x13];
        puVar11[0x14] = puVar10[0x14];
        puVar11[0x15] = puVar10[0x15];
        puVar11[0x16] = puVar10[0x16];
        puVar11[0x17] = puVar10[0x17];
        puVar11[0x18] = puVar10[0x18];
        puVar11[0x19] = puVar10[0x19];
        puVar11[0x1a] = puVar10[0x1a];
        puVar11[0x1b] = puVar10[0x1b];
        puVar11[0x1c] = puVar10[0x1c];
        puVar11[0x1d] = puVar10[0x1d];
        puVar11[0x1e] = puVar10[0x1e];
        puVar9 = puVar10 + 0x1f;
        puVar10 = puVar10 + 0x20;
        puVar11[0x1f] = *puVar9;
        puVar11 = puVar11 + 0x20;
        uVar12 = uVar12 - 1;
      } while (uVar12 != 0);
      for (uVar13 = uVar13 & 1; puVar9 = puVar10, uVar13 != 0; uVar13 = uVar13 - 1) {
LAB_1004d5e0:
        *puVar11 = *puVar9;
        puVar11[1] = puVar9[1];
        puVar11[2] = puVar9[2];
        puVar11[3] = puVar9[3];
        puVar11[4] = puVar9[4];
        puVar11[5] = puVar9[5];
        puVar11[6] = puVar9[6];
        puVar11[7] = puVar9[7];
        puVar11[8] = puVar9[8];
        puVar11[9] = puVar9[9];
        puVar11[10] = puVar9[10];
        puVar11[0xb] = puVar9[0xb];
        puVar11[0xc] = puVar9[0xc];
        puVar11[0xd] = puVar9[0xd];
        puVar11[0xe] = puVar9[0xe];
        puVar10 = puVar9 + 0x10;
        puVar11[0xf] = puVar9[0xf];
        puVar11 = puVar11 + 0x10;
      }
      uVar7 = uVar2 + iVar5;
    }
    switch(uVar7) {
    case 1:
      uVar14 = *puVar10;
      puVar10 = puVar10 + 1;
      *puVar11 = uVar14;
      puVar11 = puVar11 + 1;
      break;
    case 2:
      *puVar11 = *puVar10;
      puVar9 = puVar10 + 1;
      puVar10 = puVar10 + 2;
      puVar11[1] = *puVar9;
      puVar11 = puVar11 + 2;
      break;
    case 3:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar9 = puVar10 + 2;
      puVar10 = puVar10 + 3;
      puVar11[2] = *puVar9;
      puVar11 = puVar11 + 3;
      break;
    case 4:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar9 = puVar10 + 3;
      puVar10 = puVar10 + 4;
      puVar11[3] = *puVar9;
      puVar11 = puVar11 + 4;
      break;
    case 5:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar9 = puVar10 + 4;
      puVar10 = puVar10 + 5;
      puVar11[4] = *puVar9;
      puVar11 = puVar11 + 5;
      break;
    case 6:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar9 = puVar10 + 5;
      puVar10 = puVar10 + 6;
      puVar11[5] = *puVar9;
      puVar11 = puVar11 + 6;
      break;
    case 7:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar9 = puVar10 + 6;
      puVar10 = puVar10 + 7;
      puVar11[6] = *puVar9;
      puVar11 = puVar11 + 7;
      break;
    case 8:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar9 = puVar10 + 7;
      puVar10 = puVar10 + 8;
      puVar11[7] = *puVar9;
      puVar11 = puVar11 + 8;
      break;
    case 9:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar9 = puVar10 + 8;
      puVar10 = puVar10 + 9;
      puVar11[8] = *puVar9;
      puVar11 = puVar11 + 9;
      break;
    case 10:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar11[8] = puVar10[8];
      puVar9 = puVar10 + 9;
      puVar10 = puVar10 + 10;
      puVar11[9] = *puVar9;
      puVar11 = puVar11 + 10;
      break;
    case 0xb:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar11[8] = puVar10[8];
      puVar11[9] = puVar10[9];
      puVar9 = puVar10 + 10;
      puVar10 = puVar10 + 0xb;
      puVar11[10] = *puVar9;
      puVar11 = puVar11 + 0xb;
      break;
    case 0xc:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar11[8] = puVar10[8];
      puVar11[9] = puVar10[9];
      puVar11[10] = puVar10[10];
      puVar9 = puVar10 + 0xb;
      puVar10 = puVar10 + 0xc;
      puVar11[0xb] = *puVar9;
      puVar11 = puVar11 + 0xc;
      break;
    case 0xd:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar11[8] = puVar10[8];
      puVar11[9] = puVar10[9];
      puVar11[10] = puVar10[10];
      puVar11[0xb] = puVar10[0xb];
      puVar9 = puVar10 + 0xc;
      puVar10 = puVar10 + 0xd;
      puVar11[0xc] = *puVar9;
      puVar11 = puVar11 + 0xd;
      break;
    case 0xe:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar11[8] = puVar10[8];
      puVar11[9] = puVar10[9];
      puVar11[10] = puVar10[10];
      puVar11[0xb] = puVar10[0xb];
      puVar11[0xc] = puVar10[0xc];
      puVar9 = puVar10 + 0xd;
      puVar10 = puVar10 + 0xe;
      puVar11[0xd] = *puVar9;
      puVar11 = puVar11 + 0xe;
      break;
    case 0xf:
      *puVar11 = *puVar10;
      puVar11[1] = puVar10[1];
      puVar11[2] = puVar10[2];
      puVar11[3] = puVar10[3];
      puVar11[4] = puVar10[4];
      puVar11[5] = puVar10[5];
      puVar11[6] = puVar10[6];
      puVar11[7] = puVar10[7];
      puVar11[8] = puVar10[8];
      puVar11[9] = puVar10[9];
      puVar11[10] = puVar10[10];
      puVar11[0xb] = puVar10[0xb];
      puVar11[0xc] = puVar10[0xc];
      puVar11[0xd] = puVar10[0xd];
      puVar9 = puVar10 + 0xe;
      puVar10 = puVar10 + 0xf;
      puVar11[0xe] = *puVar9;
      puVar11 = puVar11 + 0xf;
    }
    iVar5 = (int)param_5;
    lVar6 = 0;
    if (0 < iVar5) {
      if ((8 < iVar5) && (uVar12 = (param_5 - 1U & 0xffffffff) >> 3, 0 < iVar5 + -8)) {
        do {
          lVar6 = lVar6 + 8;
          *(undefined1 *)puVar11 = *(undefined1 *)puVar10;
          *(undefined1 *)((int)puVar11 + 1) = *(undefined1 *)((int)puVar10 + 1);
          *(undefined1 *)((int)puVar11 + 2) = *(undefined1 *)((int)puVar10 + 2);
          *(undefined1 *)((int)puVar11 + 3) = *(undefined1 *)((int)puVar10 + 3);
          *(undefined1 *)((int)puVar11 + 4) = *(undefined1 *)((int)puVar10 + 4);
          *(undefined1 *)((int)puVar11 + 5) = *(undefined1 *)((int)puVar10 + 5);
          *(undefined1 *)((int)puVar11 + 6) = *(undefined1 *)((int)puVar10 + 6);
          puVar3 = (undefined1 *)((int)puVar10 + 7);
          puVar10 = puVar10 + 1;
          *(undefined1 *)((int)puVar11 + 7) = *puVar3;
          puVar11 = puVar11 + 1;
          uVar12 = uVar12 - 1;
        } while (uVar12 != 0);
      }
      lVar4 = param_5 - lVar6;
      if ((int)lVar6 < iVar5) {
        do {
          uVar1 = *(undefined1 *)puVar10;
          puVar10 = (undefined8 *)((int)puVar10 + 1);
          *(undefined1 *)puVar11 = uVar1;
          puVar11 = (undefined8 *)((int)puVar11 + 1);
          lVar4 = lVar4 + -1;
        } while (lVar4 != 0);
      }
    }
    param_4 = (undefined8 *)((int)param_4 + param_3);
    param_8 = (undefined8 *)((int)param_8 + param_7);
  }
  return;
}


// ==== .PixMapCopyEven4__FiPUciiiPUc @ 1004dbf0 ====

void .debug::_PixMapCopyEven4__FiPUciiiPUc
               (int param_1,undefined4 *param_2,longlong param_3,int param_4,int param_5,
               undefined4 *param_6)

{
  undefined1 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  uint uVar8;
  longlong lVar7;
  undefined4 *puVar9;
  undefined4 *puVar11;
  undefined4 *puVar12;
  longlong lVar10;
  ulonglong uVar13;
  uint uVar14;
  
  uVar3 = (int)param_3 >> 2;
  param_3 = param_3 + ((ulonglong)uVar3 & 0x3fffffff) * -4;
  iVar6 = 0;
  do {
    if (param_4 <= iVar6) {
      return;
    }
    uVar14 = uVar3 >> 4;
    puVar11 = param_2;
    puVar9 = param_6;
    uVar8 = uVar3;
    if (0xf < (int)uVar3) {
      uVar13 = (ulonglong)(uVar3 >> 5);
      iVar5 = uVar14 * -0x10;
      puVar12 = param_2;
      if (uVar13 == 0) goto LAB_1004dd5c;
      do {
        *puVar9 = *puVar11;
        puVar9[1] = puVar11[1];
        puVar9[2] = puVar11[2];
        puVar9[3] = puVar11[3];
        puVar9[4] = puVar11[4];
        puVar9[5] = puVar11[5];
        puVar9[6] = puVar11[6];
        puVar9[7] = puVar11[7];
        puVar9[8] = puVar11[8];
        puVar9[9] = puVar11[9];
        puVar9[10] = puVar11[10];
        puVar9[0xb] = puVar11[0xb];
        puVar9[0xc] = puVar11[0xc];
        puVar9[0xd] = puVar11[0xd];
        puVar9[0xe] = puVar11[0xe];
        puVar9[0xf] = puVar11[0xf];
        puVar9[0x10] = puVar11[0x10];
        puVar9[0x11] = puVar11[0x11];
        puVar9[0x12] = puVar11[0x12];
        puVar9[0x13] = puVar11[0x13];
        puVar9[0x14] = puVar11[0x14];
        puVar9[0x15] = puVar11[0x15];
        puVar9[0x16] = puVar11[0x16];
        puVar9[0x17] = puVar11[0x17];
        puVar9[0x18] = puVar11[0x18];
        puVar9[0x19] = puVar11[0x19];
        puVar9[0x1a] = puVar11[0x1a];
        puVar9[0x1b] = puVar11[0x1b];
        puVar9[0x1c] = puVar11[0x1c];
        puVar9[0x1d] = puVar11[0x1d];
        puVar9[0x1e] = puVar11[0x1e];
        puVar12 = puVar11 + 0x1f;
        puVar11 = puVar11 + 0x20;
        puVar9[0x1f] = *puVar12;
        puVar9 = puVar9 + 0x20;
        uVar13 = uVar13 - 1;
      } while (uVar13 != 0);
      for (uVar14 = uVar14 & 1; puVar12 = puVar11, uVar14 != 0; uVar14 = uVar14 - 1) {
LAB_1004dd5c:
        *puVar9 = *puVar12;
        puVar9[1] = puVar12[1];
        puVar9[2] = puVar12[2];
        puVar9[3] = puVar12[3];
        puVar9[4] = puVar12[4];
        puVar9[5] = puVar12[5];
        puVar9[6] = puVar12[6];
        puVar9[7] = puVar12[7];
        puVar9[8] = puVar12[8];
        puVar9[9] = puVar12[9];
        puVar9[10] = puVar12[10];
        puVar9[0xb] = puVar12[0xb];
        puVar9[0xc] = puVar12[0xc];
        puVar9[0xd] = puVar12[0xd];
        puVar9[0xe] = puVar12[0xe];
        puVar11 = puVar12 + 0x10;
        puVar9[0xf] = puVar12[0xf];
        puVar9 = puVar9 + 0x10;
      }
      uVar8 = uVar3 + iVar5;
    }
    switch(uVar8) {
    case 0xf:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 0xe:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 0xd:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 0xc:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 0xb:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 10:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 9:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 8:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 7:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 6:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 5:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 4:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 3:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 2:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    case 1:
      uVar2 = *puVar11;
      puVar11 = puVar11 + 1;
      *puVar9 = uVar2;
      puVar9 = puVar9 + 1;
    default:
      iVar5 = (int)param_3;
      lVar10 = 0;
      if (0 < iVar5) {
        if ((8 < iVar5) && (uVar13 = (param_3 - 1U & 0xffffffff) >> 3, 0 < iVar5 + -8)) {
          do {
            lVar10 = lVar10 + 8;
            *(undefined1 *)puVar9 = *(undefined1 *)puVar11;
            *(undefined1 *)((int)puVar9 + 1) = *(undefined1 *)((int)puVar11 + 1);
            *(undefined1 *)((int)puVar9 + 2) = *(undefined1 *)((int)puVar11 + 2);
            *(undefined1 *)((int)puVar9 + 3) = *(undefined1 *)((int)puVar11 + 3);
            *(undefined1 *)(puVar9 + 1) = *(undefined1 *)(puVar11 + 1);
            *(undefined1 *)((int)puVar9 + 5) = *(undefined1 *)((int)puVar11 + 5);
            *(undefined1 *)((int)puVar9 + 6) = *(undefined1 *)((int)puVar11 + 6);
            puVar4 = (undefined1 *)((int)puVar11 + 7);
            puVar11 = puVar11 + 2;
            *(undefined1 *)((int)puVar9 + 7) = *puVar4;
            puVar9 = puVar9 + 2;
            uVar13 = uVar13 - 1;
          } while (uVar13 != 0);
        }
        lVar7 = param_3 - lVar10;
        if ((int)lVar10 < iVar5) {
          do {
            uVar1 = *(undefined1 *)puVar11;
            puVar11 = (undefined4 *)((int)puVar11 + 1);
            *(undefined1 *)puVar9 = uVar1;
            puVar9 = (undefined4 *)((int)puVar9 + 1);
            lVar7 = lVar7 + -1;
          } while (lVar7 != 0);
        }
      }
      param_2 = (undefined4 *)((int)param_2 + param_1 * 2);
      param_6 = (undefined4 *)((int)param_6 + param_5 * 2);
      iVar6 = iVar6 + 2;
    }
  } while( true );
}


// ==== .ScalePixMapTransparent__FiiiPUciiiPUc @ 1004e000 ====

void .debug::_ScalePixMapTransparent__FiiiPUciiiPUc
               (uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6,
               int param_7,uint *param_8)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  uint uVar9;
  uint *puVar10;
  short sVar11;
  int local_6c;
  
  iVar4 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar5 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar3 = 0;
  sVar8 = 0;
  iVar6 = param_4;
  do {
    if ((int)param_6 <= (int)sVar8) {
      return;
    }
    iVar7 = 0;
    puVar10 = param_8;
    for (sVar11 = (short)param_5; 3 < sVar11; sVar11 = sVar11 + -4) {
      uVar9 = *puVar10;
      bVar1 = *(byte *)(iVar6 + (iVar7 >> 0x10));
      if (bVar1 != 0) {
        uVar9 = uVar9 & 0xffffff | (uint)bVar1 << 0x18;
      }
      bVar1 = *(byte *)(iVar6 + (iVar7 + iVar4 >> 0x10));
      iVar7 = iVar7 + iVar4 + iVar4;
      if (bVar1 != 0) {
        uVar9 = uVar9 & 0xff00ffff | (uint)bVar1 << 0x10;
      }
      bVar1 = *(byte *)(iVar6 + (iVar7 >> 0x10));
      iVar7 = iVar7 + iVar4;
      if (bVar1 != 0) {
        uVar9 = uVar9 & 0xffff00ff | (uint)bVar1 << 8;
      }
      bVar1 = *(byte *)(iVar6 + (iVar7 >> 0x10));
      iVar7 = iVar7 + iVar4;
      if (bVar1 != 0) {
        uVar9 = uVar9 & 0xffffff00 | (uint)bVar1;
      }
      *puVar10 = uVar9;
      puVar10 = puVar10 + 1;
    }
    if (sVar11 == 2) {
LAB_1004e1b4:
      cVar2 = *(char *)(iVar6 + (iVar7 >> 0x10));
      iVar7 = iVar7 + iVar4;
      if (cVar2 == '\0') {
        puVar10 = (uint *)((int)puVar10 + 1);
      }
      else {
        *(char *)puVar10 = cVar2;
        puVar10 = (uint *)((int)puVar10 + 1);
      }
LAB_1004e1d8:
      cVar2 = *(char *)(iVar6 + (iVar7 >> 0x10));
      if (cVar2 != '\0') {
        *(char *)puVar10 = cVar2;
      }
    }
    else if (sVar11 < 2) {
      if ((sVar11 != 0) && (-1 < sVar11)) goto LAB_1004e1d8;
    }
    else if (sVar11 < 4) {
      cVar2 = *(char *)(iVar6 + (iVar7 >> 0x10));
      iVar7 = iVar7 + iVar4;
      if (cVar2 == '\0') {
        puVar10 = (uint *)((int)puVar10 + 1);
      }
      else {
        *(char *)puVar10 = cVar2;
        puVar10 = (uint *)((int)puVar10 + 1);
      }
      goto LAB_1004e1b4;
    }
    iVar3 = iVar3 + iVar5;
    param_8 = (uint *)((int)param_8 + param_7);
    iVar6 = param_4 + param_3 * (iVar3 >> 0x10);
    sVar8 = sVar8 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparent1__FiiiPUciiiPUc @ 1004e260 ====

void .debug::_ScalePixMapTransparent1__FiiiPUciiiPUc
               (uint param_1,uint param_2,int param_3,char *param_4,uint param_5,uint param_6,
               int param_7,char *param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  short sVar7;
  short sVar8;
  uint uVar9;
  uint *puVar10;
  int local_6c;
  
  iVar2 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar3 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar1 = 0;
  sVar7 = 0;
  pcVar4 = param_4;
  do {
    if ((int)param_6 <= (int)sVar7) {
      return;
    }
    if (*pcVar4 != '\0') {
      *param_8 = *pcVar4;
    }
    iVar6 = iVar2 * 2;
    if (pcVar4[iVar2 >> 0x10] != '\0') {
      param_8[1] = pcVar4[iVar2 >> 0x10];
    }
    if (pcVar4[iVar6 >> 0x10] != '\0') {
      param_8[2] = pcVar4[iVar6 >> 0x10];
    }
    puVar10 = (uint *)(param_8 + 3);
    sVar8 = (short)param_5 + -3;
    while( true ) {
      iVar6 = iVar6 + iVar2;
      iVar5 = iVar6 >> 0x10;
      if (sVar8 < 4) break;
      uVar9 = *puVar10;
      if (pcVar4[iVar5] != 0) {
        uVar9 = uVar9 & 0xffffff | (uint)(byte)pcVar4[iVar5] << 0x18;
      }
      iVar5 = iVar6 + iVar2 + iVar2;
      if (pcVar4[iVar6 + iVar2 >> 0x10] != 0) {
        uVar9 = uVar9 & 0xff00ffff | (uint)(byte)pcVar4[iVar6 + iVar2 >> 0x10] << 0x10;
      }
      iVar6 = iVar5 + iVar2;
      if (pcVar4[iVar5 >> 0x10] != 0) {
        uVar9 = uVar9 & 0xffff00ff | (uint)(byte)pcVar4[iVar5 >> 0x10] << 8;
      }
      if (pcVar4[iVar6 >> 0x10] != 0) {
        uVar9 = uVar9 & 0xffffff00 | (uint)(byte)pcVar4[iVar6 >> 0x10];
      }
      *puVar10 = uVar9;
      puVar10 = puVar10 + 1;
      sVar8 = sVar8 + -4;
    }
    if (sVar8 == 2) {
LAB_1004e47c:
      iVar5 = iVar6 >> 0x10;
      iVar6 = iVar6 + iVar2;
      if (pcVar4[iVar5] == '\0') {
        puVar10 = (uint *)((int)puVar10 + 1);
      }
      else {
        *(char *)puVar10 = pcVar4[iVar5];
        puVar10 = (uint *)((int)puVar10 + 1);
      }
LAB_1004e4a0:
      if (pcVar4[iVar6 >> 0x10] != '\0') {
        *(char *)puVar10 = pcVar4[iVar6 >> 0x10];
      }
    }
    else if (sVar8 < 2) {
      if ((sVar8 != 0) && (-1 < sVar8)) goto LAB_1004e4a0;
    }
    else if (sVar8 < 4) {
      iVar6 = iVar6 + iVar2;
      if (pcVar4[iVar5] == '\0') {
        puVar10 = (uint *)((int)puVar10 + 1);
      }
      else {
        *(char *)puVar10 = pcVar4[iVar5];
        puVar10 = (uint *)((int)puVar10 + 1);
      }
      goto LAB_1004e47c;
    }
    iVar1 = iVar1 + iVar3;
    param_8 = param_8 + param_7;
    pcVar4 = param_4 + param_3 * (iVar1 >> 0x10);
    sVar7 = sVar7 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparent2__FiiiPUciiiPUc @ 1004e530 ====

void .debug::_ScalePixMapTransparent2__FiiiPUciiiPUc
               (uint param_1,uint param_2,int param_3,char *param_4,uint param_5,uint param_6,
               int param_7,char *param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  short sVar9;
  uint uVar10;
  uint *puVar11;
  int local_6c;
  
  iVar2 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar3 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar1 = 0;
  sVar8 = 0;
  pcVar4 = param_4;
  do {
    if ((int)param_6 <= (int)sVar8) {
      return;
    }
    if (*pcVar4 != '\0') {
      *param_8 = *pcVar4;
    }
    iVar7 = iVar2 * 2;
    if (pcVar4[iVar2 >> 0x10] != '\0') {
      param_8[1] = pcVar4[iVar2 >> 0x10];
    }
    puVar11 = (uint *)(param_8 + 2);
    for (sVar9 = (short)param_5 + -2; iVar5 = iVar7 >> 0x10, 3 < sVar9; sVar9 = sVar9 + -4) {
      uVar10 = *puVar11;
      if (pcVar4[iVar5] != 0) {
        uVar10 = uVar10 & 0xffffff | (uint)(byte)pcVar4[iVar5] << 0x18;
      }
      iVar5 = iVar7 + iVar2 + iVar2;
      if (pcVar4[iVar7 + iVar2 >> 0x10] != 0) {
        uVar10 = uVar10 & 0xff00ffff | (uint)(byte)pcVar4[iVar7 + iVar2 >> 0x10] << 0x10;
      }
      iVar6 = iVar5 + iVar2;
      if (pcVar4[iVar5 >> 0x10] != 0) {
        uVar10 = uVar10 & 0xffff00ff | (uint)(byte)pcVar4[iVar5 >> 0x10] << 8;
      }
      iVar7 = iVar6 + iVar2;
      if (pcVar4[iVar6 >> 0x10] != 0) {
        uVar10 = uVar10 & 0xffffff00 | (uint)(byte)pcVar4[iVar6 >> 0x10];
      }
      *puVar11 = uVar10;
      puVar11 = puVar11 + 1;
    }
    if (sVar9 == 2) {
LAB_1004e724:
      iVar5 = iVar7 >> 0x10;
      iVar7 = iVar7 + iVar2;
      if (pcVar4[iVar5] == '\0') {
        puVar11 = (uint *)((int)puVar11 + 1);
      }
      else {
        *(char *)puVar11 = pcVar4[iVar5];
        puVar11 = (uint *)((int)puVar11 + 1);
      }
LAB_1004e748:
      if (pcVar4[iVar7 >> 0x10] != '\0') {
        *(char *)puVar11 = pcVar4[iVar7 >> 0x10];
      }
    }
    else if (sVar9 < 2) {
      if ((sVar9 != 0) && (-1 < sVar9)) goto LAB_1004e748;
    }
    else if (sVar9 < 4) {
      iVar7 = iVar7 + iVar2;
      if (pcVar4[iVar5] == '\0') {
        puVar11 = (uint *)((int)puVar11 + 1);
      }
      else {
        *(char *)puVar11 = pcVar4[iVar5];
        puVar11 = (uint *)((int)puVar11 + 1);
      }
      goto LAB_1004e724;
    }
    iVar1 = iVar1 + iVar3;
    param_8 = param_8 + param_7;
    pcVar4 = param_4 + param_3 * (iVar1 >> 0x10);
    sVar8 = sVar8 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparent3__FiiiPUciiiPUc @ 1004e7d0 ====

void .debug::_ScalePixMapTransparent3__FiiiPUciiiPUc
               (uint param_1,uint param_2,int param_3,char *param_4,uint param_5,uint param_6,
               int param_7,char *param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  short sVar8;
  uint *puVar9;
  uint uVar10;
  short sVar11;
  int local_6c;
  
  iVar2 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar3 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar1 = 0;
  sVar8 = 0;
  pcVar4 = param_4;
  do {
    if ((int)param_6 <= (int)sVar8) {
      return;
    }
    if (*pcVar4 != '\0') {
      *param_8 = *pcVar4;
    }
    puVar9 = (uint *)(param_8 + 1);
    sVar11 = (short)param_5 + -1;
    iVar7 = iVar2;
    while (iVar5 = iVar7 >> 0x10, 3 < sVar11) {
      uVar10 = *puVar9;
      sVar11 = sVar11 + -4;
      if (pcVar4[iVar5] != 0) {
        uVar10 = uVar10 & 0xffffff | (uint)(byte)pcVar4[iVar5] << 0x18;
      }
      iVar5 = iVar7 + iVar2 + iVar2;
      if (pcVar4[iVar7 + iVar2 >> 0x10] != 0) {
        uVar10 = uVar10 & 0xff00ffff | (uint)(byte)pcVar4[iVar7 + iVar2 >> 0x10] << 0x10;
      }
      iVar6 = iVar5 + iVar2;
      if (pcVar4[iVar5 >> 0x10] != 0) {
        uVar10 = uVar10 & 0xffff00ff | (uint)(byte)pcVar4[iVar5 >> 0x10] << 8;
      }
      iVar7 = iVar6 + iVar2;
      if (pcVar4[iVar6 >> 0x10] != 0) {
        uVar10 = uVar10 & 0xffffff00 | (uint)(byte)pcVar4[iVar6 >> 0x10];
      }
      *puVar9 = uVar10;
      puVar9 = puVar9 + 1;
    }
    if (sVar11 == 2) {
LAB_1004e9a4:
      iVar5 = iVar7 >> 0x10;
      iVar7 = iVar7 + iVar2;
      if (pcVar4[iVar5] == '\0') {
        puVar9 = (uint *)((int)puVar9 + 1);
      }
      else {
        *(char *)puVar9 = pcVar4[iVar5];
        puVar9 = (uint *)((int)puVar9 + 1);
      }
LAB_1004e9c8:
      if (pcVar4[iVar7 >> 0x10] != '\0') {
        *(char *)puVar9 = pcVar4[iVar7 >> 0x10];
      }
    }
    else if (sVar11 < 2) {
      if ((sVar11 != 0) && (-1 < sVar11)) goto LAB_1004e9c8;
    }
    else if (sVar11 < 4) {
      iVar7 = iVar7 + iVar2;
      if (pcVar4[iVar5] == '\0') {
        puVar9 = (uint *)((int)puVar9 + 1);
      }
      else {
        *(char *)puVar9 = pcVar4[iVar5];
        puVar9 = (uint *)((int)puVar9 + 1);
      }
      goto LAB_1004e9a4;
    }
    iVar1 = iVar1 + iVar3;
    param_8 = param_8 + param_7;
    pcVar4 = param_4 + param_3 * (iVar1 >> 0x10);
    sVar8 = sVar8 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparentReMap__FiiiPUciiiPUcs @ 1004ea50 ====

void .debug::_ScalePixMapTransparentReMap__FiiiPUciiiPUcs
               (uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6,
               int param_7,uint *param_8)

{
  byte bVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint *puVar7;
  int iVar8;
  short sVar9;
  uint uVar10;
  uint *puVar11;
  short sVar12;
  short in_stack_0000003a;
  int local_6c;
  
  puVar2 = (&PTR_DAT_100b2004)[in_stack_0000003a];
  iVar4 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar5 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar3 = 0;
  sVar9 = 0;
  iVar6 = param_4;
  do {
    if ((int)param_6 <= (int)sVar9) {
      return;
    }
    iVar8 = 0;
    puVar7 = param_8;
    for (sVar12 = (short)param_5; 3 < sVar12; sVar12 = sVar12 + -4) {
      uVar10 = *puVar7;
      bVar1 = *(byte *)(iVar6 + (iVar8 >> 0x10));
      if (bVar1 != 0) {
        uVar10 = uVar10 & 0xffffff | (uint)(byte)puVar2[bVar1] << 0x18;
      }
      bVar1 = *(byte *)(iVar6 + (iVar8 + iVar4 >> 0x10));
      iVar8 = iVar8 + iVar4 + iVar4;
      if (bVar1 != 0) {
        uVar10 = uVar10 & 0xff00ffff | (uint)(byte)puVar2[bVar1] << 0x10;
      }
      bVar1 = *(byte *)(iVar6 + (iVar8 >> 0x10));
      iVar8 = iVar8 + iVar4;
      if (bVar1 != 0) {
        uVar10 = uVar10 & 0xffff00ff | (uint)(byte)puVar2[bVar1] << 8;
      }
      bVar1 = *(byte *)(iVar6 + (iVar8 >> 0x10));
      iVar8 = iVar8 + iVar4;
      if (bVar1 != 0) {
        uVar10 = uVar10 & 0xffffff00 | (uint)(byte)puVar2[bVar1];
      }
      *puVar7 = uVar10;
      puVar7 = puVar7 + 1;
    }
    puVar11 = puVar7;
    if (sVar12 == 2) {
LAB_1004ec28:
      bVar1 = *(byte *)(iVar6 + (iVar8 >> 0x10));
      iVar8 = iVar8 + iVar4;
      if (bVar1 == 0) {
        puVar7 = (uint *)((int)puVar11 + 1);
      }
      else {
        *(undefined *)puVar11 = puVar2[bVar1];
        puVar7 = (uint *)((int)puVar11 + 1);
      }
LAB_1004ec50:
      bVar1 = *(byte *)(iVar6 + (iVar8 >> 0x10));
      if (bVar1 != 0) {
        *(undefined *)puVar7 = puVar2[bVar1];
      }
    }
    else if (sVar12 < 2) {
      if ((sVar12 != 0) && (-1 < sVar12)) goto LAB_1004ec50;
    }
    else if (sVar12 < 4) {
      bVar1 = *(byte *)(iVar6 + (iVar8 >> 0x10));
      iVar8 = iVar8 + iVar4;
      if (bVar1 == 0) {
        puVar11 = (uint *)((int)puVar7 + 1);
      }
      else {
        puVar11 = (uint *)((int)puVar7 + 1);
        *(undefined *)puVar7 = puVar2[bVar1];
      }
      goto LAB_1004ec28;
    }
    iVar3 = iVar3 + iVar5;
    param_8 = (uint *)((int)param_8 + param_7);
    iVar6 = param_4 + param_3 * (iVar3 >> 0x10);
    sVar9 = sVar9 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparentReMap1__FiiiPUciiiPUcs @ 1004ece0 ====

void .debug::_ScalePixMapTransparentReMap1__FiiiPUciiiPUcs
               (uint param_1,uint param_2,int param_3,byte *param_4,uint param_5,uint param_6,
               int param_7,undefined1 *param_8)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  short sVar10;
  short sVar12;
  uint *puVar11;
  short in_stack_0000003a;
  int local_6c;
  
  puVar1 = (&PTR_DAT_100b2004)[in_stack_0000003a];
  iVar3 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar4 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar7 = 0;
  sVar10 = 0;
  pbVar5 = param_4;
  do {
    if ((int)param_6 <= (int)sVar10) {
      return;
    }
    if (*pbVar5 != 0) {
      *param_8 = puVar1[*pbVar5];
    }
    iVar9 = iVar3 * 2;
    if (pbVar5[iVar3 >> 0x10] != 0) {
      param_8[1] = puVar1[pbVar5[iVar3 >> 0x10]];
    }
    if (pbVar5[iVar9 >> 0x10] != 0) {
      param_8[2] = puVar1[pbVar5[iVar9 >> 0x10]];
    }
    puVar6 = (uint *)(param_8 + 3);
    sVar12 = (short)param_5 + -3;
    while( true ) {
      iVar9 = iVar9 + iVar3;
      iVar8 = iVar9 >> 0x10;
      if (sVar12 < 4) break;
      uVar2 = *puVar6;
      if (pbVar5[iVar8] != 0) {
        uVar2 = uVar2 & 0xffffff | (uint)(byte)puVar1[pbVar5[iVar8]] << 0x18;
      }
      iVar8 = iVar9 + iVar3 + iVar3;
      if (pbVar5[iVar9 + iVar3 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xff00ffff | (uint)(byte)puVar1[pbVar5[iVar9 + iVar3 >> 0x10]] << 0x10;
      }
      iVar9 = iVar8 + iVar3;
      if (pbVar5[iVar8 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xffff00ff | (uint)(byte)puVar1[pbVar5[iVar8 >> 0x10]] << 8;
      }
      if (pbVar5[iVar9 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xffffff00 | (uint)(byte)puVar1[pbVar5[iVar9 >> 0x10]];
      }
      *puVar6 = uVar2;
      puVar6 = puVar6 + 1;
      sVar12 = sVar12 + -4;
    }
    puVar11 = puVar6;
    if (sVar12 == 2) {
LAB_1004ef28:
      iVar8 = iVar9 >> 0x10;
      iVar9 = iVar9 + iVar3;
      if (pbVar5[iVar8] == 0) {
        puVar6 = (uint *)((int)puVar11 + 1);
      }
      else {
        *(undefined *)puVar11 = puVar1[pbVar5[iVar8]];
        puVar6 = (uint *)((int)puVar11 + 1);
      }
LAB_1004ef50:
      if (pbVar5[iVar9 >> 0x10] != 0) {
        *(undefined *)puVar6 = puVar1[pbVar5[iVar9 >> 0x10]];
      }
    }
    else if (sVar12 < 2) {
      if ((sVar12 != 0) && (-1 < sVar12)) goto LAB_1004ef50;
    }
    else if (sVar12 < 4) {
      iVar9 = iVar9 + iVar3;
      if (pbVar5[iVar8] == 0) {
        puVar11 = (uint *)((int)puVar6 + 1);
      }
      else {
        puVar11 = (uint *)((int)puVar6 + 1);
        *(undefined *)puVar6 = puVar1[pbVar5[iVar8]];
      }
      goto LAB_1004ef28;
    }
    iVar7 = iVar7 + iVar4;
    param_8 = param_8 + param_7;
    pbVar5 = param_4 + param_3 * (iVar7 >> 0x10);
    sVar10 = sVar10 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparentReMap2__FiiiPUciiiPUcs @ 1004efe0 ====

void .debug::_ScalePixMapTransparentReMap2__FiiiPUciiiPUcs
               (uint param_1,uint param_2,int param_3,byte *param_4,uint param_5,uint param_6,
               int param_7,undefined1 *param_8)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  short sVar13;
  uint *puVar12;
  short in_stack_0000003a;
  int local_6c;
  
  puVar1 = (&PTR_DAT_100b2004)[in_stack_0000003a];
  iVar3 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar4 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar7 = 0;
  sVar11 = 0;
  pbVar5 = param_4;
  do {
    if ((int)param_6 <= (int)sVar11) {
      return;
    }
    if (*pbVar5 != 0) {
      *param_8 = puVar1[*pbVar5];
    }
    iVar10 = iVar3 * 2;
    if (pbVar5[iVar3 >> 0x10] != 0) {
      param_8[1] = puVar1[pbVar5[iVar3 >> 0x10]];
    }
    puVar6 = (uint *)(param_8 + 2);
    for (sVar13 = (short)param_5 + -2; iVar8 = iVar10 >> 0x10, 3 < sVar13; sVar13 = sVar13 + -4) {
      uVar2 = *puVar6;
      if (pbVar5[iVar8] != 0) {
        uVar2 = uVar2 & 0xffffff | (uint)(byte)puVar1[pbVar5[iVar8]] << 0x18;
      }
      iVar8 = iVar10 + iVar3 + iVar3;
      if (pbVar5[iVar10 + iVar3 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xff00ffff | (uint)(byte)puVar1[pbVar5[iVar10 + iVar3 >> 0x10]] << 0x10;
      }
      iVar9 = iVar8 + iVar3;
      if (pbVar5[iVar8 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xffff00ff | (uint)(byte)puVar1[pbVar5[iVar8 >> 0x10]] << 8;
      }
      iVar10 = iVar9 + iVar3;
      if (pbVar5[iVar9 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xffffff00 | (uint)(byte)puVar1[pbVar5[iVar9 >> 0x10]];
      }
      *puVar6 = uVar2;
      puVar6 = puVar6 + 1;
    }
    puVar12 = puVar6;
    if (sVar13 == 2) {
LAB_1004f200:
      iVar8 = iVar10 >> 0x10;
      iVar10 = iVar10 + iVar3;
      if (pbVar5[iVar8] == 0) {
        puVar6 = (uint *)((int)puVar12 + 1);
      }
      else {
        *(undefined *)puVar12 = puVar1[pbVar5[iVar8]];
        puVar6 = (uint *)((int)puVar12 + 1);
      }
LAB_1004f228:
      if (pbVar5[iVar10 >> 0x10] != 0) {
        *(undefined *)puVar6 = puVar1[pbVar5[iVar10 >> 0x10]];
      }
    }
    else if (sVar13 < 2) {
      if ((sVar13 != 0) && (-1 < sVar13)) goto LAB_1004f228;
    }
    else if (sVar13 < 4) {
      iVar10 = iVar10 + iVar3;
      if (pbVar5[iVar8] == 0) {
        puVar12 = (uint *)((int)puVar6 + 1);
      }
      else {
        puVar12 = (uint *)((int)puVar6 + 1);
        *(undefined *)puVar6 = puVar1[pbVar5[iVar8]];
      }
      goto LAB_1004f200;
    }
    iVar7 = iVar7 + iVar4;
    param_8 = param_8 + param_7;
    pbVar5 = param_4 + param_3 * (iVar7 >> 0x10);
    sVar11 = sVar11 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparentReMap3__FiiiPUciiiPUcs @ 1004f2c0 ====

void .debug::_ScalePixMapTransparentReMap3__FiiiPUciiiPUcs
               (uint param_1,uint param_2,int param_3,byte *param_4,uint param_5,uint param_6,
               int param_7,undefined1 *param_8)

{
  undefined *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  short sVar11;
  short sVar13;
  uint *puVar12;
  short in_stack_0000003a;
  int local_6c;
  
  puVar1 = (&PTR_DAT_100b2004)[in_stack_0000003a];
  iVar3 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) -
                                       *(double *)PTR_DAT_100ab204) /
                               (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) -
                                      *(double *)PTR_DAT_100ab204)));
  iVar4 = .glue::X2Fix((double)((float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) -
                                       **(double **)(local_6c + -0x71cc)) /
                               (float)((double)CONCAT44(0x43300000,param_6 ^ 0x80000000) -
                                      **(double **)(local_6c + -0x71cc))));
  iVar7 = 0;
  sVar11 = 0;
  pbVar5 = param_4;
  do {
    if ((int)param_6 <= (int)sVar11) {
      return;
    }
    if (*pbVar5 != 0) {
      *param_8 = puVar1[*pbVar5];
    }
    puVar6 = (uint *)(param_8 + 1);
    sVar13 = (short)param_5 + -1;
    iVar10 = iVar3;
    while (iVar8 = iVar10 >> 0x10, 3 < sVar13) {
      uVar2 = *puVar6;
      sVar13 = sVar13 + -4;
      if (pbVar5[iVar8] != 0) {
        uVar2 = uVar2 & 0xffffff | (uint)(byte)puVar1[pbVar5[iVar8]] << 0x18;
      }
      iVar8 = iVar10 + iVar3 + iVar3;
      if (pbVar5[iVar10 + iVar3 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xff00ffff | (uint)(byte)puVar1[pbVar5[iVar10 + iVar3 >> 0x10]] << 0x10;
      }
      iVar9 = iVar8 + iVar3;
      if (pbVar5[iVar8 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xffff00ff | (uint)(byte)puVar1[pbVar5[iVar8 >> 0x10]] << 8;
      }
      iVar10 = iVar9 + iVar3;
      if (pbVar5[iVar9 >> 0x10] != 0) {
        uVar2 = uVar2 & 0xffffff00 | (uint)(byte)puVar1[pbVar5[iVar9 >> 0x10]];
      }
      *puVar6 = uVar2;
      puVar6 = puVar6 + 1;
    }
    puVar12 = puVar6;
    if (sVar13 == 2) {
LAB_1004f4b8:
      iVar8 = iVar10 >> 0x10;
      iVar10 = iVar10 + iVar3;
      if (pbVar5[iVar8] == 0) {
        puVar6 = (uint *)((int)puVar12 + 1);
      }
      else {
        *(undefined *)puVar12 = puVar1[pbVar5[iVar8]];
        puVar6 = (uint *)((int)puVar12 + 1);
      }
LAB_1004f4e0:
      if (pbVar5[iVar10 >> 0x10] != 0) {
        *(undefined *)puVar6 = puVar1[pbVar5[iVar10 >> 0x10]];
      }
    }
    else if (sVar13 < 2) {
      if ((sVar13 != 0) && (-1 < sVar13)) goto LAB_1004f4e0;
    }
    else if (sVar13 < 4) {
      iVar10 = iVar10 + iVar3;
      if (pbVar5[iVar8] == 0) {
        puVar12 = (uint *)((int)puVar6 + 1);
      }
      else {
        puVar12 = (uint *)((int)puVar6 + 1);
        *(undefined *)puVar6 = puVar1[pbVar5[iVar8]];
      }
      goto LAB_1004f4b8;
    }
    iVar7 = iVar7 + iVar4;
    param_8 = param_8 + param_7;
    pbVar5 = param_4 + param_3 * (iVar7 >> 0x10);
    sVar11 = sVar11 + 1;
  } while( true );
}


// ==== .ScalePixMapTransparentNormalToDepth__FiiiPUciiiPUcUcPUc @ 1004f570 ====

void .debug::_ScalePixMapTransparentNormalToDepth__FiiiPUciiiPUcUcPUc
               (uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6,
               int param_7,int param_8)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  byte in_stack_0000003b;
  int in_stack_0000003c;
  undefined8 local_18;
  
  puVar3 = PTR_DAT_100ab208;
  dVar7 = *(double *)PTR_DAT_100ab204;
  local_18 = (double)CONCAT44(0x43300000,param_6 ^ 0x80000000);
  fVar1 = *(float *)(PTR_DAT_100ab208 + 4);
  fVar2 = fVar1;
  iVar4 = param_4;
  for (sVar6 = 0; (int)sVar6 < (int)param_6; sVar6 = sVar6 + 1) {
    sVar5 = 0;
    while( true ) {
      if ((int)param_5 <= (int)sVar5) break;
      if ((*(char *)(iVar4 + (int)fVar1) != '\0') &&
         (*(byte *)(in_stack_0000003c + sVar5) <= in_stack_0000003b)) {
        *(char *)(param_8 + sVar5) = *(char *)(iVar4 + (int)fVar1);
      }
      fVar1 = fVar1 + (float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) - dVar7) /
                      (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) - dVar7);
      sVar5 = sVar5 + 1;
    }
    fVar2 = fVar2 + (float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) - dVar7) /
                    (float)(local_18 - dVar7);
    fVar1 = *(float *)(puVar3 + 4);
    param_8 = param_8 + param_7;
    in_stack_0000003c = in_stack_0000003c + param_7;
    iVar4 = param_4 + param_3 * (int)fVar2;
  }
  return;
}


// ==== .PixMapSkew__FiiiPUciiiPUcl @ 1004f6f0 ====

void .debug::_PixMapSkew__FiiiPUciiiPUcl
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
               int param_8)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  int iVar5;
  int *piVar6;
  undefined1 *puVar7;
  undefined1 *puVar8;
  undefined1 *puVar9;
  undefined1 *puVar10;
  short sVar12;
  int iVar11;
  int iVar13;
  uint uVar14;
  uint uVar15;
  short sVar16;
  undefined1 *puVar17;
  undefined1 *puVar18;
  int *piVar19;
  uint uVar20;
  int iVar21;
  ulonglong uVar22;
  int in_stack_00000038;
  int local_6c;
  undefined1 auStack_40 [2];
  short local_3e;
  short local_3a;
  
  uVar4 = _GetScene__4GameFv(DAT_100b7720);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
  FUN_100a3200(uVar4,auStack_40);
  iVar5 = in_stack_00000038 + 0x10e;
  iVar3 = ((int)local_3a - (int)local_3e) / 2;
  if (0x167 < iVar5) {
    iVar5 = in_stack_00000038 + -0x5a;
  }
  iVar1 = *(int *)(local_6c + 0x63c8);
  sVar12 = (short)(param_5 / 2);
  uVar20 = (uint)sVar12;
  iVar21 = (int)(short)(param_6 / 2);
  puVar17 = (undefined1 *)(iVar21 * param_7 + param_8 + uVar20);
  piVar19 = (int *)(iVar1 + iVar5 * iVar3 * 4);
  iVar5 = (param_2 / 2) * param_3 + param_4 + param_1 / 2;
  puVar18 = puVar17 + -param_7;
  for (sVar16 = 0; sVar16 < iVar21; sVar16 = sVar16 + 1) {
    iVar13 = *piVar19;
    piVar19 = piVar19 + 1;
    if (DAT_100b7718 != '\0') {
      iVar13 = iVar13 * 2;
    }
    iVar13 = iVar5 + iVar13;
    iVar11 = iVar5 - *piVar19;
    uVar22 = (ulonglong)(uVar20 >> 4);
    piVar6 = (int *)(iVar1 + (in_stack_00000038 + 0xb4) * iVar3 * 4);
    uVar15 = (int)sVar12;
    puVar9 = puVar18;
    puVar7 = puVar18;
    puVar10 = puVar17;
    puVar8 = puVar17;
    uVar14 = uVar20;
    if (0xf < sVar12) {
      do {
        iVar2 = *piVar6;
        *puVar10 = *(undefined1 *)(iVar13 + iVar2);
        *puVar9 = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-1] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-1] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[1];
        puVar10[1] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[1] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-2] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-2] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[2];
        puVar10[2] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[2] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-3] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-3] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[3];
        puVar10[3] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[3] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-4] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-4] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[4];
        puVar10[4] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[4] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-5] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-5] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[5];
        puVar10[5] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[5] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-6] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-6] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[6];
        puVar10[6] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[6] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-7] = *(undefined1 *)(iVar13 + -iVar2);
        uVar15 = uVar14 - 0x10;
        puVar7[-7] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[7];
        puVar10[7] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[7] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-8] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-8] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[8];
        puVar10[8] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[8] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-9] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-9] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[9];
        puVar10[9] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[9] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-10] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-10] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[10];
        puVar10[10] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[10] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-0xb] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-0xb] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[0xb];
        puVar10[0xb] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[0xb] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-0xc] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-0xc] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[0xc];
        puVar10[0xc] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[0xc] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-0xd] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-0xd] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[0xd];
        puVar10[0xd] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[0xd] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-0xe] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-0xe] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[0xe];
        puVar10[0xe] = *(undefined1 *)(iVar13 + iVar2);
        puVar9[0xe] = *(undefined1 *)(iVar11 + iVar2);
        puVar8[-0xf] = *(undefined1 *)(iVar13 + -iVar2);
        puVar7[-0xf] = *(undefined1 *)(iVar11 + -iVar2);
        iVar2 = piVar6[0xf];
        piVar6 = piVar6 + 0x10;
        puVar10[0xf] = *(undefined1 *)(iVar13 + iVar2);
        puVar10 = puVar10 + 0x10;
        puVar9[0xf] = *(undefined1 *)(iVar11 + iVar2);
        puVar9 = puVar9 + 0x10;
        puVar8 = puVar8 + -0x10;
        *puVar8 = *(undefined1 *)(iVar13 + -iVar2);
        puVar7 = puVar7 + -0x10;
        *puVar7 = *(undefined1 *)(iVar11 + -iVar2);
        uVar22 = uVar22 - 1;
        uVar14 = uVar15;
      } while (uVar22 != 0);
    }
    if (uVar15 != 0) {
      _DebugBreakMsg(&DAT_100b2103);
    }
    puVar17 = puVar17 + param_7;
    puVar18 = puVar18 + -param_7;
  }
  return;
}


// ==== .ScalePixMapTransparentHFlip__FiiiPUciiiPUc @ 1004fb50 ====

void .debug::_ScalePixMapTransparentHFlip__FiiiPUciiiPUc
               (uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6,
               int param_7,int param_8)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  short sVar4;
  short sVar5;
  int iVar6;
  double dVar7;
  undefined8 local_18;
  
  puVar3 = PTR_DAT_100ab208;
  dVar7 = *(double *)PTR_DAT_100ab204;
  sVar4 = 0;
  local_18 = (double)CONCAT44(0x43300000,param_6 ^ 0x80000000);
  fVar1 = *(float *)(PTR_DAT_100ab208 + 4);
  fVar2 = fVar1;
  iVar6 = param_4;
  while( true ) {
    if ((int)param_6 <= (int)sVar4) break;
    sVar5 = (short)param_5;
    while( true ) {
      sVar5 = sVar5 + -1;
      if (sVar5 < 0) break;
      if (*(char *)(iVar6 + (int)fVar1) != '\0') {
        *(char *)(param_8 + sVar5) = *(char *)(iVar6 + (int)fVar1);
      }
      fVar1 = fVar1 + (float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) - dVar7) /
                      (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) - dVar7);
    }
    fVar2 = fVar2 + (float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) - dVar7) /
                    (float)(local_18 - dVar7);
    fVar1 = *(float *)(puVar3 + 4);
    param_8 = param_8 + param_7;
    sVar4 = sVar4 + 1;
    iVar6 = param_4 + param_3 * (int)fVar2;
  }
  return;
}


// ==== .ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs @ 1004fc90 ====

void .debug::_ScalePixMapTransparentHFlipReMap__FiiiPUciiiPUcs
               (uint param_1,uint param_2,int param_3,int param_4,uint param_5,uint param_6,
               int param_7,int param_8)

{
  float fVar1;
  undefined *puVar2;
  float fVar3;
  undefined *puVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  double dVar8;
  short in_stack_0000003a;
  undefined8 local_18;
  
  puVar4 = PTR_DAT_100ab208;
  dVar8 = *(double *)PTR_DAT_100ab204;
  sVar7 = 0;
  local_18 = (double)CONCAT44(0x43300000,param_6 ^ 0x80000000);
  puVar2 = (&PTR_DAT_100b2004)[in_stack_0000003a];
  fVar1 = *(float *)(PTR_DAT_100ab208 + 4);
  fVar3 = fVar1;
  iVar5 = param_4;
  while( true ) {
    if ((int)param_6 <= (int)sVar7) break;
    sVar6 = (short)param_5;
    while (sVar6 = sVar6 + -1, -1 < sVar6) {
      if (*(byte *)(iVar5 + (int)fVar1) != 0) {
        *(undefined *)(param_8 + sVar6) = puVar2[*(byte *)(iVar5 + (int)fVar1)];
      }
      fVar1 = fVar1 + (float)((double)CONCAT44(0x43300000,param_1 ^ 0x80000000) - dVar8) /
                      (float)((double)CONCAT44(0x43300000,param_5 ^ 0x80000000) - dVar8);
    }
    fVar3 = fVar3 + (float)((double)CONCAT44(0x43300000,param_2 ^ 0x80000000) - dVar8) /
                    (float)(local_18 - dVar8);
    fVar1 = *(float *)(puVar4 + 4);
    param_8 = param_8 + param_7;
    sVar7 = sVar7 + 1;
    iVar5 = param_4 + param_3 * (int)fVar3;
  }
  return;
}


// ==== .TranslateColorIndex__Fcs @ 1004fdf0 ====

undefined1 .debug::_TranslateColorIndex__Fcs(char param_1,short param_2)

{
  return (&PTR_DAT_100b2004)[param_2][param_1];
}


// ==== .PixMapCopy4 @ 1005a9b0 ====

void .debug::_PixMapCopy4
               (int param_1,undefined4 *param_2,longlong param_3,int param_4,int param_5,
               undefined4 *param_6)

{
  undefined1 uVar1;
  undefined4 uVar2;
  uint uVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  uint uVar8;
  longlong lVar7;
  undefined4 *puVar10;
  longlong lVar9;
  undefined4 *puVar11;
  undefined4 *puVar12;
  ulonglong uVar13;
  uint uVar14;
  
  uVar3 = (int)param_3 >> 2;
  param_3 = param_3 + ((ulonglong)uVar3 & 0x3fffffff) * -4;
  iVar6 = 0;
  do {
    if (param_4 <= iVar6) {
      return;
    }
    uVar14 = uVar3 >> 4;
    puVar12 = param_2;
    puVar11 = param_6;
    uVar8 = uVar3;
    if (0xf < (int)uVar3) {
      uVar13 = (ulonglong)(uVar3 >> 5);
      iVar5 = uVar14 * -0x10;
      puVar10 = param_2;
      if (uVar13 == 0) goto LAB_1005ab14;
      do {
        *puVar11 = *puVar12;
        puVar11[1] = puVar12[1];
        puVar11[2] = puVar12[2];
        puVar11[3] = puVar12[3];
        puVar11[4] = puVar12[4];
        puVar11[5] = puVar12[5];
        puVar11[6] = puVar12[6];
        puVar11[7] = puVar12[7];
        puVar11[8] = puVar12[8];
        puVar11[9] = puVar12[9];
        puVar11[10] = puVar12[10];
        puVar11[0xb] = puVar12[0xb];
        puVar11[0xc] = puVar12[0xc];
        puVar11[0xd] = puVar12[0xd];
        puVar11[0xe] = puVar12[0xe];
        puVar11[0xf] = puVar12[0xf];
        puVar11[0x10] = puVar12[0x10];
        puVar11[0x11] = puVar12[0x11];
        puVar11[0x12] = puVar12[0x12];
        puVar11[0x13] = puVar12[0x13];
        puVar11[0x14] = puVar12[0x14];
        puVar11[0x15] = puVar12[0x15];
        puVar11[0x16] = puVar12[0x16];
        puVar11[0x17] = puVar12[0x17];
        puVar11[0x18] = puVar12[0x18];
        puVar11[0x19] = puVar12[0x19];
        puVar11[0x1a] = puVar12[0x1a];
        puVar11[0x1b] = puVar12[0x1b];
        puVar11[0x1c] = puVar12[0x1c];
        puVar11[0x1d] = puVar12[0x1d];
        puVar11[0x1e] = puVar12[0x1e];
        puVar10 = puVar12 + 0x1f;
        puVar12 = puVar12 + 0x20;
        puVar11[0x1f] = *puVar10;
        puVar11 = puVar11 + 0x20;
        uVar13 = uVar13 - 1;
      } while (uVar13 != 0);
      for (uVar14 = uVar14 & 1; puVar10 = puVar12, uVar14 != 0; uVar14 = uVar14 - 1) {
LAB_1005ab14:
        *puVar11 = *puVar10;
        puVar11[1] = puVar10[1];
        puVar11[2] = puVar10[2];
        puVar11[3] = puVar10[3];
        puVar11[4] = puVar10[4];
        puVar11[5] = puVar10[5];
        puVar11[6] = puVar10[6];
        puVar11[7] = puVar10[7];
        puVar11[8] = puVar10[8];
        puVar11[9] = puVar10[9];
        puVar11[10] = puVar10[10];
        puVar11[0xb] = puVar10[0xb];
        puVar11[0xc] = puVar10[0xc];
        puVar11[0xd] = puVar10[0xd];
        puVar11[0xe] = puVar10[0xe];
        puVar12 = puVar10 + 0x10;
        puVar11[0xf] = puVar10[0xf];
        puVar11 = puVar11 + 0x10;
      }
      uVar8 = uVar3 + iVar5;
    }
    switch(uVar8) {
    case 0xf:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 0xe:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 0xd:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 0xc:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 0xb:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 10:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 9:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 8:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 7:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 6:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 5:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 4:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 3:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 2:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    case 1:
      uVar2 = *puVar12;
      puVar12 = puVar12 + 1;
      *puVar11 = uVar2;
      puVar11 = puVar11 + 1;
    default:
      iVar5 = (int)param_3;
      lVar9 = 0;
      if (0 < iVar5) {
        if ((8 < iVar5) && (uVar13 = (param_3 - 1U & 0xffffffff) >> 3, 0 < iVar5 + -8)) {
          do {
            lVar9 = lVar9 + 8;
            *(undefined1 *)puVar11 = *(undefined1 *)puVar12;
            *(undefined1 *)((int)puVar11 + 1) = *(undefined1 *)((int)puVar12 + 1);
            *(undefined1 *)((int)puVar11 + 2) = *(undefined1 *)((int)puVar12 + 2);
            *(undefined1 *)((int)puVar11 + 3) = *(undefined1 *)((int)puVar12 + 3);
            *(undefined1 *)(puVar11 + 1) = *(undefined1 *)(puVar12 + 1);
            *(undefined1 *)((int)puVar11 + 5) = *(undefined1 *)((int)puVar12 + 5);
            *(undefined1 *)((int)puVar11 + 6) = *(undefined1 *)((int)puVar12 + 6);
            puVar4 = (undefined1 *)((int)puVar12 + 7);
            puVar12 = puVar12 + 2;
            *(undefined1 *)((int)puVar11 + 7) = *puVar4;
            puVar11 = puVar11 + 2;
            uVar13 = uVar13 - 1;
          } while (uVar13 != 0);
        }
        lVar7 = param_3 - lVar9;
        if ((int)lVar9 < iVar5) {
          do {
            uVar1 = *(undefined1 *)puVar12;
            puVar12 = (undefined4 *)((int)puVar12 + 1);
            *(undefined1 *)puVar11 = uVar1;
            puVar11 = (undefined4 *)((int)puVar11 + 1);
            lVar7 = lVar7 + -1;
          } while (lVar7 != 0);
        }
      }
      param_2 = (undefined4 *)((int)param_2 + param_1);
      param_6 = (undefined4 *)((int)param_6 + param_5);
      iVar6 = iVar6 + 1;
    }
  } while( true );
}


// ==== .PixMapCopy8 @ 1005ada0 ====

void .debug::_PixMapCopy8
               (int param_1,undefined8 *param_2,longlong param_3,int param_4,int param_5,
               undefined8 *param_6)

{
  undefined1 uVar1;
  uint uVar2;
  undefined8 *puVar3;
  undefined1 *puVar4;
  ulonglong uVar5;
  longlong lVar6;
  longlong lVar7;
  ulonglong uVar8;
  int iVar9;
  int iVar10;
  undefined8 *puVar11;
  undefined8 *puVar12;
  ulonglong uVar13;
  undefined8 uVar14;
  
  if (((uint)param_6 & 3) == 0) {
    uVar2 = (int)param_3 >> 3;
    uVar5 = (ulonglong)(int)uVar2;
    param_3 = param_3 + ((ulonglong)uVar2 & 0x1fffffff) * -8;
    if (param_3 < 1) {
      for (iVar10 = 0; iVar10 < param_4; iVar10 = iVar10 + 1) {
        uVar8 = (ulonglong)(uVar2 >> 4);
        uVar13 = uVar5;
        puVar11 = param_2;
        puVar12 = param_6;
        if (0xf < (int)uVar2) {
          uVar13 = (ulonglong)(uVar2 >> 5);
          lVar6 = uVar8 * -0x10;
          if (uVar13 == 0) {
LAB_1005b23c:
            do {
              *puVar12 = *puVar11;
              puVar12[1] = puVar11[1];
              puVar12[2] = puVar11[2];
              puVar12[3] = puVar11[3];
              puVar12[4] = puVar11[4];
              puVar12[5] = puVar11[5];
              puVar12[6] = puVar11[6];
              puVar12[7] = puVar11[7];
              puVar12[8] = puVar11[8];
              puVar12[9] = puVar11[9];
              puVar12[10] = puVar11[10];
              puVar12[0xb] = puVar11[0xb];
              puVar12[0xc] = puVar11[0xc];
              puVar12[0xd] = puVar11[0xd];
              puVar12[0xe] = puVar11[0xe];
              puVar3 = puVar11 + 0xf;
              puVar11 = puVar11 + 0x10;
              puVar12[0xf] = *puVar3;
              puVar12 = puVar12 + 0x10;
              uVar8 = uVar8 - 1;
            } while (uVar8 != 0);
          }
          else {
            do {
              *puVar12 = *puVar11;
              puVar12[1] = puVar11[1];
              puVar12[2] = puVar11[2];
              puVar12[3] = puVar11[3];
              puVar12[4] = puVar11[4];
              puVar12[5] = puVar11[5];
              puVar12[6] = puVar11[6];
              puVar12[7] = puVar11[7];
              puVar12[8] = puVar11[8];
              puVar12[9] = puVar11[9];
              puVar12[10] = puVar11[10];
              puVar12[0xb] = puVar11[0xb];
              puVar12[0xc] = puVar11[0xc];
              puVar12[0xd] = puVar11[0xd];
              puVar12[0xe] = puVar11[0xe];
              puVar12[0xf] = puVar11[0xf];
              puVar12[0x10] = puVar11[0x10];
              puVar12[0x11] = puVar11[0x11];
              puVar12[0x12] = puVar11[0x12];
              puVar12[0x13] = puVar11[0x13];
              puVar12[0x14] = puVar11[0x14];
              puVar12[0x15] = puVar11[0x15];
              puVar12[0x16] = puVar11[0x16];
              puVar12[0x17] = puVar11[0x17];
              puVar12[0x18] = puVar11[0x18];
              puVar12[0x19] = puVar11[0x19];
              puVar12[0x1a] = puVar11[0x1a];
              puVar12[0x1b] = puVar11[0x1b];
              puVar12[0x1c] = puVar11[0x1c];
              puVar12[0x1d] = puVar11[0x1d];
              puVar12[0x1e] = puVar11[0x1e];
              puVar3 = puVar11 + 0x1f;
              puVar11 = puVar11 + 0x20;
              puVar12[0x1f] = *puVar3;
              puVar12 = puVar12 + 0x20;
              uVar13 = uVar13 - 1;
            } while (uVar13 != 0);
            uVar8 = uVar8 & 1;
            if ((uVar2 >> 4 & 1) != 0) goto LAB_1005b23c;
          }
          uVar13 = uVar5 + lVar6;
        }
        if (0 < (int)uVar13) {
          uVar8 = (uVar13 & 0xffffffff) >> 3;
          if (uVar8 != 0) {
            do {
              *puVar12 = *puVar11;
              puVar12[1] = puVar11[1];
              puVar12[2] = puVar11[2];
              puVar12[3] = puVar11[3];
              puVar12[4] = puVar11[4];
              puVar12[5] = puVar11[5];
              puVar12[6] = puVar11[6];
              puVar3 = puVar11 + 7;
              puVar11 = puVar11 + 8;
              puVar12[7] = *puVar3;
              puVar12 = puVar12 + 8;
              uVar8 = uVar8 - 1;
            } while (uVar8 != 0);
            uVar13 = uVar13 & 7;
            if (uVar13 == 0) goto LAB_1005b354;
          }
          do {
            uVar14 = *puVar11;
            puVar11 = puVar11 + 1;
            *puVar12 = uVar14;
            puVar12 = puVar12 + 1;
            uVar13 = uVar13 - 1;
          } while (uVar13 != 0);
        }
LAB_1005b354:
        param_2 = (undefined8 *)((int)param_2 + param_1);
        param_6 = (undefined8 *)((int)param_6 + param_5);
      }
    }
    else {
      for (iVar10 = 0; iVar10 < param_4; iVar10 = iVar10 + 1) {
        uVar8 = (ulonglong)(uVar2 >> 4);
        uVar13 = uVar5;
        puVar11 = param_2;
        puVar12 = param_6;
        if (0xf < (int)uVar2) {
          uVar13 = (ulonglong)(uVar2 >> 5);
          lVar6 = uVar8 * -0x10;
          if (uVar13 == 0) {
LAB_1005af20:
            do {
              *puVar12 = *puVar11;
              puVar12[1] = puVar11[1];
              puVar12[2] = puVar11[2];
              puVar12[3] = puVar11[3];
              puVar12[4] = puVar11[4];
              puVar12[5] = puVar11[5];
              puVar12[6] = puVar11[6];
              puVar12[7] = puVar11[7];
              puVar12[8] = puVar11[8];
              puVar12[9] = puVar11[9];
              puVar12[10] = puVar11[10];
              puVar12[0xb] = puVar11[0xb];
              puVar12[0xc] = puVar11[0xc];
              puVar12[0xd] = puVar11[0xd];
              puVar12[0xe] = puVar11[0xe];
              puVar3 = puVar11 + 0xf;
              puVar11 = puVar11 + 0x10;
              puVar12[0xf] = *puVar3;
              puVar12 = puVar12 + 0x10;
              uVar8 = uVar8 - 1;
            } while (uVar8 != 0);
          }
          else {
            do {
              *puVar12 = *puVar11;
              puVar12[1] = puVar11[1];
              puVar12[2] = puVar11[2];
              puVar12[3] = puVar11[3];
              puVar12[4] = puVar11[4];
              puVar12[5] = puVar11[5];
              puVar12[6] = puVar11[6];
              puVar12[7] = puVar11[7];
              puVar12[8] = puVar11[8];
              puVar12[9] = puVar11[9];
              puVar12[10] = puVar11[10];
              puVar12[0xb] = puVar11[0xb];
              puVar12[0xc] = puVar11[0xc];
              puVar12[0xd] = puVar11[0xd];
              puVar12[0xe] = puVar11[0xe];
              puVar12[0xf] = puVar11[0xf];
              puVar12[0x10] = puVar11[0x10];
              puVar12[0x11] = puVar11[0x11];
              puVar12[0x12] = puVar11[0x12];
              puVar12[0x13] = puVar11[0x13];
              puVar12[0x14] = puVar11[0x14];
              puVar12[0x15] = puVar11[0x15];
              puVar12[0x16] = puVar11[0x16];
              puVar12[0x17] = puVar11[0x17];
              puVar12[0x18] = puVar11[0x18];
              puVar12[0x19] = puVar11[0x19];
              puVar12[0x1a] = puVar11[0x1a];
              puVar12[0x1b] = puVar11[0x1b];
              puVar12[0x1c] = puVar11[0x1c];
              puVar12[0x1d] = puVar11[0x1d];
              puVar12[0x1e] = puVar11[0x1e];
              puVar3 = puVar11 + 0x1f;
              puVar11 = puVar11 + 0x20;
              puVar12[0x1f] = *puVar3;
              puVar12 = puVar12 + 0x20;
              uVar13 = uVar13 - 1;
            } while (uVar13 != 0);
            uVar8 = uVar8 & 1;
            if ((uVar2 >> 4 & 1) != 0) goto LAB_1005af20;
          }
          uVar13 = uVar5 + lVar6;
        }
        if (0 < (int)uVar13) {
          uVar8 = (uVar13 & 0xffffffff) >> 3;
          if (uVar8 != 0) {
            do {
              *puVar12 = *puVar11;
              puVar12[1] = puVar11[1];
              puVar12[2] = puVar11[2];
              puVar12[3] = puVar11[3];
              puVar12[4] = puVar11[4];
              puVar12[5] = puVar11[5];
              puVar12[6] = puVar11[6];
              puVar3 = puVar11 + 7;
              puVar11 = puVar11 + 8;
              puVar12[7] = *puVar3;
              puVar12 = puVar12 + 8;
              uVar8 = uVar8 - 1;
            } while (uVar8 != 0);
            uVar13 = uVar13 & 7;
            if (uVar13 == 0) goto LAB_1005b034;
          }
          do {
            uVar14 = *puVar11;
            puVar11 = puVar11 + 1;
            *puVar12 = uVar14;
            puVar12 = puVar12 + 1;
            uVar13 = uVar13 - 1;
          } while (uVar13 != 0);
        }
LAB_1005b034:
        iVar9 = (int)param_3;
        lVar6 = 0;
        if (0 < iVar9) {
          if ((8 < iVar9) && (uVar8 = (param_3 - 1U & 0xffffffff) >> 3, 0 < iVar9 + -8)) {
            do {
              lVar6 = lVar6 + 8;
              *(undefined1 *)puVar12 = *(undefined1 *)puVar11;
              *(undefined1 *)((int)puVar12 + 1) = *(undefined1 *)((int)puVar11 + 1);
              *(undefined1 *)((int)puVar12 + 2) = *(undefined1 *)((int)puVar11 + 2);
              *(undefined1 *)((int)puVar12 + 3) = *(undefined1 *)((int)puVar11 + 3);
              *(undefined1 *)((int)puVar12 + 4) = *(undefined1 *)((int)puVar11 + 4);
              *(undefined1 *)((int)puVar12 + 5) = *(undefined1 *)((int)puVar11 + 5);
              *(undefined1 *)((int)puVar12 + 6) = *(undefined1 *)((int)puVar11 + 6);
              puVar4 = (undefined1 *)((int)puVar11 + 7);
              puVar11 = puVar11 + 1;
              *(undefined1 *)((int)puVar12 + 7) = *puVar4;
              puVar12 = puVar12 + 1;
              uVar8 = uVar8 - 1;
            } while (uVar8 != 0);
          }
          lVar7 = param_3 - lVar6;
          if ((int)lVar6 < iVar9) {
            do {
              uVar1 = *(undefined1 *)puVar11;
              puVar11 = (undefined8 *)((int)puVar11 + 1);
              *(undefined1 *)puVar12 = uVar1;
              puVar12 = (undefined8 *)((int)puVar12 + 1);
              lVar7 = lVar7 + -1;
            } while (lVar7 != 0);
          }
        }
        param_2 = (undefined8 *)((int)param_2 + param_1);
        param_6 = (undefined8 *)((int)param_6 + param_5);
      }
    }
  }
  else {
    _PixMapCopy4();
  }
  return;
}


// ==== .PixMapCopy8to16 @ 1005b3a0 ====

void .debug::_PixMapCopy8to16
               (int param_1,uint *param_2,uint param_3,int param_4,int param_5,undefined4 *param_6)

{
  undefined2 uVar1;
  undefined2 uVar2;
  uint uVar3;
  ulonglong uVar4;
  undefined4 *puVar5;
  uint *puVar6;
  int iVar7;
  
  if ((((uint)param_6 & 3) == 0) &&
     (uVar4 = ((ulonglong)param_3 & 0xf) * 0x10000000 - (ulonglong)(param_3 >> 0x1f),
     ((uVar4 & 0xfffffff) << 4 | (uVar4 & 0xffffffff) >> 0x1c) + (ulonglong)(param_3 >> 0x1f) == 0))
  {
    for (iVar7 = 0; iVar7 < param_4; iVar7 = iVar7 + 1) {
      uVar4 = (ulonglong)((uint)((int)param_3 >> 2) >> 4);
      puVar6 = param_2;
      puVar5 = param_6;
      if (0xf < (int)param_3 >> 2) {
        do {
          uVar3 = *puVar6;
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          *puVar5 = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                             *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[1] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[1];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[2] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                               *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[3] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[2];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[4] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                               *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[5] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[3];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[6] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                               *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[7] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[4];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[8] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                               *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[9] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[5];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[10] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0xb] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[6];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0xc] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                 *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0xd] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[7];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0xe] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                 *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0xf] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[8];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x10] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x11] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[9];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x12] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x13] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[10];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x14] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x15] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[0xb];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x16] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x17] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[0xc];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x18] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x19] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[0xd];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x1a] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x1b] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[0xe];
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x1c] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x1d] = CONCAT22(uVar1,uVar2);
          uVar3 = puVar6[0xf];
          puVar6 = puVar6 + 0x10;
          uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
          uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
          puVar5[0x1e] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                                  *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
          puVar5[0x1f] = CONCAT22(uVar1,uVar2);
          puVar5 = puVar5 + 0x20;
          uVar4 = uVar4 - 1;
        } while (uVar4 != 0);
      }
      param_2 = (uint *)((int)param_2 + param_1);
      param_6 = (undefined4 *)((int)param_6 + param_5);
    }
  }
  return;
}


// ==== .PixMapCopy8to16_NoRestriction @ 1005b790 ====

void .debug::_PixMapCopy8to16_NoRestriction
               (int param_1,uint *param_2,int param_3,int param_4,int param_5,undefined4 *param_6)

{
  undefined2 uVar1;
  undefined2 uVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  uint *puVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  ulonglong uVar10;
  
  uVar4 = param_3 >> 2;
  for (iVar8 = 0; iVar8 < param_4; iVar8 = iVar8 + 1) {
    uVar10 = (ulonglong)(uVar4 >> 4);
    puVar6 = param_2;
    uVar7 = uVar4;
    puVar5 = param_6;
    if (0xf < (int)uVar4) {
      do {
        uVar9 = *puVar6;
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        *puVar5 = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                           *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[1] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[1];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[2] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                             *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[3] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[2];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[4] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                             *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[5] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[3];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[6] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                             *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[7] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[4];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[8] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                             *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[9] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[5];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[10] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                              *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0xb] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[6];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0xc] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                               *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0xd] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[7];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0xe] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                               *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0xf] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[8];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x10] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x11] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[9];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        uVar7 = uVar7 - 0x10;
        puVar5[0x12] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x13] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[10];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x14] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x15] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[0xb];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x16] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x17] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[0xc];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x18] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x19] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[0xd];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x1a] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x1b] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[0xe];
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x1c] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x1d] = CONCAT22(uVar1,uVar2);
        uVar9 = puVar6[0xf];
        puVar6 = puVar6 + 0x10;
        uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 7 & 0x1fe));
        uVar2 = (&DAT_100b8858)[uVar9 & 0xff];
        puVar5[0x1e] = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0x17 & 0x1fe)),
                                *(undefined2 *)((int)&DAT_100b8858 + (uVar9 >> 0xf & 0x1fe)));
        puVar5[0x1f] = CONCAT22(uVar1,uVar2);
        puVar5 = puVar5 + 0x20;
        uVar10 = uVar10 - 1;
      } while (uVar10 != 0);
    }
    for (uVar9 = 0; (int)(uVar9 & 0xffff) < (int)uVar7; uVar9 = uVar9 + 1) {
      uVar3 = *puVar6;
      puVar6 = puVar6 + 1;
      uVar1 = *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 7 & 0x1fe));
      uVar2 = (&DAT_100b8858)[uVar3 & 0xff];
      *puVar5 = CONCAT22(*(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0x17 & 0x1fe)),
                         *(undefined2 *)((int)&DAT_100b8858 + (uVar3 >> 0xf & 0x1fe)));
      puVar5[1] = CONCAT22(uVar1,uVar2);
      puVar5 = puVar5 + 2;
    }
    param_2 = (uint *)((int)param_2 + param_1);
    param_6 = (undefined4 *)((int)param_6 + param_5);
  }
  return;
}


// ==== .PixMapCopy8to16_Transparent @ 1005bbb0 ====

void .debug::_PixMapCopy8to16_Transparent
               (int param_1,uint *param_2,int param_3,int param_4,int param_5,uint *param_6)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  longlong lVar6;
  
  for (iVar3 = 0; iVar3 < param_4; iVar3 = iVar3 + 1) {
    lVar6 = (longlong)(param_3 >> 2);
    puVar4 = param_2;
    puVar5 = param_6;
    if (0 < param_3 >> 2) {
      do {
        uVar1 = *puVar4;
        uVar2 = *puVar5;
        if ((uVar1 & 0xff000000) != 0) {
          uVar2 = (uint)*(ushort *)((int)&DAT_100b8858 + (uVar1 >> 0x17 & 0x1fe)) << 0x10 |
                  uVar2 & 0xffff;
        }
        if ((uVar1 & 0xff0000) != 0) {
          uVar2 = uVar2 & 0xffff0000 |
                  (uint)*(ushort *)((int)&DAT_100b8858 + (uVar1 >> 0xf & 0x1fe));
        }
        *puVar5 = uVar2;
        uVar2 = puVar5[1];
        if ((uVar1 & 0xff00) != 0) {
          uVar2 = (uint)*(ushort *)((int)&DAT_100b8858 + (uVar1 >> 7 & 0x1fe)) << 0x10 |
                  uVar2 & 0xffff;
        }
        if ((uVar1 & 0xff) != 0) {
          uVar2 = uVar2 & 0xffff0000 | (uint)(ushort)(&DAT_100b8858)[uVar1 & 0xff];
        }
        puVar5[1] = uVar2;
        lVar6 = lVar6 + -1;
        puVar4 = puVar4 + 1;
        puVar5 = puVar5 + 2;
      } while (lVar6 != 0);
    }
    param_2 = (uint *)((int)param_2 + param_1);
    param_6 = (uint *)((int)param_6 + param_5);
  }
  return;
}


// ==== .ScalePixMapCopy @ 1005bcb0 ====

void .debug::_ScalePixMapCopy
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,int param_7,
               undefined1 *param_8)

{
  uint uVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined1 *puVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  longlong lVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  longlong lVar13;
  longlong lVar14;
  longlong lVar15;
  longlong lVar16;
  longlong lVar17;
  longlong lVar18;
  
  lVar8 = (longlong)((param_1 << 0x10) / param_5);
  lVar3 = 0;
  sVar7 = 0;
  iVar5 = param_4;
  do {
    lVar11 = 0;
    if (param_6 <= sVar7) {
      return;
    }
    puVar4 = param_8;
    for (sVar6 = (short)param_5; uVar1 = (uint)((ulonglong)lVar11 >> 0x10), 0xf < sVar6;
        sVar6 = sVar6 + -0x10) {
      *puVar4 = *(undefined1 *)(iVar5 + (uVar1 & 0xffff));
      lVar9 = lVar11 + lVar8 + lVar8;
      lVar10 = lVar9 + lVar8;
      puVar4[1] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)(lVar11 + lVar8) >> 0x10) & 0xffff));
      lVar11 = lVar10 + lVar8;
      lVar12 = lVar11 + lVar8;
      puVar4[2] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar9 >> 0x10) & 0xffff));
      lVar9 = lVar12 + lVar8;
      lVar13 = lVar9 + lVar8;
      puVar4[3] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar10 >> 0x10) & 0xffff));
      lVar10 = lVar13 + lVar8;
      lVar14 = lVar10 + lVar8;
      puVar4[4] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar11 >> 0x10) & 0xffff));
      lVar15 = lVar14 + lVar8;
      lVar16 = lVar15 + lVar8;
      puVar4[5] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar12 >> 0x10) & 0xffff));
      lVar12 = lVar16 + lVar8;
      lVar17 = lVar12 + lVar8;
      puVar4[6] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar9 >> 0x10) & 0xffff));
      lVar9 = lVar17 + lVar8;
      lVar18 = lVar9 + lVar8;
      puVar4[7] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar13 >> 0x10) & 0xffff));
      lVar11 = lVar18 + lVar8;
      puVar4[8] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar10 >> 0x10) & 0xffff));
      puVar4[9] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar14 >> 0x10) & 0xffff));
      puVar4[10] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar15 >> 0x10) & 0xffff));
      puVar4[0xb] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar16 >> 0x10) & 0xffff));
      puVar4[0xc] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar12 >> 0x10) & 0xffff));
      puVar4[0xd] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar17 >> 0x10) & 0xffff));
      puVar4[0xe] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar9 >> 0x10) & 0xffff));
      puVar4[0xf] = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar18 >> 0x10) & 0xffff));
      puVar4 = puVar4 + 0x10;
    }
    switch(sVar6) {
    case 0xf:
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + (uVar1 & 0xffff));
      puVar4 = puVar4 + 1;
    case 0xe:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 0xd:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 0xc:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 0xb:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 10:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 9:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 8:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 7:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 6:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 5:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 4:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 3:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 2:
      uVar2 = (ulonglong)lVar11 >> 0x10;
      lVar11 = lVar11 + lVar8;
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)uVar2 & 0xffff));
      puVar4 = puVar4 + 1;
    case 1:
      *puVar4 = *(undefined1 *)(iVar5 + ((uint)((ulonglong)lVar11 >> 0x10) & 0xffff));
    default:
      lVar3 = lVar3 + (param_2 << 0x10) / param_6;
      param_8 = param_8 + param_7;
      iVar5 = param_4 + param_3 * ((uint)((ulonglong)lVar3 >> 0x10) & 0xffff);
      sVar7 = sVar7 + 1;
    }
  } while( true );
}


// ==== .DrawGroundTilesPPC5 @ 1005bfa0 ====

void .debug::_DrawGroundTilesPPC5
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
               ushort *param_7,undefined4 *param_8)

{
  int iVar1;
  char cVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  int *piVar8;
  int iVar9;
  int iVar10;
  uint uVar11;
  int iVar12;
  undefined4 *puVar13;
  uint uVar14;
  uint uVar15;
  undefined1 *puVar16;
  ulonglong uVar17;
  longlong lVar18;
  longlong lVar19;
  uint uVar21;
  longlong lVar20;
  uint uVar22;
  undefined4 *puVar23;
  int iVar24;
  undefined1 *puVar25;
  uint uVar26;
  uint uVar27;
  ulonglong uVar28;
  uint uVar29;
  uint uVar30;
  ulonglong uVar31;
  undefined1 *puVar32;
  undefined1 *puVar33;
  undefined1 *puVar34;
  undefined1 *puVar35;
  ulonglong uVar36;
  
  if (((param_1 != 0) && (param_7 != (ushort *)0x0)) && (0 < param_3)) {
    uVar14 = (uint)(((ulonglong)((longlong)param_5 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_5 * 0x5555) >> 0x10) & 0xffff;
    uVar15 = (uint)(((ulonglong)((longlong)param_6 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_6 * 0x5555) >> 0x10) & 0xffff;
    piVar8 = (int *)**(int **)(param_1 + 2);
    uVar3 = *(ushort *)(piVar8 + 1);
    uVar4 = *(ushort *)(piVar8 + 3);
    uVar5 = *(ushort *)(piVar8 + 2);
    iVar12 = (int)((((ulonglong)uVar4 - (ulonglong)uVar5 & 0xffffffff) >> 1) << 0x10);
    uVar21 = ((uint)*(ushort *)((int)piVar8 + 10) - (uint)*(ushort *)((int)piVar8 + 6)) - 1;
    puVar13 = (undefined4 *)((*piVar8 + 0x1fU & 0xffffffe0) + uVar21 * (uVar3 & 0x3fff));
    uVar6 = *param_7;
    uVar7 = param_7[1];
    uVar28 = (ulonglong)(uint)(1 << (uVar6 & 0x3f)) - 1;
    uVar30 = (1 << (uVar7 & 0x3f)) - 1;
    puVar25 = (undefined1 *)*param_8;
    iVar9 = param_8[1];
    iVar10 = param_8[2];
    iVar24 = (uVar21 >> 1) + 1;
    while (1 < iVar24) {
      puVar13 = (undefined4 *)((int)puVar13 - (uVar3 & 0x3fff));
      puVar25 = puVar25 + -iVar9;
      iVar1 = (int)((uint)(((ulonglong)((longlong)param_3 * -0xc00000) >> 0x20) << 0x10) |
                   param_3 * -0xc0 & 0xffffU) / (iVar24 + 1);
      iVar24 = iVar24 + -1;
      uVar21 = (uint)((((longlong)iVar1 & 0x3ffffffffffU) >> 10) << 0x10) | iVar1 * 0x40 & 0xffffU;
      uVar22 = (uint)(((ulonglong)((longlong)iVar1 * -0x5555) >> 0x20) << 0x10) |
               (uint)((ulonglong)((longlong)iVar1 * -0x5555) >> 0x10) & 0xffff;
      uVar17 = ((ulonglong)((longlong)(int)uVar22 * (longlong)(int)uVar15) >> 0x20 & 0xffff) << 0x10
               | ((longlong)(int)uVar22 * (longlong)(int)uVar15 & 0xffffffffU) >> 0x10;
      lVar18 = -(((ulonglong)((longlong)(int)uVar22 * (longlong)(int)uVar14) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar22 * (longlong)(int)uVar14 & 0xffffffffU) >> 0x10);
      lVar19 = ((((ulonglong)((longlong)(int)uVar21 * (longlong)(int)uVar14) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar21 * (longlong)(int)uVar14 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_2 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_2 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)(int)uVar17 * (longlong)iVar12) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)(int)uVar17 * (longlong)iVar12 & 0xffffffffU) >> 0x10);
      lVar20 = ((((ulonglong)((longlong)(int)uVar21 * (longlong)(int)uVar15) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar21 * (longlong)(int)uVar15 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_4 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_4 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)(int)lVar18 * (longlong)iVar12) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)(int)lVar18 * (longlong)iVar12 & 0xffffffffU) >> 0x10);
      uVar36 = ((ulonglong)uVar4 - (ulonglong)uVar5 & 0xffffffff) >> 2;
      puVar23 = puVar13;
      puVar16 = puVar25;
      do {
        uVar21 = (int)lVar19 >> 0x10;
        uVar22 = (int)lVar20 >> 0x10;
        uVar31 = (ulonglong)(int)uVar22;
        uVar26 = (uint)uVar6;
        cVar2 = *(char *)(param_7 + (((uVar22 >> (uVar6 & 0x3f) & uVar30) << (uVar7 & 0x3f)) +
                                    (uVar21 >> (uVar26 & 0x3f) & uVar30)) * 4 + 3 + 2);
        iVar1 = *(int *)(param_7 +
                        (((uVar22 >> (uVar6 & 0x3f) & uVar30) << (uVar7 & 0x3f)) +
                        (uVar21 >> (uVar26 & 0x3f) & uVar30)) * 4 + 3);
        uVar22 = (uint)uVar28;
        if (cVar2 == '\0') {
          puVar32 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar21 & uVar22));
        }
        else if (cVar2 == '\x01') {
          puVar32 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar22 - (uVar21 & uVar22)));
        }
        else if (cVar2 == '\x02') {
          puVar32 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar21 & uVar22));
        }
        else {
          puVar32 = puVar16;
          if (cVar2 == '\x03') {
            puVar32 = (undefined1 *)
                      (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) <<
                                                      2)) + (uVar22 - (uVar21 & uVar22)));
          }
        }
        puVar33 = puVar16 + 1;
        uVar21 = (int)(lVar19 + uVar17) >> 0x10;
        uVar11 = (int)(lVar20 + lVar18) >> 0x10;
        uVar31 = (ulonglong)(int)uVar11;
        uVar29 = (uint)uVar7;
        cVar2 = *(char *)(param_7 + (((uVar11 >> (uVar26 & 0x3f) & uVar30) << (uVar29 & 0x3f)) +
                                    (uVar21 >> (uVar26 & 0x3f) & uVar30)) * 4 + 3 + 2);
        iVar1 = *(int *)(param_7 +
                        (((uVar11 >> (uVar26 & 0x3f) & uVar30) << (uVar29 & 0x3f)) +
                        (uVar21 >> (uVar26 & 0x3f) & uVar30)) * 4 + 3);
        if (cVar2 == '\0') {
          puVar33 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar21 & uVar22));
        }
        else if (cVar2 == '\x01') {
          puVar33 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar22 - (uVar21 & uVar22)));
        }
        else if (cVar2 == '\x02') {
          puVar33 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar21 & uVar22));
        }
        else if (cVar2 == '\x03') {
          puVar33 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar22 - (uVar21 & uVar22)));
        }
        puVar34 = puVar16 + 2;
        lVar19 = lVar19 + uVar17 + uVar17;
        lVar20 = lVar20 + lVar18 + lVar18;
        uVar21 = (int)lVar19 >> 0x10;
        uVar11 = (int)lVar20 >> 0x10;
        uVar31 = (ulonglong)(int)uVar11;
        uVar27 = (uint)uVar6;
        cVar2 = *(char *)(param_7 + (((uVar11 >> (uVar26 & 0x3f) & uVar30) << (uVar29 & 0x3f)) +
                                    (uVar21 >> (uVar27 & 0x3f) & uVar30)) * 4 + 3 + 2);
        iVar1 = *(int *)(param_7 +
                        (((uVar11 >> (uVar26 & 0x3f) & uVar30) << (uVar29 & 0x3f)) +
                        (uVar21 >> (uVar27 & 0x3f) & uVar30)) * 4 + 3);
        if (cVar2 == '\0') {
          puVar34 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar21 & uVar22));
        }
        else if (cVar2 == '\x01') {
          puVar34 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar22 - (uVar21 & uVar22)));
        }
        else if (cVar2 == '\x02') {
          puVar34 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar21 & uVar22));
        }
        else if (cVar2 == '\x03') {
          puVar34 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar22 - (uVar21 & uVar22)));
        }
        puVar35 = puVar16 + 3;
        lVar19 = lVar19 + uVar17;
        lVar20 = lVar20 + lVar18;
        uVar21 = (int)lVar19 >> 0x10;
        uVar26 = (int)lVar20 >> 0x10;
        uVar31 = (ulonglong)(int)uVar26;
        cVar2 = *(char *)(param_7 + (((uVar26 >> (uVar27 & 0x3f) & uVar30) << (uVar29 & 0x3f)) +
                                    (uVar21 >> (uVar27 & 0x3f) & uVar30)) * 4 + 3 + 2);
        iVar1 = *(int *)(param_7 +
                        (((uVar26 >> (uVar27 & 0x3f) & uVar30) << (uVar29 & 0x3f)) +
                        (uVar21 >> (uVar27 & 0x3f) & uVar30)) * 4 + 3);
        if (cVar2 == '\0') {
          puVar35 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar21 & uVar22));
        }
        else if (cVar2 == '\x01') {
          puVar35 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar31 & uVar28 & 0xffffffff) << 2)) +
                    (uVar22 - (uVar21 & uVar22)));
        }
        else if (cVar2 == '\x02') {
          puVar35 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar21 & uVar22));
        }
        else if (cVar2 == '\x03') {
          puVar35 = (undefined1 *)
                    (iVar1 + *(int *)(iVar10 + (int)((uVar28 - (uVar31 & uVar28) & 0xffffffff) << 2)
                                     ) + (uVar22 - (uVar21 & uVar22)));
        }
        puVar16 = puVar16 + 4;
        lVar19 = lVar19 + uVar17;
        lVar20 = lVar20 + lVar18;
        *puVar23 = CONCAT31(CONCAT21(CONCAT11(*puVar32,*puVar33),*puVar34),*puVar35);
        puVar23 = puVar23 + 1;
        uVar36 = uVar36 - 1;
      } while (uVar36 != 0);
    }
  }
  return;
}


// ==== .DrawGroundTilesC2 @ 1005c5b0 ====

void .debug::_DrawGroundTilesC2
               (undefined8 param_1,undefined8 param_2,longlong param_3,int param_4,longlong param_5,
               longlong param_6,longlong param_7,ulonglong param_8)

{
  float fVar1;
  uint uVar2;
  float fVar3;
  float fVar4;
  char cVar5;
  float fVar6;
  undefined *puVar7;
  undefined *puVar8;
  undefined *puVar9;
  short sVar10;
  short sVar11;
  float *pfVar12;
  int iVar13;
  float fVar14;
  float fVar15;
  int *piVar16;
  undefined **ppuVar17;
  float *pfVar18;
  short *psVar19;
  short sVar21;
  uint uVar20;
  ulonglong uVar22;
  undefined1 *puVar24;
  longlong lVar23;
  undefined1 *puVar25;
  undefined **ppuVar26;
  undefined **ppuVar27;
  undefined **ppuVar28;
  undefined1 *puVar29;
  ulonglong uVar30;
  longlong lVar31;
  undefined8 extraout_f1;
  double dVar32;
  double dVar33;
  undefined8 uVar34;
  double dVar35;
  double dVar36;
  int in_stack_00000038;
  int in_stack_0000003c;
  int in_stack_00000040;
  undefined8 local_70;
  
  ppuVar17 = &_toc;
  pfVar18 = (float *)FUN_1009c618();
  ppuVar26 = ppuVar17 + 0x14e3;
  ppuVar27 = ppuVar17 + 0x14e2;
  ppuVar28 = ppuVar17 + 0x14e4;
  pfVar12 = (float *)ppuVar17[-0x1c5f];
  if ((param_3 != 0) && (*pfVar12 < pfVar18[1])) {
    dVar36 = (double)((pfVar18[2] * -(float)*ppuVar28) / pfVar12[1]);
    dVar35 = (double)((*pfVar18 * (float)ppuVar17[0x14e5]) / pfVar12[1]);
    uVar34 = extraout_f1;
    dVar32 = (double)_FastCosDegrees();
    dVar33 = (double)_FastSinDegrees(uVar34);
    fVar6 = pfVar18[1];
    puVar7 = *ppuVar28;
    puVar8 = *ppuVar27;
    fVar3 = (float)(dVar32 / (double)pfVar12[1]);
    iVar13 = (int)((param_8 & 0xffffffff) >> 0x1f) + (int)param_8 >> 1;
    puVar9 = *ppuVar26;
    psVar19 = (short *)param_3;
    sVar10 = *psVar19;
    fVar4 = (float)(dVar33 / (double)pfVar12[1]);
    sVar11 = psVar19[1];
    sVar21 = (short)(1 << ((int)sVar10 & 0x3fU)) + -1;
    uVar22 = (ulonglong)sVar21;
    uVar20 = (uint)(short)((short)(1 << ((int)sVar11 & 0x3fU)) + -1);
    puVar29 = (undefined1 *)(in_stack_00000038 + in_stack_00000040 * in_stack_0000003c);
    param_5 = param_5 + (longlong)(int)param_8 * (longlong)(int)param_6;
    while (iVar13 < (int)param_8) {
      param_8 = param_8 - 1;
      puVar29 = puVar29 + -in_stack_0000003c;
      local_70 = (double)CONCAT44(0x43300000,(int)param_8 - (iVar13 + -1) ^ 0x80000000);
      param_5 = param_5 - param_6;
      fVar1 = ((-fVar6 * (float)puVar7 * (float)puVar8) / (float)puVar9) /
              (float)(local_70 - *(double *)ppuVar17[-0x1c60]);
      fVar14 = fVar1 * -(float)*ppuVar28;
      fVar15 = (fVar1 * (float)*ppuVar26) / (float)*ppuVar27;
      dVar32 = (double)(fVar14 * fVar4) + dVar35;
      fVar1 = (float)((double)(fVar14 * fVar3) + dVar36);
      lVar23 = param_5;
      lVar31 = param_7;
      puVar25 = puVar29;
      if (0 < (int)param_7) {
        do {
          uVar2 = (uint)dVar32;
          uVar30 = (ulonglong)(uint)(int)fVar1;
          piVar16 = (int *)(psVar19 +
                           (((uVar20 & (int)fVar1 >> ((int)sVar10 & 0x3fU)) << ((int)sVar11 & 0x3fU)
                            ) + (uVar20 & (int)uVar2 >> ((int)sVar10 & 0x3fU))) * 4 + 3);
          cVar5 = *(char *)(piVar16 + 1);
          puVar24 = (undefined1 *)lVar23;
          if (cVar5 == '\x02') {
            *puVar24 = *(undefined1 *)
                        ((uVar2 & (int)sVar21) +
                        *piVar16 +
                        *(int *)(param_4 + (int)((uVar22 - (uVar22 & uVar30) & 0xffffffff) << 2)));
          }
          else if (cVar5 < '\x02') {
            if (cVar5 == '\0') {
              *puVar24 = *(undefined1 *)
                          ((uVar2 & (int)sVar21) +
                          *piVar16 + *(int *)(param_4 + (int)((uVar30 & uVar22) << 2)));
            }
            else {
              if (cVar5 < '\0') goto LAB_1005c874;
              *puVar24 = *(undefined1 *)
                          (((int)sVar21 - ((int)sVar21 & uVar2)) +
                          *piVar16 + *(int *)(param_4 + (int)((uVar30 & uVar22) << 2)));
            }
          }
          else if (cVar5 < '\x04') {
            *puVar24 = *(undefined1 *)
                        (((int)sVar21 - ((int)sVar21 & uVar2)) +
                        *piVar16 +
                        *(int *)(param_4 + (int)((uVar22 - (uVar22 & uVar30) & 0xffffffff) << 2)));
          }
          else {
LAB_1005c874:
            *puVar24 = *puVar25;
          }
          lVar23 = lVar23 + 1;
          dVar32 = (double)(float)dVar32 + -(double)(fVar15 * -fVar3);
          puVar25 = puVar25 + 1;
          fVar1 = fVar1 + -(fVar15 * fVar4);
          lVar31 = lVar31 + -1;
        } while (lVar31 != 0);
      }
    }
  }
  FUN_1009c668();
  return;
}


// ==== .DrawBoardTilesC @ 1005c8e0 ====

void .debug::_DrawBoardTilesC
               (undefined8 param_1,undefined8 param_2,float *param_3,undefined8 param_4,
               undefined8 param_5,undefined8 param_6,char param_7)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined1 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  
  uVar6 = _FastSinDegrees();
  uVar7 = _FastCosDegrees(param_1);
  uVar6 = .glue::X2Fix(uVar6);
  uVar7 = .glue::X2Fix(uVar7);
  uVar1 = .glue::X2Fix((double)*param_3);
  uVar2 = .glue::X2Fix((double)param_3[1]);
  uVar3 = .glue::X2Fix((double)param_3[2]);
  uVar4 = .glue::GetPortPixMap(param_2);
  uVar5 = .glue::HGetState();
  if (param_7 == '\0') {
    _DrawBoardTilesPPC_NORMAL(param_2,uVar1,uVar2,uVar3,uVar6,uVar7,param_5,param_6);
  }
  else {
    _DrawBoardTilesPPC_PD2(param_2,uVar1,uVar2,uVar3,uVar6,uVar7,param_5,param_6);
  }
  .glue::HSetState(uVar4,uVar5);
  return;
}


// ==== .DrawBoardTilesBB @ 1005ca50 ====

void .debug::_DrawBoardTilesBB
               (undefined8 param_1,float *param_2,undefined8 param_3,undefined8 param_4,
               undefined8 param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined1 uVar5;
  
  uVar1 = .glue::X2Fix((double)*param_2);
  uVar2 = .glue::X2Fix((double)param_2[1]);
  uVar3 = .glue::X2Fix((double)param_2[2]);
  uVar4 = .glue::GetPortPixMap(param_1);
  uVar5 = .glue::HGetState();
  _DrawBoardTilesPPC_BoardBuffer_NoRotation(param_1,uVar1,uVar2,uVar3,param_3,0,param_4,param_5);
  .glue::HSetState(uVar4,uVar5);
  return;
}


// ==== .DrawBoardTilesPPC_BoardBuffer_NoRotation @ 1005cb30 ====

void .debug::_DrawBoardTilesPPC_BoardBuffer_NoRotation
               (int param_1,int param_2,int param_3,int param_4,int param_5,undefined8 param_6,
               int param_7,int param_8)

{
  int iVar1;
  int *piVar2;
  ulonglong uVar3;
  int iVar4;
  uint *puVar5;
  ulonglong uVar6;
  longlong in_r13;
  longlong lVar7;
  ulonglong uVar8;
  int iVar9;
  longlong lVar10;
  longlong lVar11;
  longlong lVar12;
  ulonglong uVar13;
  uint uVar15;
  ulonglong uVar14;
  uint uVar17;
  ulonglong uVar16;
  int iVar18;
  uint *puVar19;
  int iVar20;
  int iVar21;
  uint uVar22;
  ulonglong uVar23;
  
  if (((param_1 != 0) && (param_7 != 0)) && (0 < param_3)) {
    uVar23 = (ulonglong)(uint)(1 << (param_8 + 0xfU & 0x3f));
    piVar2 = (int *)**(int **)(param_1 + 2);
    uVar22 = *(ushort *)(piVar2 + 1) & 0x3fff;
    iVar4 = (int)((((ulonglong)*(ushort *)(piVar2 + 3) - (ulonglong)*(ushort *)(piVar2 + 2) &
                   0xffffffff) >> 1) << 0x10);
    iVar20 = (uint)*(ushort *)((int)piVar2 + 10) - (uint)*(ushort *)((int)piVar2 + 6);
    iVar21 = iVar20 + -1;
    puVar5 = (uint *)((*piVar2 + 0x1fU & 0xffffffe0) + *(ushort *)((int)piVar2 + 10) * uVar22);
    uVar3 = ((ulonglong)*(ushort *)(piVar2 + 3) - (ulonglong)*(ushort *)(piVar2 + 2) & 0xffffffff)
            >> 2;
    while (0x1f < iVar21) {
      puVar5 = (uint *)((int)puVar5 - uVar22);
      iVar1 = (int)((uint)(((ulonglong)((longlong)param_3 * -0xc00000) >> 0x20) << 0x10) |
                   param_3 * -0xc0 & 0xffffU) / (iVar21 + 1);
      iVar21 = iVar21 + -1;
      uVar15 = (uint)((((longlong)iVar1 & 0x3ffffffffffU) >> 10) << 0x10) | iVar1 * 0x40 & 0xffffU;
      uVar17 = (uint)(((ulonglong)((longlong)iVar1 * -0x5555) >> 0x20) << 0x10) |
               (uint)((ulonglong)((longlong)iVar1 * -0x5555) >> 0x10) & 0xffff;
      uVar14 = ((ulonglong)((longlong)(int)uVar15 * 0x5555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)(int)uVar15 * 0x5555 & 0xffffffffU) >> 0x10;
      if (iVar21 == iVar20 + -2) {
        in_r13 = (uVar14 - uVar23) + -0x1000000;
      }
      if ((int)(uVar14 - in_r13) < 1) {
        do {
          uVar23 = uVar3;
          puVar19 = puVar5;
          do {
            *puVar19 = 0xffffffff;
            puVar19 = puVar19 + 1;
            uVar23 = uVar23 - 1;
          } while (uVar23 != 0);
          puVar5 = (uint *)((int)puVar5 - uVar22);
          iVar21 = iVar21 + -1;
        } while (0x1f < iVar21);
        return;
      }
      iVar1 = *(int *)(param_5 + ((uint)((uVar14 - in_r13 & 0xffffffff) >> 0xe) & 0xffc));
      uVar8 = ((ulonglong)((longlong)(int)uVar17 * 0x5555) >> 0x20 & 0xffff) << 0x10 |
              ((longlong)(int)uVar17 * 0x5555 & 0xffffffffU) >> 0x10;
      iVar9 = (int)uVar8;
      uVar16 = ((ulonglong)((longlong)iVar9 * (longlong)iVar4) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)iVar9 * (longlong)iVar4 & 0xffffffffU) >> 0x10;
      uVar6 = 0;
      iVar18 = (int)uVar16;
      if (iVar1 < iVar18) {
        uVar6 = ((longlong)((iVar18 - iVar1) / iVar9) + 2U & 0xffffffff) >> 2;
      }
      lVar10 = ((((ulonglong)((longlong)param_2 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
                ((longlong)param_2 * 0x155555 & 0xffffffffU) >> 0x10) - uVar16) - uVar23;
      puVar19 = puVar5;
      if ((int)uVar6 != 0) {
        uVar16 = uVar6;
        do {
          *puVar19 = 0xffffffff;
          puVar19 = puVar19 + 1;
          uVar16 = uVar16 - 1;
        } while (uVar16 != 0);
        iVar1 = (int)(uVar6 << 0x12);
        lVar10 = lVar10 + (((ulonglong)((longlong)iVar9 * (longlong)iVar1) >> 0x20 & 0xffff) << 0x10
                          | ((longlong)iVar9 * (longlong)iVar1 & 0xffffffffU) >> 0x10);
      }
      lVar7 = uVar3 + uVar6 * -2;
      uVar14 = (((uVar14 + (((ulonglong)((longlong)param_4 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
                           ((longlong)param_4 * 0x155555 & 0xffffffffU) >> 0x10)) - uVar23) +
                0x1000000 & 0xffffffff) >> 6 & 0xffc00;
      do {
        uVar16 = (ulonglong)lVar10 >> 0x10;
        uVar15 = (uint)uVar14;
        lVar11 = lVar10 + uVar8;
        lVar12 = lVar11 + uVar8;
        uVar13 = lVar12 + uVar8;
        uVar14 = (uVar13 & 0xffffffff) >> 0x10 & 0x3ff | uVar14 & 0xfffffffffffffc00;
        lVar10 = uVar13 + uVar8;
        *puVar19 = (uint)*(byte *)(param_7 +
                                  ((uint)((ulonglong)lVar12 >> 0x10) & 0x3ff | uVar15 & 0xfffffc00))
                   << 8 | (uint)*(byte *)(param_7 +
                                         ((uint)((ulonglong)lVar11 >> 0x10) & 0x3ff |
                                         uVar15 & 0xfffffc00)) << 0x10 |
                          (uint)*(byte *)(param_7 + ((uint)uVar16 & 0x3ff | uVar15 & 0xfffffc00)) <<
                          0x18 | (uint)*(byte *)(param_7 + (int)uVar14);
        puVar19 = puVar19 + 1;
        lVar7 = lVar7 + -1;
      } while (lVar7 != 0);
      if ((int)uVar6 != 0) {
        do {
          *puVar19 = 0xffffffff;
          puVar19 = puVar19 + 1;
          uVar6 = uVar6 - 1;
        } while (uVar6 != 0);
      }
    }
  }
  return;
}


// ==== .DrawBoardTilesPPC_NORMAL @ 1005ce00 ====

void .debug::_DrawBoardTilesPPC_NORMAL
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
               ushort *param_7,int param_8)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  int *piVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  uint *puVar12;
  uint uVar13;
  uint uVar14;
  ulonglong uVar15;
  longlong lVar16;
  longlong lVar17;
  uint uVar19;
  longlong lVar18;
  uint uVar20;
  uint *puVar21;
  int iVar22;
  int iVar23;
  uint uVar24;
  ulonglong uVar25;
  uint uVar26;
  ulonglong uVar27;
  uint uVar28;
  uint uVar29;
  ulonglong uVar30;
  
  if (((param_1 != 0) && (param_7 != (ushort *)0x0)) && (0 < param_3)) {
    uVar13 = (uint)(((ulonglong)((longlong)param_5 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_5 * 0x5555) >> 0x10) & 0xffff;
    uVar14 = (uint)(((ulonglong)((longlong)param_6 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_6 * 0x5555) >> 0x10) & 0xffff;
    uVar1 = *param_7;
    uVar2 = param_7[1];
    uVar25 = (ulonglong)(uint)(1 << (uVar1 & 0x3f)) - 1;
    uVar27 = (ulonglong)(uint)(1 << (uVar2 & 0x3f)) - 1;
    piVar6 = (int *)**(int **)(param_1 + 2);
    uVar3 = *(ushort *)(piVar6 + 1);
    uVar4 = *(ushort *)(piVar6 + 3);
    uVar5 = *(ushort *)(piVar6 + 2);
    iVar10 = (int)((((ulonglong)uVar4 - (ulonglong)uVar5 & 0xffffffff) >> 1) << 0x10);
    puVar12 = (uint *)((*piVar6 + 0x1fU & 0xffffffe0) +
                      (uint)*(ushort *)((int)piVar6 + 10) * (uVar3 & 0x3fff));
    iVar23 = (uint)*(ushort *)((int)piVar6 + 10) - (uint)*(ushort *)((int)piVar6 + 6);
    while (iVar22 = iVar23 + -1, 0x1f < iVar22) {
      puVar12 = (uint *)((int)puVar12 - (uVar3 & 0x3fff));
      iVar23 = (int)((uint)(((ulonglong)((longlong)param_3 * -0xc00000) >> 0x20) << 0x10) |
                    param_3 * -0xc0 & 0xffffU) / iVar23;
      uVar19 = (uint)((((longlong)iVar23 & 0x3ffffffffffU) >> 10) << 0x10) | iVar23 * 0x40 & 0xffffU
      ;
      uVar20 = (uint)(((ulonglong)((longlong)iVar23 * -0x5555) >> 0x20) << 0x10) |
               (uint)((ulonglong)((longlong)iVar23 * -0x5555) >> 0x10) & 0xffff;
      uVar15 = ((ulonglong)((longlong)(int)uVar20 * (longlong)(int)uVar14) >> 0x20 & 0xffff) << 0x10
               | ((longlong)(int)uVar20 * (longlong)(int)uVar14 & 0xffffffffU) >> 0x10;
      lVar16 = -(((ulonglong)((longlong)(int)uVar20 * (longlong)(int)uVar13) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar20 * (longlong)(int)uVar13 & 0xffffffffU) >> 0x10);
      lVar17 = ((((ulonglong)((longlong)(int)uVar19 * (longlong)(int)uVar13) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar19 * (longlong)(int)uVar13 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_2 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_2 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)(int)uVar15 * (longlong)iVar10) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)(int)uVar15 * (longlong)iVar10 & 0xffffffffU) >> 0x10);
      lVar18 = ((((ulonglong)((longlong)(int)uVar19 * (longlong)(int)uVar14) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar19 * (longlong)(int)uVar14 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_4 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_4 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)(int)lVar16 * (longlong)iVar10) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)(int)lVar16 * (longlong)iVar10 & 0xffffffffU) >> 0x10);
      uVar30 = ((ulonglong)uVar4 - (ulonglong)uVar5 & 0xffffffff) >> 2;
      puVar21 = puVar12;
      do {
        uVar19 = (int)lVar17 >> 0x10;
        uVar20 = (int)lVar18 >> 0x10;
        uVar28 = uVar20 >> (uVar1 & 0x3f);
        uVar24 = (uint)uVar1;
        uVar29 = (uint)uVar27;
        uVar11 = (uint)uVar25;
        if ((((ulonglong)uVar28 & ~uVar27) == 0) &&
           (((ulonglong)(uVar19 >> (uVar24 & 0x3f)) & ~uVar27) == 0)) {
          uVar19 = (uint)*(byte *)(*(int *)((int)param_7 +
                                           (int)(((ulonglong)((uVar28 & uVar29) << (uVar2 & 0x3f)) +
                                                  (uVar19 >> (uVar24 & 0x3f) & uVar27) & 0xffffffff)
                                                << 3) + 6) +
                                   *(int *)(param_8 +
                                           (int)(((longlong)(int)uVar20 & uVar25 & 0xffffffff) << 2)
                                           ) + (uVar19 & uVar11));
        }
        else {
          uVar19 = 0xff;
        }
        uVar20 = (int)(lVar17 + uVar15) >> 0x10;
        uVar28 = (int)(lVar18 + lVar16) >> 0x10;
        uVar7 = uVar28 >> (uVar24 & 0x3f);
        uVar26 = (uint)uVar2;
        if ((((ulonglong)uVar7 & ~uVar27) == 0) &&
           (((ulonglong)(uVar20 >> (uVar24 & 0x3f)) & ~uVar27) == 0)) {
          uVar20 = (uint)*(byte *)(*(int *)((int)param_7 +
                                           (int)(((ulonglong)((uVar7 & uVar29) << (uVar26 & 0x3f)) +
                                                  (uVar20 >> (uVar24 & 0x3f) & uVar27) & 0xffffffff)
                                                << 3) + 6) +
                                   *(int *)(param_8 +
                                           (int)(((longlong)(int)uVar28 & uVar25 & 0xffffffff) << 2)
                                           ) + (uVar20 & uVar11));
        }
        else {
          uVar20 = 0xff;
        }
        lVar17 = lVar17 + uVar15 + uVar15;
        lVar18 = lVar18 + lVar16 + lVar16;
        uVar28 = (int)lVar17 >> 0x10;
        uVar7 = (int)lVar18 >> 0x10;
        uVar8 = uVar7 >> (uVar24 & 0x3f);
        if ((((ulonglong)uVar8 & ~uVar27) == 0) &&
           (((ulonglong)(uVar28 >> (uVar24 & 0x3f)) & ~uVar27) == 0)) {
          uVar28 = (uint)*(byte *)(*(int *)((int)param_7 +
                                           (int)(((ulonglong)((uVar8 & uVar29) << (uVar26 & 0x3f)) +
                                                  (uVar28 >> (uVar24 & 0x3f) & uVar27) & 0xffffffff)
                                                << 3) + 6) +
                                   *(int *)(param_8 +
                                           (int)(((longlong)(int)uVar7 & uVar25 & 0xffffffff) << 2))
                                  + (uVar28 & uVar11));
        }
        else {
          uVar28 = 0xff;
        }
        lVar17 = lVar17 + uVar15;
        lVar18 = lVar18 + lVar16;
        uVar7 = (int)lVar17 >> 0x10;
        uVar8 = (int)lVar18 >> 0x10;
        uVar9 = uVar8 >> (uVar24 & 0x3f);
        if ((((ulonglong)uVar9 & ~uVar27) == 0) &&
           (((ulonglong)(uVar7 >> (uVar24 & 0x3f)) & ~uVar27) == 0)) {
          uVar29 = (uint)*(byte *)(*(int *)((int)param_7 +
                                           (int)(((ulonglong)((uVar9 & uVar29) << (uVar26 & 0x3f)) +
                                                  (uVar7 >> (uVar24 & 0x3f) & uVar27) & 0xffffffff)
                                                << 3) + 6) +
                                   *(int *)(param_8 +
                                           (int)(((longlong)(int)uVar8 & uVar25 & 0xffffffff) << 2))
                                  + (uVar7 & uVar11));
        }
        else {
          uVar29 = 0xff;
        }
        lVar17 = lVar17 + uVar15;
        lVar18 = lVar18 + lVar16;
        *puVar21 = ((uVar19 << 8 | uVar20) << 8 | uVar28) << 8 | uVar29;
        puVar21 = puVar21 + 1;
        uVar30 = uVar30 - 1;
        iVar23 = iVar22;
      } while (uVar30 != 0);
    }
  }
  return;
}


// ==== .DrawBoardTilesPPC_PD2 @ 1005d1f0 ====

void .debug::_DrawBoardTilesPPC_PD2
               (int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
               ushort *param_7,int param_8)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  int *piVar5;
  uint uVar6;
  uint uVar7;
  longlong lVar8;
  longlong lVar9;
  int iVar10;
  uint *puVar11;
  uint uVar12;
  uint uVar13;
  uint *puVar14;
  ulonglong uVar15;
  int iVar16;
  ulonglong uVar17;
  int iVar18;
  longlong lVar19;
  uint uVar21;
  longlong lVar20;
  uint uVar22;
  uint *puVar23;
  int iVar24;
  uint uVar25;
  uint *puVar26;
  uint uVar27;
  ulonglong uVar28;
  ulonglong uVar29;
  
  if (((param_1 != 0) && (param_7 != (ushort *)0x0)) && (0 < param_3)) {
    uVar12 = (uint)(((ulonglong)((longlong)param_5 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_5 * 0x5555) >> 0x10) & 0xffff;
    uVar13 = (uint)(((ulonglong)((longlong)param_6 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_6 * 0x5555) >> 0x10) & 0xffff;
    uVar1 = *param_7;
    uVar2 = param_7[1];
    uVar28 = (ulonglong)(uint)(1 << (uVar1 & 0x3f)) - 1;
    uVar29 = (ulonglong)(uint)(1 << (uVar2 & 0x3f)) - 1;
    piVar5 = (int *)**(int **)(param_1 + 2);
    uVar25 = *(ushort *)(piVar5 + 1) & 0x3fff;
    uVar3 = *(ushort *)(piVar5 + 3);
    uVar4 = *(ushort *)(piVar5 + 2);
    iVar10 = (int)((((ulonglong)uVar3 - (ulonglong)uVar4 & 0xffffffff) >> 1) << 0x10);
    iVar24 = ((uint)*(ushort *)((int)piVar5 + 10) - (uint)*(ushort *)((int)piVar5 + 6)) + -1;
    puVar11 = (uint *)((*piVar5 + 0x1fU & 0xffffffe0) + *(ushort *)((int)piVar5 + 10) * uVar25);
    puVar26 = (uint *)((int)puVar11 - uVar25);
    while (0x1f < iVar24) {
      puVar11 = (uint *)((int)puVar11 + uVar25 * -2);
      puVar26 = (uint *)((int)puVar26 + uVar25 * -2);
      iVar16 = (int)((uint)(((ulonglong)((longlong)param_3 * -0xc00000) >> 0x20) << 0x10) |
                    param_3 * -0xc0 & 0xffffU) / (iVar24 + 1);
      iVar24 = iVar24 + -2;
      uVar21 = (uint)((((longlong)iVar16 & 0x3ffffffffffU) >> 10) << 0x10) | iVar16 * 0x40 & 0xffffU
      ;
      uVar22 = (uint)(((ulonglong)((longlong)iVar16 * -0x5555) >> 0x20) << 0x10) |
               (uint)((ulonglong)((longlong)iVar16 * -0x5555) >> 0x10) & 0xffff;
      uVar15 = ((ulonglong)((longlong)(int)uVar22 * (longlong)(int)uVar13) >> 0x20 & 0xffff) << 0x10
               | ((longlong)(int)uVar22 * (longlong)(int)uVar13 & 0xffffffffU) >> 0x10;
      uVar17 = ((ulonglong)((longlong)(int)uVar22 * (longlong)(int)uVar12) >> 0x20 & 0xffff) << 0x10
               | ((longlong)(int)uVar22 * (longlong)(int)uVar12 & 0xffffffffU) >> 0x10;
      iVar18 = -(int)uVar17;
      iVar16 = (int)uVar15;
      lVar19 = ((((ulonglong)((longlong)(int)uVar21 * (longlong)(int)uVar12) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar21 * (longlong)(int)uVar12 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_2 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_2 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)iVar16 * (longlong)iVar10) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)iVar16 * (longlong)iVar10 & 0xffffffffU) >> 0x10);
      lVar20 = ((((ulonglong)((longlong)(int)uVar21 * (longlong)(int)uVar13) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar21 * (longlong)(int)uVar13 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_4 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_4 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)iVar18 * (longlong)iVar10) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)iVar18 * (longlong)iVar10 & 0xffffffffU) >> 0x10);
      lVar8 = uVar15 * 2;
      lVar9 = uVar17 * -2;
      uVar15 = ((ulonglong)uVar3 - (ulonglong)uVar4 & 0xffffffff) >> 2;
      puVar23 = puVar11;
      puVar14 = puVar26;
      do {
        uVar21 = (int)lVar19 >> 0x10;
        uVar22 = (int)lVar20 >> 0x10;
        uVar6 = uVar22 >> (uVar1 & 0x3f);
        uVar27 = (uint)uVar1;
        if ((((ulonglong)uVar6 & ~uVar29) == 0) &&
           (((ulonglong)(uVar21 >> (uVar27 & 0x3f)) & ~uVar29) == 0)) {
          uVar21 = (uint)*(byte *)(*(int *)((int)param_7 +
                                           (int)(((ulonglong)
                                                  ((uVar6 & (uint)uVar29) << (uVar2 & 0x3f)) +
                                                  (uVar21 >> (uVar27 & 0x3f) & uVar29) & 0xffffffff)
                                                << 3) + 6) +
                                   *(int *)(param_8 +
                                           (int)(((longlong)(int)uVar22 & uVar28 & 0xffffffff) << 2)
                                           ) + (uVar21 & (uint)uVar28));
        }
        else {
          uVar21 = 0xff;
        }
        lVar19 = lVar19 + lVar8;
        lVar20 = lVar20 + lVar9;
        uVar22 = (int)lVar19 >> 0x10;
        uVar6 = (int)lVar20 >> 0x10;
        uVar7 = uVar6 >> (uVar27 & 0x3f);
        if ((((ulonglong)uVar7 & ~uVar29) == 0) &&
           (((ulonglong)(uVar22 >> (uVar27 & 0x3f)) & ~uVar29) == 0)) {
          uVar22 = (uint)*(byte *)(*(int *)((int)param_7 +
                                           (int)(((ulonglong)
                                                  ((uVar7 & (uint)uVar29) << (uVar2 & 0x3f)) +
                                                  (uVar22 >> (uVar27 & 0x3f) & uVar29) & 0xffffffff)
                                                << 3) + 6) +
                                   *(int *)(param_8 +
                                           (int)(((longlong)(int)uVar6 & uVar28 & 0xffffffff) << 2))
                                  + (uVar22 & (uint)uVar28));
        }
        else {
          uVar22 = 0xff;
        }
        uVar22 = ((uVar21 << 8 | uVar21) << 8 | uVar22) << 8 | uVar22;
        lVar19 = lVar19 + lVar8;
        lVar20 = lVar20 + lVar9;
        *puVar23 = uVar22;
        puVar23 = puVar23 + 1;
        *puVar14 = uVar22;
        puVar14 = puVar14 + 1;
        uVar15 = uVar15 - 1;
      } while (uVar15 != 0);
    }
  }
  return;
}


// ==== .DoEnterStringDialog__FPUc @ 1008d490 ====

bool .debug::_DoEnterStringDialog__FPUc(undefined8 param_1)

{
  ulonglong uVar1;
  short sVar2;
  bool bVar3;
  ulonglong uVar4;
  int local_5c;
  short local_30 [2];
  undefined4 local_2c [11];
  
  bVar3 = false;
  sVar2 = 1;
  uVar4 = 0;
  _UseArrowCursor();
  .glue::GetPort(local_2c);
  uVar1 = .glue::NewModalFilterUPP(*(undefined4 *)(local_5c + -0x6fb0));
  if ((uVar1 != 0) && (uVar4 = _ESOpenThisDialog__FPUc(param_1), uVar4 != 0)) {
    while (sVar2 != 0) {
      .glue::ModalDialog(uVar1,local_30);
      sVar2 = _DoDialogItem__FP15OpaqueDialogPtrs(uVar4,local_30[0]);
    }
    bVar3 = local_30[0] == 1;
    _GetDlgString(uVar4,3,param_1);
  }
  if ((uVar4 & 0xffffffff) != 0) {
    _CloseThisDialog__FP15OpaqueDialogPtr(uVar4);
  }
  if ((uVar1 & 0xffffffff) != 0) {
    .glue::DisposeModalFilterUPP(uVar1);
  }
  .glue::SetPort(local_2c[0]);
  return bVar3;
}


// ==== .MyFilter @ 1008d5c0 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 .debug::_MyFilter(undefined8 param_1,ushort *param_2,undefined2 *param_3)

{
  ushort uVar1;
  bool bVar2;
  uint uVar3;
  short sVar6;
  int iVar4;
  uint uVar5;
  undefined8 uVar7;
  int local_5c;
  short local_30 [2];
  undefined4 local_2c;
  undefined1 auStack_28 [40];
  
  uVar7 = 0;
  bVar2 = false;
  uVar1 = *param_2;
  uVar5 = *(uint *)(param_2 + 1);
  if (uVar1 == 6) {
    uVar3 = .glue::GetDialogWindow();
    if (uVar5 == uVar3) {
      _DoDialogUpdate__FP15OpaqueDialogPtr(param_1);
      *param_3 = 0;
      uVar7 = 1;
    }
    goto LAB_1008d840;
  }
  if (5 < uVar1) {
    if ((uVar1 == 8) && (uVar3 = .glue::GetDialogWindow(), uVar5 == uVar3)) {
      _DoDialogActivate__FP15OpaqueDialogPtri(param_1,param_2[7] & 1);
      *param_3 = 0;
    }
    goto LAB_1008d840;
  }
  if (uVar1 != 3) {
    if ((uVar1 < 3) && (uVar1 != 0)) {
      _DAT_100ab578 = param_2[5];
      uRam100ab57a = param_2[6];
      .glue::GlobalToLocal();
      *(uint *)(local_5c + -0x6e5c) = (uint)param_2[7];
      uVar7 = _CheckUserItems__F5PointPs(*(undefined4 *)(local_5c + -0x6e58),param_3);
    }
    goto LAB_1008d840;
  }
  uVar5 = uVar5 & 0xff;
  if ((uVar5 == 0xd) || (uVar5 == 3)) {
    *param_3 = 1;
    uVar7 = 1;
    bVar2 = true;
    goto LAB_1008d840;
  }
  if ((param_2[7] & 0x100) == 0) goto LAB_1008d840;
  if (uVar5 == 0x58) {
LAB_1008d760:
    sVar6 = _TextSelected(param_1);
    if (sVar6 != 0) {
      .glue::DialogCut(param_1);
      .glue::TEToScrap();
    }
  }
  else if (uVar5 < 0x58) {
    if (uVar5 != 0x42) {
      if (uVar5 < 0x42) {
        if (uVar5 == 0x2e) {
          *param_3 = 2;
          bVar2 = true;
        }
        else if ((0x2d < uVar5) && (0x40 < uVar5)) {
LAB_1008d7ec:
          sVar6 = .glue::GetDialogKeyboardFocusItem(param_1);
          if (-1 < sVar6) {
            uVar7 = .glue::GetDialogKeyboardFocusItem(param_1);
            .glue::SelectDialogItemText(param_1,uVar7,0,0x7fff);
          }
          *param_3 = 0;
        }
      }
      else {
        if (uVar5 == 0x56) goto LAB_1008d7b8;
        if ((uVar5 < 0x56) && (uVar5 < 0x44)) {
LAB_1008d78c:
          sVar6 = _TextSelected(param_1);
          if (sVar6 != 0) {
            .glue::DialogCopy(param_1);
            .glue::TEToScrap();
          }
        }
      }
    }
  }
  else if (uVar5 == 0x76) {
LAB_1008d7b8:
    iVar4 = _CanPaste(1,0x54455854);
    if (iVar4 != 0) {
      .glue::TEFromScrap();
      .glue::DialogPaste(param_1);
    }
  }
  else if (uVar5 < 0x76) {
    if (uVar5 != 0x62) {
      if (uVar5 < 0x62) {
        if (0x60 < uVar5) goto LAB_1008d7ec;
      }
      else if (uVar5 < 100) goto LAB_1008d78c;
    }
  }
  else if (uVar5 == 0x78) goto LAB_1008d760;
  uVar7 = 1;
LAB_1008d840:
  if ((bVar2) &&
     (.glue::GetDialogItem(param_1,*param_3,local_30,&local_2c,auStack_28), local_30[0] == 4)) {
    iVar4 = .glue::TickCount();
    .glue::HiliteControl(local_2c,1);
    do {
      uVar5 = .glue::TickCount();
    } while (uVar5 < iVar4 + 7U);
  }
  return uVar7;
}


// ==== .CheckUserItems__F5PointPs @ 1008d8e0 ====

undefined8 .debug::_CheckUserItems__F5PointPs(void)

{
  return 0;
}


// ==== .DoDialogUpdate__FP15OpaqueDialogPtr @ 1008d920 ====

void .debug::_DoDialogUpdate__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined8 uVar1;
  undefined4 local_20 [8];
  
  .glue::GetPort(local_20);
  .glue::GetDialogPort(param_1);
  .glue::SetPort();
  .glue::GetDialogWindow(param_1);
  .glue::BeginUpdate();
  uVar1 = .glue::GetDialogPort(param_1);
  .glue::GetPortVisibleRegion(uVar1,0);
  .glue::UpdateDialog(param_1,0);
  _FrameDefault(param_1,1,1);
  .glue::GetDialogWindow(param_1);
  .glue::EndUpdate();
  .glue::SetPort(local_20[0]);
  return;
}


// ==== .DoDialogActivate__FP15OpaqueDialogPtri @ 1008da10 ====

void .debug::_DoDialogActivate__FP15OpaqueDialogPtri(void)

{
  .glue::GetDialogPort();
  .glue::SetPort();
  return;
}


// ==== .ESOpenThisDialog__FPUc @ 1008da80 ====

longlong .debug::_ESOpenThisDialog__FPUc(undefined8 param_1)

{
  longlong lVar1;
  int local_4c;
  undefined1 auStack_20 [32];
  
  .glue::GetPort(auStack_20);
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  lVar1 = .glue::GetNewDialog(0x1771,0,0xffffffffffffffff);
  if (lVar1 == 0) {
    .glue::SysBeep(1);
    lVar1 = 0;
  }
  else {
    .glue::GetDialogPort();
    .glue::SetPort();
    _PutDlgString(lVar1,3,param_1,1);
    .glue::GetDialogWindow(lVar1);
    .glue::ShowWindow();
  }
  return lVar1;
}


// ==== .CloseThisDialog__FP15OpaqueDialogPtr @ 1008db70 ====

void .debug::_CloseThisDialog__FP15OpaqueDialogPtr(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposeDialog();
  }
  return;
}


// ==== .DoDialogItem__FP15OpaqueDialogPtrs @ 1008dbe0 ====

undefined2 .debug::_DoDialogItem__FP15OpaqueDialogPtrs(undefined8 param_1,undefined8 param_2)

{
  bool bVar1;
  undefined2 uVar2;
  short sVar3;
  short local_20 [2];
  undefined1 auStack_1c [4];
  undefined1 auStack_18 [24];
  
  uVar2 = 1;
  bVar1 = false;
  sVar3 = (short)param_2;
  if ((sVar3 < 1) || (4 < sVar3)) {
    uVar2 = 1;
  }
  else {
    .glue::GetDialogItem(param_1,param_2,local_20,auStack_1c,auStack_18);
    if (((local_20[0] != 0x10) && (local_20[0] < 0x10)) && (local_20[0] == 4)) {
      if (sVar3 == 2) {
        uVar2 = 0;
      }
      else if ((sVar3 < 2) && (0 < sVar3)) {
        uVar2 = 0;
        bVar1 = true;
      }
    }
    if (bVar1) {
      uVar2 = _AnyBadValues__FP15OpaqueDialogPtr(param_1);
    }
  }
  return uVar2;
}


// ==== .AnyBadValues__FP15OpaqueDialogPtr @ 1008dd20 ====

undefined8 .debug::_AnyBadValues__FP15OpaqueDialogPtr(undefined8 param_1)

{
  undefined1 auStack_100 [256];
  
  _GetDlgString(param_1,3,auStack_100);
  return 0;
}


// ==== .PL_strcpy @ 10092f30 ====

void .debug::_PL_strcpy(int param_1,byte *param_2)

{
  short sVar1;
  
  for (sVar1 = 0; sVar1 <= (short)(ushort)*param_2; sVar1 = sVar1 + 1) {
    *(byte *)(param_1 + sVar1) = param_2[sVar1];
  }
  return;
}


// ==== .PL_strcat @ 10092f80 ====

void .debug::_PL_strcat(byte *param_1,byte *param_2)

{
  byte bVar1;
  ushort uVar2;
  
  bVar1 = *param_1;
  for (uVar2 = 1; uVar2 <= *param_2; uVar2 = uVar2 + 1) {
    param_1[(uint)uVar2 + (uint)bVar1] = param_2[uVar2];
  }
  *param_1 = *param_1 + *param_2;
  return;
}


// ==== .p2cstr @ 10092fe0 ====

void .debug::_p2cstr(char *param_1)

{
  char cVar1;
  short sVar2;
  
  cVar1 = *param_1;
  sVar2 = 0;
  if ('\0' < cVar1) {
    if (8 < cVar1) {
      for (; sVar2 < (short)(cVar1 + -8); sVar2 = sVar2 + 8) {
        param_1[sVar2] = param_1[sVar2 + 1];
        param_1[(short)(sVar2 + 1)] = param_1[(short)(sVar2 + 1) + 1];
        param_1[(short)(sVar2 + 2)] = param_1[(short)(sVar2 + 2) + 1];
        param_1[(short)(sVar2 + 3)] = param_1[(short)(sVar2 + 3) + 1];
        param_1[(short)(sVar2 + 4)] = param_1[(short)(sVar2 + 4) + 1];
        param_1[(short)(sVar2 + 5)] = param_1[(short)(sVar2 + 5) + 1];
        param_1[(short)(sVar2 + 6)] = param_1[(short)(sVar2 + 6) + 1];
        param_1[(short)(sVar2 + 7)] = param_1[(short)(sVar2 + 7) + 1];
      }
    }
    for (; (int)sVar2 < (int)cVar1; sVar2 = sVar2 + 1) {
      param_1[sVar2] = param_1[sVar2 + 1];
    }
  }
  param_1[cVar1] = '\0';
  return;
}


// ==== .c2pstr @ 10093100 ====

undefined1 * .debug::_c2pstr(undefined1 *param_1)

{
  short sVar1;
  short sVar2;
  
  sVar1 = FUN_100a06e0();
  sVar2 = sVar1;
  while( true ) {
    if (sVar2 < 1) break;
    param_1[sVar2] = param_1[sVar2 + -1];
    sVar2 = sVar2 + -1;
  }
  *param_1 = (char)sVar1;
  return param_1;
}


// ==== .IterateDirectoryLevel @ 10093180 ====

void .debug::_IterateDirectoryLevel(undefined4 param_1,int param_2)

{
  short sVar1;
  short sVar2;
  
  if ((*(ushort *)(param_2 + 0xb4) != 0) &&
     (*(ushort *)(param_2 + 0xb4) <= *(ushort *)(param_2 + 0xb6))) {
    return;
  }
  sVar2 = 1;
  *(short *)(param_2 + 0xb6) = *(short *)(param_2 + 0xb6) + 1;
  do {
    *(short *)(param_2 + 0x20) = sVar2;
    *(undefined4 *)(param_2 + 0x34) = param_1;
    sVar1 = .glue::PBGetCatInfoSync(param_2 + 4);
    *(short *)(param_2 + 0xb0) = sVar1;
    if (((sVar1 == 0) &&
        (FUN_100a3200(param_2 + 4,param_2 + 0xb2,*(undefined4 *)(param_2 + 0xb8)),
        (*(byte *)(param_2 + 0x22) & 0x10) != 0)) && (*(char *)(param_2 + 0xb2) == '\0')) {
      _IterateDirectoryLevel(*(undefined4 *)(param_2 + 0x34),param_2);
    }
    sVar1 = *(short *)(param_2 + 0xb0);
    sVar2 = sVar2 + 1;
  } while ((sVar1 == 0) && (*(char *)(param_2 + 0xb2) == '\0'));
  if ((sVar1 == -0x2b) || (sVar1 == -5000)) {
    *(undefined2 *)(param_2 + 0xb0) = 0;
  }
  *(short *)(param_2 + 0xb6) = *(short *)(param_2 + 0xb6) + -1;
  return;
}


// ==== .IterateDirectory @ 100932b0 ====

short .debug::_IterateDirectory
                (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined2 param_4,
                longlong param_5,undefined4 param_6)

{
  char local_f0;
  undefined1 local_ee [2];
  undefined4 local_ec;
  undefined1 local_e8 [112];
  undefined1 local_78;
  short local_38;
  undefined1 local_36;
  undefined2 local_34;
  undefined2 local_32;
  undefined4 local_30;
  
  if (param_5 == 0) {
    local_38 = -0x32;
  }
  else {
    local_38 = _GetDirectoryID();
    if (local_38 == 0) {
      if (local_f0 == '\x01') {
        local_38 = _DetermineVRefNum(param_3,param_1,local_ee);
        if (local_38 == 0) {
          local_78 = 0;
          local_38 = 0;
          local_36 = 0;
          local_32 = 0;
          local_34 = param_4;
          local_30 = param_6;
          _IterateDirectoryLevel(local_ec,local_e8);
        }
      }
      else {
        local_38 = -0x78;
      }
    }
  }
  return local_38;
}


// ==== .FSpIterateDirectory @ 100933a0 ====

void .debug::_FSpIterateDirectory
               (undefined2 *param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  _IterateDirectory(*param_1,*(undefined4 *)(param_1 + 1),param_1 + 3,param_2,param_3,param_4);
  return;
}


// ==== .GetVolumeInfoNoName @ 10093410 ====

undefined8 .debug::_GetVolumeInfoNoName(byte *param_1,undefined2 param_2,int param_3)

{
  undefined8 uVar1;
  undefined1 auStack_110 [272];
  
  if (param_3 == 0) {
    uVar1 = 0xffffffffffffffce;
  }
  else {
    *(undefined2 *)(param_3 + 0x16) = param_2;
    if (param_1 == (byte *)0x0) {
      *(undefined4 *)(param_3 + 0x12) = 0;
      *(undefined2 *)(param_3 + 0x1c) = 0;
    }
    else {
      .glue::BlockMoveData(param_1,auStack_110,(ulonglong)*param_1 + 1);
      *(undefined1 **)(param_3 + 0x12) = auStack_110;
      *(undefined2 *)(param_3 + 0x1c) = 0xffff;
    }
    uVar1 = .glue::PBHGetVInfoSync(param_3);
    *(undefined4 *)(param_3 + 0x12) = 0;
  }
  return uVar1;
}


// ==== .GetCatInfoNoName @ 100934c0 ====

void .debug::_GetCatInfoNoName(undefined2 param_1,undefined4 param_2,char *param_3,int param_4)

{
  undefined1 local_30 [48];
  
  if ((param_3 == (char *)0x0) || (*param_3 == '\0')) {
    *(undefined1 **)(param_4 + 0x12) = local_30;
    *(undefined2 *)(param_4 + 0x1c) = 0xffff;
  }
  else {
    *(char **)(param_4 + 0x12) = param_3;
    *(undefined2 *)(param_4 + 0x1c) = 0;
  }
  *(undefined2 *)(param_4 + 0x16) = param_1;
  *(undefined4 *)(param_4 + 0x30) = param_2;
  .glue::PBGetCatInfoSync(param_4);
  *(undefined4 *)(param_4 + 0x12) = 0;
  return;
}


// ==== .DetermineVRefNum @ 10093570 ====

void .debug::_DetermineVRefNum(undefined2 param_1,undefined8 param_2,undefined2 *param_3)

{
  short sVar1;
  undefined1 auStack_90 [22];
  undefined2 local_7a;
  
  sVar1 = _GetVolumeInfoNoName(param_1,param_2,auStack_90);
  if (sVar1 == 0) {
    *param_3 = local_7a;
  }
  return;
}


// ==== .GetDirectoryID @ 100935e0 ====

void .debug::_GetDirectoryID(void)

{
  byte bVar1;
  short sVar2;
  undefined4 *in_r6;
  byte *in_r7;
  byte local_62;
  undefined4 local_50;
  undefined4 local_1c;
  
  sVar2 = _GetCatInfoNoName();
  if (sVar2 == 0) {
    bVar1 = local_62 >> 4 & 1;
    *in_r7 = bVar1;
    if (bVar1 == 0) {
      *in_r6 = local_1c;
    }
    else {
      *in_r6 = local_50;
    }
  }
  return;
}


// ==== .NewPtrAlign @ 10093670 ====

void .debug::_NewPtrAlign(longlong param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = .glue::NewPtrClear(param_1 + 0x40);
  uVar1 = 0x40 - (uVar2 & 0x1f);
  *(char *)(uVar2 + (uVar1 & 0xff) + -1) = (char)uVar1;
  return;
}


// ==== .DisposePtrAlign @ 100936d0 ====

void .debug::_DisposePtrAlign(int param_1)

{
  if (param_1 != 0) {
    .glue::DisposePtr(param_1 - (uint)*(byte *)(param_1 + -1));
  }
  return;
}


// ==== .__ct__15PGSavedGameFileFv @ 10093730 ====

int * .debug::___ct__15PGSavedGameFileFv(int *param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined2 uVar3;
  
  ppuVar2 = &_toc;
  ___ct__13SavedGameFileFv();
  *param_1 = (int)(ppuVar2 + 0xd1a);
  puVar1 = ppuVar2[0x14d4];
  param_1[0x15] = 0x4772647a;
  param_1[0x16] = 0x73617647;
  *(undefined2 *)((int)param_1 + 0x17e) = 0;
  uVar3 = _GetPlayerTextureIndex__13PowerGridGameFv(puVar1);
  *(undefined2 *)(param_1 + 0x5f) = uVar3;
  *(undefined2 *)(param_1 + 0x60) = 0x759;
  *(undefined2 *)((int)param_1 + 0x182) = 0x75e;
  *(undefined2 *)(param_1 + 0x61) = 0x763;
  *(undefined2 *)((int)param_1 + 0x186) = 0;
  *(undefined2 *)(param_1 + 0x62) = 0;
  *(undefined2 *)((int)param_1 + 0x18a) = 0;
  *(undefined2 *)(param_1 + 99) = 2;
  *(undefined1 *)((int)param_1 + 0x18e) = 0;
  *(undefined1 *)((int)param_1 + 399) = 0;
  return param_1;
}


// ==== .__dt__15PGSavedGameFileFv @ 10093810 ====

undefined4 * .debug::___dt__15PGSavedGameFileFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5838;
    ___dt__13SavedGameFileFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .BuildSavedGameObject__15PGSavedGameFileFPC10CInfoPBRecPUcPv @ 100938a0 ====

void .debug::_BuildSavedGameObject__15PGSavedGameFileFPC10CInfoPBRecPUcPv
               (int param_1,undefined1 *param_2,undefined8 param_3)

{
  ulonglong uVar1;
  
  if (*(int *)(param_1 + 0x20) == 0x73617647 && (*(byte *)(param_1 + 0x1e) & 0x10) == 0) {
    uVar1 = FUN_1009c350(400);
    if (uVar1 != 0) {
      ___ct__15PGSavedGameFileFv();
    }
    if ((uVar1 & 0xffffffff) != 0) {
      _ReadSavedGameFile__13SavedGameFileFPUc(uVar1,*(undefined4 *)(param_1 + 0x12));
    }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(param_3,uVar1);
  }
  *param_2 = 0;
  return;
}


// ==== .ReadSavedGameData__15PGSavedGameFileFv @ 100939c0 ====

ulonglong .debug::_ReadSavedGameData__15PGSavedGameFileFv(int param_1)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  short local_20 [2];
  undefined1 local_1c [28];
  
  uVar1 = _OpenFile__8DataFileFs(param_1,1);
  if ((short)uVar1 == 0) {
    uVar2 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,local_20);
    if (local_20[0] < 4) {
      uVar3 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x5c);
      uVar4 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x15e);
      uVar5 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x15c);
      uVar6 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x17e);
      uVar7 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x160);
      uVar1 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x16e);
      uVar1 = uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7 | uVar1;
      if (1 < local_20[0]) {
        uVar2 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x180);
        uVar1 = uVar1 | uVar2;
      }
      if (2 < local_20[0]) {
        uVar2 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x17c);
        uVar3 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x18c);
        uVar4 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 0x18e);
        uVar5 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_1c,param_1 + 399);
        uVar1 = uVar1 | uVar2 | uVar3 | uVar4 | uVar5;
      }
    }
    else {
      uVar1 = 0xffffffffffffffff;
    }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(param_1);
  }
  return uVar1;
}


// ==== .GetChosenRobots__15PGSavedGameFileFPs @ 10093c20 ====

void .debug::_GetChosenRobots__15PGSavedGameFileFPs(int param_1,undefined2 *param_2)

{
  *param_2 = *(undefined2 *)(param_1 + 0x180);
  param_2[1] = *(undefined2 *)(param_1 + 0x182);
  param_2[2] = *(undefined2 *)(param_1 + 0x184);
  param_2[3] = *(undefined2 *)(param_1 + 0x186);
  param_2[4] = *(undefined2 *)(param_1 + 0x188);
  param_2[5] = *(undefined2 *)(param_1 + 0x18a);
  return;
}


// ==== .GetPlayerTexture__15PGSavedGameFileFv @ 10093c90 ====

undefined2 .debug::_GetPlayerTexture__15PGSavedGameFileFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x17c);
}


// ==== .GetSavedGames__15PGSavedGameFileFv @ 10093cd0 ====

undefined4 .debug::_GetSavedGames__15PGSavedGameFileFv(void)

{
  ulonglong uVar1;
  undefined1 local_10 [16];
  
  uVar1 = ZEXT48(&_toc);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(local_10,0x14);
  _FSpIterateDirectory(uVar1 + 0x5898,1,*(undefined4 *)((int)uVar1 + -0x7420),0);
  return 0;
}


// ==== .GetTokens__15PGSavedGameFileFv @ 10093d60 ====

undefined2 .debug::_GetTokens__15PGSavedGameFileFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x17e);
}


// ==== .WriteSavedGameData__15PGSavedGameFileFv @ 10093da0 ====

ulonglong .debug::_WriteSavedGameData__15PGSavedGameFileFv(int param_1)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  uint local_4c;
  undefined1 local_20 [4];
  undefined4 local_1c [7];
  
  uVar1 = _OpenFile__8DataFileFs(param_1,3);
  if ((short)uVar1 == 0) {
    .glue::GetDateTime(local_1c);
    .glue::SecondsToDate(local_1c[0],param_1 + 0x16e);
    .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,(ulonglong)local_4c + 0x3460);
    uVar2 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x5c);
    uVar3 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x15e);
    uVar4 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x15c);
    uVar5 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x17e);
    uVar6 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x160);
    uVar7 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x16e);
    uVar8 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x180);
    uVar9 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x17c);
    uVar10 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x18c);
    uVar11 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 0x18e);
    uVar1 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_20,param_1 + 399);
    uVar1 = uVar2 | uVar3 | uVar4 | uVar5 | uVar6 | uVar7 | uVar8 | uVar9 | uVar10 | uVar11 | uVar1;
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(param_1);
  }
  return uVar1;
}


// ==== .SetChosenRobots__15PGSavedGameFileFPs @ 10093fe0 ====

void .debug::_SetChosenRobots__15PGSavedGameFileFPs(int param_1,undefined2 *param_2)

{
  *(undefined2 *)(param_1 + 0x180) = *param_2;
  *(undefined2 *)(param_1 + 0x182) = param_2[1];
  *(undefined2 *)(param_1 + 0x184) = param_2[2];
  *(undefined2 *)(param_1 + 0x186) = param_2[3];
  *(undefined2 *)(param_1 + 0x188) = param_2[4];
  *(undefined2 *)(param_1 + 0x18a) = param_2[5];
  return;
}


// ==== .SetTokens__15PGSavedGameFileFs @ 10094050 ====

void .debug::_SetTokens__15PGSavedGameFileFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x17e) = param_2;
  return;
}


// ==== .IsHackerBlipsOn__15PGSavedGameFileFv @ 10094090 ====

undefined1 .debug::_IsHackerBlipsOn__15PGSavedGameFileFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x18e);
}


// ==== .IsTimedPostsOn__15PGSavedGameFileFv @ 100940d0 ====

undefined1 .debug::_IsTimedPostsOn__15PGSavedGameFileFv(int param_1)

{
  return *(undefined1 *)(param_1 + 399);
}


// ==== .GetGameDifficulty__15PGSavedGameFileFv @ 10094110 ====

undefined2 .debug::_GetGameDifficulty__15PGSavedGameFileFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x18c);
}


// ==== .SetHackerBlips__15PGSavedGameFileFUc @ 10094160 ====

void .debug::_SetHackerBlips__15PGSavedGameFileFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x18e) = param_2;
  return;
}


// ==== .SetTimedPosts__15PGSavedGameFileFUc @ 100941a0 ====

void .debug::_SetTimedPosts__15PGSavedGameFileFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 399) = param_2;
  return;
}


// ==== .SetGameDifficulty__15PGSavedGameFileFs @ 100941e0 ====

void .debug::_SetGameDifficulty__15PGSavedGameFileFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x18c) = param_2;
  return;
}


// ==== .SetupISp @ 10096c00 ====

undefined8 .debug::_SetupISp(void)

{
  return 0;
}


// ==== .TearDownISp @ 10096c30 ====

void .debug::_TearDownISp(void)

{
  return;
}


// ==== .PauseISp @ 10096c60 ====

void .debug::_PauseISp(void)

{
  return;
}


// ==== .UnPauseISp @ 10096c80 ====

void .debug::_UnPauseISp(void)

{
  return;
}


// ==== .GiveISpTime @ 10096cb0 ====

void .debug::_GiveISpTime(void)

{
  return;
}


// ==== .FlushISpEvents @ 10096ce0 ====

void .debug::_FlushISpEvents(void)

{
  return;
}


// ==== .IsISpOn @ 10096d10 ====

undefined1 .debug::_IsISpOn(void)

{
  return DAT_100b8af4;
}


// ==== .IsISpInstalled @ 10096d40 ====

undefined8 .debug::_IsISpInstalled(void)

{
  return 0;
}


// ==== .ConfigureISp @ 10096d70 ====

void .debug::_ConfigureISp(void)

{
  return;
}


// ==== .RestoreDeviceDepth @ 10096da0 ====

void .debug::_RestoreDeviceDepth(void)

{
  if ((DAT_100b8b0e != '\0') && (DAT_100b8b08 != 0)) {
    .glue::SetDepth(DAT_100b8b08,DAT_100b8b0c,0,0);
    DAT_100b8b0c = 0;
    DAT_100b8b0e = '\0';
  }
  return;
}


// ==== .GetCurrentScreenDevice @ 10096e40 ====

undefined4 .debug::_GetCurrentScreenDevice(void)

{
  return DAT_100b8b08;
}


// ==== .UsingMenuDevice @ 10096e80 ====

bool .debug::_UsingMenuDevice(void)

{
  int iVar1;
  int local_2c;
  
  iVar1 = .glue::GetMainDevice();
  return iVar1 == *(int *)(local_2c + 0x6738);
}


// ==== .GetCurrentMBarHeight @ 10096ee0 ====

undefined8 .debug::_GetCurrentMBarHeight(void)

{
  int iVar1;
  undefined8 uVar2;
  int local_3c;
  
  uVar2 = 0;
  iVar1 = .glue::GetMainDevice();
  if (*(int *)(local_3c + 0x6738) == iVar1) {
    uVar2 = .glue::GetMBarHeight();
  }
  return uVar2;
}


// ==== .Set_Main_ColorTable @ 10096f60 ====

undefined8 .debug::_Set_Main_ColorTable(int param_1)

{
  undefined4 *puVar1;
  ushort *puVar2;
  ushort *puVar3;
  short sVar4;
  ushort local_e;
  ushort uStack_c;
  
  puVar3 = &DAT_100b8858;
  for (sVar4 = 0; sVar4 < 0x100; sVar4 = sVar4 + 8) {
    uStack_c = (ushort)*(undefined4 *)(param_1 + 2);
    *puVar3 = *(ushort *)(param_1 + 6) >> 0xb |
              (ushort)((uint)*(undefined4 *)(param_1 + 2) >> 0x11) & 0x7c00 | uStack_c >> 6 & 0x3e0;
    uStack_c = (ushort)*(undefined4 *)(param_1 + 10);
    puVar3[1] = *(ushort *)(param_1 + 0xe) >> 0xb |
                (ushort)((uint)*(undefined4 *)(param_1 + 10) >> 0x11) & 0x7c00 |
                uStack_c >> 6 & 0x3e0;
    uStack_c = (ushort)*(undefined4 *)(param_1 + 0x12);
    puVar3[2] = *(ushort *)(param_1 + 0x16) >> 0xb |
                (ushort)((uint)*(undefined4 *)(param_1 + 0x12) >> 0x11) & 0x7c00 |
                uStack_c >> 6 & 0x3e0;
    uStack_c = (ushort)*(undefined4 *)(param_1 + 0x1a);
    puVar3[3] = *(ushort *)(param_1 + 0x1e) >> 0xb |
                (ushort)((uint)*(undefined4 *)(param_1 + 0x1a) >> 0x11) & 0x7c00 |
                uStack_c >> 6 & 0x3e0;
    uStack_c = (ushort)*(undefined4 *)(param_1 + 0x22);
    puVar3[4] = *(ushort *)(param_1 + 0x26) >> 0xb |
                (ushort)((uint)*(undefined4 *)(param_1 + 0x22) >> 0x11) & 0x7c00 |
                uStack_c >> 6 & 0x3e0;
    uStack_c = (ushort)*(undefined4 *)(param_1 + 0x2a);
    puVar3[5] = *(ushort *)(param_1 + 0x2e) >> 0xb |
                (ushort)((uint)*(undefined4 *)(param_1 + 0x2a) >> 0x11) & 0x7c00 |
                uStack_c >> 6 & 0x3e0;
    uStack_c = (ushort)*(undefined4 *)(param_1 + 0x32);
    puVar3[6] = *(ushort *)(param_1 + 0x36) >> 0xb |
                (ushort)((uint)*(undefined4 *)(param_1 + 0x32) >> 0x11) & 0x7c00 |
                uStack_c >> 6 & 0x3e0;
    puVar1 = (undefined4 *)(param_1 + 0x3a);
    puVar2 = (ushort *)(param_1 + 0x3e);
    param_1 = param_1 + 0x40;
    uStack_c = (ushort)*puVar1;
    puVar3[7] = *puVar2 >> 0xb | (ushort)((uint)*puVar1 >> 0x11) & 0x7c00 | uStack_c >> 6 & 0x3e0;
    puVar3 = puVar3 + 8;
  }
  return 0;
}


// ==== .ChooseScreen @ 10097100 ====

void .debug::_ChooseScreen(void)

{
  uint local_3c;
  
  DAT_100b8b08 = .glue::GetMainDevice();
  _DoDeviceSelectThang((ulonglong)local_3c + 0x6730,&DAT_100b8b08);
  if (DAT_100b8b08 == -1) {
    DAT_100b8b08 = 0;
    _ErrorTerminate(0xffffffffffffffff,&DAT_100b5c30);
  }
  else if (DAT_100b8b08 == -2) {
    DAT_100b8b08 = 0;
    _ErrorTerminate(0xfffffffffffffffe,&DAT_100b5c45);
  }
  return;
}


// ==== .DoDeviceSelectThang @ 100971c0 ====

void .debug::_DoDeviceSelectThang(undefined2 *param_1,int *param_2)

{
  short sVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  int *piVar6;
  int *piVar7;
  undefined1 uVar10;
  char cVar11;
  short sVar8;
  short sVar9;
  int *piVar12;
  uint local_5c;
  undefined1 local_30 [48];
  
  sVar9 = 0;
  bVar2 = false;
  .glue::GetDeviceList();
  do {
    sVar9 = sVar9 + 1;
    iVar4 = .glue::GetNextDevice();
  } while (iVar4 != 0);
  piVar5 = (int *).glue::NewPtr(((longlong)sVar9 + 1U & 0xfffffff) << 4);
  if (piVar5 == (int *)0x0) {
    _ErrorTerminate(0xffffffffffffffff,(ulonglong)local_5c + 0x3887);
  }
  piVar6 = (int *).glue::GetDeviceList();
  sVar9 = 0;
  piVar12 = piVar5;
  do {
    *piVar12 = (int)piVar6;
    iVar4 = *piVar6;
    *(undefined2 *)(piVar12 + 1) = *(undefined2 *)(iVar4 + 0x22);
    *(undefined2 *)((int)piVar12 + 6) = *(undefined2 *)(iVar4 + 0x24);
    *(undefined2 *)(piVar12 + 2) = *(undefined2 *)(iVar4 + 0x26);
    *(undefined2 *)((int)piVar12 + 10) = *(undefined2 *)(iVar4 + 0x28);
    piVar7 = (int *).glue::GetMainDevice();
    *(bool *)(piVar12 + 3) = piVar7 == piVar6;
    uVar10 = .glue::TestDeviceAttribute(piVar6,0xd);
    *(undefined1 *)((int)piVar12 + 0xd) = uVar10;
    *(undefined1 *)((int)piVar12 + 0xf) = 0;
    cVar11 = .glue::HasDepth(piVar6,0x10,0,0);
    *(char *)((int)piVar12 + 0xe) = cVar11;
    if (cVar11 != '\0') {
      sVar8 = *(short *)(piVar12 + 2);
      sVar1 = *(short *)((int)piVar12 + 10);
      .glue::OffsetRect(local_30,-*(short *)((int)piVar12 + 6),-*(short *)(piVar12 + 1));
      if (sVar1 < 0x280) {
        *(undefined1 *)((int)piVar12 + 0xe) = 0;
      }
      if (sVar8 < 0x1e0) {
        *(undefined1 *)((int)piVar12 + 0xe) = 0;
      }
      if ((!bVar2) && (*(char *)((int)piVar12 + 0xe) != '\0')) {
        *(undefined1 *)((int)piVar12 + 0xf) = 1;
        bVar2 = true;
      }
    }
    piVar12 = piVar12 + 4;
    sVar9 = sVar9 + 1;
    piVar6 = (int *).glue::GetNextDevice(piVar6);
  } while (piVar6 != (int *)0x0);
  sVar8 = 0;
  piVar5[sVar9 * 4] = 0;
  piVar12 = piVar5;
  if (sVar9 == 1) {
    do {
      if (*(char *)((int)piVar12 + 0xd) != '\0') break;
      piVar12 = piVar12 + 4;
      sVar8 = sVar8 + 1;
    } while (*piVar12 != 0);
    iVar3 = (int)sVar8;
    iVar4 = piVar5[iVar3 * 4];
    cVar11 = _DepthSelect(iVar4,0x10,1);
    if (cVar11 == '\0') {
      *param_2 = -1;
    }
    else {
      *param_1 = *(undefined2 *)(piVar5 + iVar3 * 4 + 1);
      param_1[1] = *(undefined2 *)((int)piVar5 + iVar3 * 0x10 + 6);
      param_1[2] = *(undefined2 *)(piVar5 + iVar3 * 4 + 2);
      param_1[3] = *(undefined2 *)((int)piVar5 + iVar3 * 0x10 + 10);
      *param_2 = iVar4;
    }
  }
  else if (sVar9 == 0) {
    *param_2 = -1;
  }
  else {
    do {
      sVar9 = _MultiScreenSelect(piVar5);
      if (sVar9 == -1) {
        *param_2 = -2;
        return;
      }
      piVar12 = (int *)piVar5[sVar9 * 4];
      cVar11 = _DepthSelect(piVar12,0x10,1);
      if (cVar11 == '\0') {
        sVar9 = -1;
      }
    } while (sVar9 == -1);
    *param_2 = (int)piVar12;
    iVar4 = *piVar12;
    *param_1 = *(undefined2 *)(iVar4 + 0x22);
    param_1[1] = *(undefined2 *)(iVar4 + 0x24);
    param_1[2] = *(undefined2 *)(iVar4 + 0x26);
    param_1[3] = *(undefined2 *)(iVar4 + 0x28);
    .glue::DisposePtr(piVar5);
  }
  return;
}


// ==== .DepthSelect @ 100974e0 ====

undefined8 .debug::_DepthSelect(undefined8 param_1,undefined8 param_2)

{
  short sVar2;
  undefined8 uVar1;
  short sVar3;
  int local_3c;
  
  sVar2 = _GetScreenDepth();
  if (sVar2 == (short)param_2) {
    uVar1 = 1;
  }
  else {
    sVar3 = .glue::HasDepth(param_1,param_2,0,0);
    if (sVar3 == 0) {
      uVar1 = 0;
    }
    else {
      sVar3 = .glue::SetDepth(param_1,param_2,0,0);
      if (sVar3 == 0) {
        uVar1 = 1;
        *(short *)(local_3c + 0x673c) = sVar2;
        *(undefined1 *)(local_3c + 0x673e) = 1;
      }
      else {
        _ErrorCodeAlert(sVar3,local_3c + 0x38cb);
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}


// ==== .GetScreenDepth @ 100975e0 ====

undefined2 .debug::_GetScreenDepth(int *param_1)

{
  return *(undefined2 *)(**(int **)(*param_1 + 0x16) + 0x20);
}


// ==== .MultiScreenSelect @ 10097620 ====

/* WARNING: Removing unreachable block (ram,0x100976ac) */

longlong .debug::_MultiScreenSelect(int *param_1)

{
  bool bVar1;
  longlong lVar2;
  undefined8 uVar3;
  short sVar5;
  char cVar6;
  int *piVar4;
  short sVar7;
  int local_9c;
  short local_70;
  undefined1 auStack_6e [2];
  undefined1 auStack_6c [4];
  undefined1 local_68 [4];
  undefined1 local_64 [4];
  undefined4 local_60;
  undefined4 local_5c;
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [8];
  undefined1 auStack_48 [16];
  undefined1 auStack_38 [7];
  byte local_31;
  
  bVar1 = false;
  sVar7 = 0;
  .glue::GetKeys(auStack_38);
  if ((local_31 >> 2 & 1) == 0) {
    _GetPref__8GDCPrefsFPUcPUl(DAT_100b76b8,&DAT_100b5cb2,local_68);
  }
  else {
    _SetPref__8GDCPrefsFPUcPUl(DAT_100b76b8,&DAT_100b5cb2,local_68);
  }
  lVar2 = .glue::GetNewDialog(300,0,0xffffffffffffffff);
  if (lVar2 == 0) {
    lVar2 = -1;
  }
  else {
    if (DAT_100b8b10 == 0) {
      DAT_100b8b10 = .glue::NewModalFilterUPP(*(undefined4 *)(local_9c + -0x73e8));
    }
    uVar3 = .glue::GetDialogWindow(lVar2);
    .glue::SetWRefCon(uVar3,param_1);
    do {
      .glue::ModalDialog(DAT_100b8b10,&local_70);
      if (local_70 == 2) {
        bVar1 = true;
        sVar7 = -1;
      }
      else if (local_70 < 2) {
        if (0 < local_70) {
          bVar1 = true;
          sVar7 = 1;
        }
      }
      else if (local_70 == 7) {
        .glue::GetDialogItem(lVar2,7,auStack_6e,&local_60,auStack_58);
        sVar5 = .glue::GetControlValue(local_60);
        .glue::SetControlValue(local_60,sVar5 == 0);
      }
    } while (!bVar1);
    .glue::GetDialogItem(lVar2,7,auStack_6c,&local_5c,auStack_50);
    sVar5 = .glue::GetControlValue(local_5c);
    .glue::DisposeModalFilterUPP(DAT_100b8b10);
    DAT_100b8b10 = 0;
    .glue::DisposeDialog(lVar2);
    cVar6 = .glue::GetNextEvent(0x100,auStack_48);
    if (cVar6 != '\0') {
      _ScreenDlogProc(0,auStack_48,&local_70);
    }
    if (sVar7 == -1) {
      lVar2 = -1;
    }
    else {
      lVar2 = 0;
      piVar4 = param_1;
      do {
        if (*(char *)((int)piVar4 + 0xf) != '\0') break;
        piVar4 = piVar4 + 4;
        lVar2 = lVar2 + 1;
      } while (*piVar4 != 0);
      if (param_1[(short)lVar2 * 4] == 0) {
        lVar2 = -1;
      }
      else if (sVar5 != 0) {
        _SetPref__8GDCPrefsFPUcPUl(DAT_100b76b8,&DAT_100b5cb2,local_68);
        _SetPref__8GDCPrefsFPUcPUl
                  (DAT_100b76b8,s_Skip_Screen_Select_Dialog_Screen_100b5cb3 + 0x19,local_64);
      }
    }
  }
  return lVar2;
}


// ==== .ScreenDlogProc @ 10097910 ====

bool .debug::_ScreenDlogProc(undefined8 param_1,undefined2 *param_2,undefined2 *param_3)

{
  short sVar5;
  int iVar3;
  undefined8 uVar1;
  undefined8 uVar2;
  char cVar6;
  uint uVar4;
  uint uVar7;
  bool bVar8;
  undefined1 auStack_40 [4];
  undefined4 uStack_3c;
  undefined4 auStack_38 [2];
  undefined1 auStack_30 [48];
  
  bVar8 = false;
  switch(*param_2) {
  case 1:
    iVar3 = .glue::TickCount();
    uVar7 = iVar3 - DAT_100b8af8;
    .glue::GetDialogItem(param_1,3,auStack_40,&uStack_3c,auStack_30);
    .glue::GetDialogWindow(param_1);
    uVar1 = .glue::GetWRefCon();
    uVar2 = .glue::GetDialogWindow(param_1);
    cVar6 = _CheckTheScreens(uVar2,auStack_30,uVar1,*(undefined4 *)(param_2 + 5));
    bVar8 = cVar6 != '\0';
    uVar4 = .glue::GetDblTime();
    if ((uVar7 <= uVar4) && (bVar8)) {
      *param_3 = 1;
    }
    DAT_100b8af8 = iVar3;
    break;
  case 3:
    cVar6 = (char)*(undefined4 *)(param_2 + 1);
    if ((cVar6 == '\x03') || (cVar6 == '\r')) {
      .glue::GetDialogItem(param_1,1,auStack_40,&uStack_3c,auStack_30);
      sVar5 = .glue::GetControlHilite(uStack_3c);
      if (sVar5 != 0xff) {
        *param_3 = 1;
        bVar8 = true;
      }
    }
    else if (cVar6 == '\x1b') {
      *param_3 = 2;
      bVar8 = true;
    }
    break;
  case 6:
    iVar3 = .glue::GetDialogWindow();
    if (*(int *)(param_2 + 1) == iVar3) {
      .glue::GetPort(auStack_38);
      .glue::GetDialogPort(param_1);
      .glue::SetPort();
      .glue::GetDialogWindow(param_1);
      .glue::BeginUpdate();
      uVar1 = .glue::GetDialogPort(param_1);
      .glue::GetPortVisibleRegion(uVar1,0);
      .glue::UpdateDialog(param_1,0);
      .glue::GetDialogItem(param_1,1,auStack_40,&uStack_3c,auStack_30);
      .glue::PenNormal();
      .glue::PenSize(3,3);
      .glue::InsetRect(auStack_30,0xfffffffffffffffc,0xfffffffffffffffc);
      .glue::FrameRoundRect(auStack_30,0x10,0x10);
      .glue::PenNormal();
      .glue::GetDialogItem(param_1,3,auStack_40,&uStack_3c,auStack_30);
      .glue::GetDialogWindow(param_1);
      uVar1 = .glue::GetWRefCon();
      uVar2 = .glue::GetDialogWindow(param_1);
      _DrawTheScreens(uVar2,auStack_30,uVar1,1);
      .glue::GetDialogWindow(param_1);
      .glue::EndUpdate();
      .glue::SetPort(auStack_38[0]);
    }
    else {
      .glue::GetDialogWindow(param_1);
      .glue::EndUpdate();
    }
    break;
  case 8:
    .glue::HiliteWindow(*(undefined4 *)(param_2 + 1),param_2[7] & 1);
  }
  return bVar8;
}


// ==== .DrawTheScreens @ 10097c20 ====

void .debug::_DrawTheScreens(undefined8 param_1,short *param_2,int *param_3,char param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  short sVar8;
  undefined1 *puVar9;
  int *piVar10;
  short sVar11;
  short sVar12;
  short sVar13;
  short sVar14;
  short sVar15;
  undefined4 local_70 [2];
  undefined1 local_68 [8];
  undefined1 local_60 [8];
  undefined1 auStack_58 [8];
  undefined1 auStack_50 [8];
  undefined1 auStack_48 [8];
  undefined1 auStack_40 [8];
  undefined1 auStack_38 [8];
  undefined1 local_30 [48];
  
  .glue::GetPort(local_70);
  .glue::GetWindowPort(param_1);
  .glue::SetPort();
  .glue::GetIndPattern(auStack_58,0,0x14);
  .glue::GetIndPattern(auStack_50,0,4);
  .glue::GetIndPattern(auStack_48,0,0x16);
  .glue::GetIndPattern(auStack_40,0,5);
  .glue::GetIndPattern(auStack_38,0,1);
  if (param_4 != '\0') {
    .glue::EraseRect(param_2);
    .glue::PenPat(auStack_58);
    .glue::PaintRect(param_2);
    .glue::PenPat(auStack_38);
    .glue::FrameRect(param_2);
  }
  .glue::PenPat(auStack_38);
  sVar12 = *(short *)(param_3 + 1);
  sVar15 = *(short *)((int)param_3 + 6);
  sVar14 = *(short *)(param_3 + 2);
  sVar13 = *(short *)((int)param_3 + 10);
  piVar10 = param_3;
  do {
    if (*(char *)((int)piVar10 + 0xd) != '\0') {
      if (*(short *)((int)piVar10 + 6) < sVar15) {
        sVar15 = *(short *)((int)piVar10 + 6);
      }
      if (*(short *)(piVar10 + 1) < sVar12) {
        sVar12 = *(short *)(piVar10 + 1);
      }
      if (sVar13 < *(short *)((int)piVar10 + 10)) {
        sVar13 = *(short *)((int)piVar10 + 10);
      }
      if (sVar14 < *(short *)(piVar10 + 2)) {
        sVar14 = *(short *)(piVar10 + 2);
      }
    }
    piVar10 = piVar10 + 4;
  } while (*piVar10 != 0);
  .glue::OffsetRect(local_68,-sVar15,-sVar12);
  sVar1 = *param_2;
  sVar2 = param_2[1];
  sVar7 = param_2[2];
  sVar3 = param_2[3];
  .glue::InsetRect(local_60,0x14,0x14);
  .glue::OffsetRect(local_60,-sVar2,-sVar1);
  if (sVar13 < sVar14) {
    sVar7 = sVar14 / sVar7;
  }
  else {
    sVar7 = sVar13 / sVar3;
  }
  sVar1 = *param_2;
  sVar2 = param_2[1];
  sVar3 = param_2[2];
  sVar4 = param_2[3];
  .glue::InsetRect(local_60,0x14,0x14);
  do {
    if (*(char *)((int)param_3 + 0xd) != '\0') {
      sVar8 = *(short *)(param_3 + 1) / sVar7;
      sVar5 = *(short *)(param_3 + 2);
      sVar6 = *(short *)((int)param_3 + 10);
      sVar11 = *(short *)((int)param_3 + 6) / sVar7;
      .glue::OffsetRect(local_68,(-(short)(((int)(sVar13 / sVar7) - (int)(sVar15 / sVar7)) / 2) -
                                 sVar15 / sVar7) + sVar2 + (short)(((int)sVar4 - (int)sVar2) / 2),
                        (-(short)(((int)(sVar14 / sVar7) - (int)(sVar12 / sVar7)) / 2) -
                        sVar12 / sVar7) + sVar1 + (short)(((int)sVar3 - (int)sVar1) / 2));
      puVar9 = auStack_48;
      if (*(char *)((int)param_3 + 0xe) != '\0') {
        puVar9 = auStack_50;
      }
      .glue::PenPat(puVar9);
      .glue::PaintRect(local_68);
      .glue::PenPat(auStack_38);
      .glue::FrameRect(local_68);
      if (*(char *)(param_3 + 3) != '\0') {
        .glue::PenPat(auStack_38);
        .glue::EraseRect(local_60);
        .glue::FrameRect(local_60);
        .glue::MoveTo(sVar11 + 4,sVar8 + 4);
        .glue::Line(2,0);
        .glue::Move(3,0);
        .glue::Line(5,0);
      }
      if (*(char *)((int)param_3 + 0xf) != '\0') {
        .glue::ForeColor(0x1e);
        .glue::InsetRect(local_60,1,1);
        .glue::FrameRect(local_60);
        .glue::RGBForeColor(local_30);
        .glue::InsetRect(local_60,1,1);
        .glue::FrameRect(local_60);
        .glue::ForeColor(0x21);
      }
      if (*(char *)((int)param_3 + 0xe) == '\0') {
        .glue::PenPat(auStack_38);
        .glue::MoveTo(sVar11 + (short)(((int)(sVar6 / sVar7) - (int)sVar11) / 2),
                      sVar8 + (short)(((int)(sVar5 / sVar7) - (int)sVar8) / 2));
        .glue::Line(0xfffffffffffffffb,0xfffffffffffffffb);
        .glue::Move(0,0xffffffffffffffff);
        .glue::Line(5,5);
        .glue::Line(5,0xfffffffffffffffb);
        .glue::Move(0,1);
        .glue::Line(0xfffffffffffffff6,10);
        .glue::Move(0xffffffffffffffff,0);
        .glue::Line(5,0xfffffffffffffffb);
        .glue::Move(0xfffffffffffffffb,0xfffffffffffffffb);
        .glue::Line(0xb,0xb);
        .glue::Move(0,0xffffffffffffffff);
        .glue::Line(0xfffffffffffffffb,0xfffffffffffffffb);
        .glue::Move(1,0);
        .glue::Move(5,0xfffffffffffffffb);
        .glue::Line(0xfffffffffffffff5,0xb);
        .glue::Move(6,0xfffffffffffffffa);
        .glue::Line(5,5);
      }
    }
    param_3 = param_3 + 4;
  } while (*param_3 != 0);
  .glue::PenNormal();
  .glue::SetPort(local_70[0]);
  return;
}


// ==== .CheckTheScreens @ 10098320 ====

ulonglong .debug::_CheckTheScreens
                    (undefined8 param_1,short *param_2,int *param_3,undefined4 param_4)

{
  short sVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  char cVar7;
  int *piVar8;
  bool bVar9;
  short sVar10;
  short sVar11;
  short sVar12;
  short sVar13;
  undefined4 uStack00000024;
  undefined4 local_50 [2];
  undefined1 local_48 [8];
  undefined1 local_40 [64];
  
  uStack00000024 = param_4;
  .glue::GetPort(local_50);
  .glue::GetWindowPort(param_1);
  .glue::SetPort();
  .glue::GlobalToLocal(&uStack00000024);
  sVar6 = *(short *)(param_3 + 1);
  sVar12 = *(short *)((int)param_3 + 6);
  sVar11 = *(short *)(param_3 + 2);
  sVar10 = *(short *)((int)param_3 + 10);
  piVar8 = param_3;
  do {
    if (*(char *)((int)piVar8 + 0xd) != '\0') {
      if (*(short *)((int)piVar8 + 6) < sVar12) {
        sVar12 = *(short *)((int)piVar8 + 6);
      }
      if (*(short *)(piVar8 + 1) < sVar6) {
        sVar6 = *(short *)(piVar8 + 1);
      }
      if (sVar10 < *(short *)((int)piVar8 + 10)) {
        sVar10 = *(short *)((int)piVar8 + 10);
      }
      if (sVar11 < *(short *)(piVar8 + 2)) {
        sVar11 = *(short *)(piVar8 + 2);
      }
    }
    piVar8 = piVar8 + 4;
  } while (*piVar8 != 0);
  .glue::OffsetRect(local_48,-sVar12,-sVar6);
  sVar1 = *param_2;
  sVar2 = param_2[1];
  sVar5 = param_2[2];
  sVar3 = param_2[3];
  .glue::InsetRect(local_40,0x14,0x14);
  .glue::OffsetRect(local_40,-sVar2,-sVar1);
  if (sVar10 < sVar11) {
    sVar5 = sVar11 / sVar5;
  }
  else {
    sVar5 = sVar10 / sVar3;
  }
  sVar1 = *param_2;
  sVar2 = param_2[1];
  sVar3 = param_2[2];
  sVar4 = param_2[3];
  .glue::InsetRect(local_40,0x14,0x14);
  sVar13 = 0;
  bVar9 = false;
  piVar8 = param_3;
  do {
    if (*(char *)((int)piVar8 + 0xd) != '\0') {
      .glue::OffsetRect(local_48,(-(short)(((int)(sVar10 / sVar5) - (int)(sVar12 / sVar5)) / 2) -
                                 sVar12 / sVar5) + sVar2 + (short)(((int)sVar4 - (int)sVar2) / 2),
                        (-(short)(((int)(sVar11 / sVar5) - (int)(sVar6 / sVar5)) / 2) -
                        sVar6 / sVar5) + sVar1 + (short)(((int)sVar3 - (int)sVar1) / 2));
      cVar7 = .glue::PtInRect(uStack00000024,local_48);
      if (cVar7 != '\0') {
        bVar9 = true;
        break;
      }
    }
    piVar8 = piVar8 + 4;
    sVar13 = sVar13 + 1;
  } while (*piVar8 != 0);
  sVar6 = 0;
  if (bVar9) {
    sVar6 = sVar13 + 1;
    piVar8 = param_3;
    do {
      *(undefined1 *)((int)piVar8 + 0xf) = 0;
      piVar8 = piVar8 + 4;
    } while (*piVar8 != 0);
    *(undefined1 *)((int)param_3 + sVar6 * 0x10 + -1) = 1;
    _DrawTheScreens(param_1,param_2,param_3,0);
  }
  .glue::SetPort(local_50[0]);
  return ((-(longlong)sVar6 | (longlong)sVar6) & 0xffffffffU) >> 0x1f;
}


// ==== .GetOurDevice @ 100986e0 ====

void .debug::_GetOurDevice(void)

{
  if (DAT_100b8b14 == 0) {
    .glue::GetMainDevice();
  }
  return;
}


// ==== .WindowToDevice @ 10098740 ====

void .debug::_WindowToDevice(undefined8 param_1,undefined4 *param_2,uint *param_3)

{
  int *piVar1;
  
  if (DAT_100b8b08 == (int *)0x0) {
    return;
  }
  piVar1 = *(int **)(*DAT_100b8b08 + 0x16);
  *param_3 = (int)*(short *)(*piVar1 + 4) & 0x3fff;
  *param_2 = *(undefined4 *)*piVar1;
  return;
}


// ==== .MakePointScreenRelative @ 100987a0 ====

void .debug::_MakePointScreenRelative(short *param_1)

{
  param_1[1] = param_1[1] - DAT_100b8b02;
  *param_1 = *param_1 - DAT_100b8b00;
  return;
}


// ==== .MakeRectGlobal @ 10098800 ====

void .debug::_MakeRectGlobal(undefined8 param_1)

{
  .glue::OffsetRect(param_1,DAT_100b8b02,DAT_100b8b00);
  return;
}


// ==== caseD_1009b7e8 @ 1009b7e8 ====

undefined4 * switchD_1009b884::caseD_1009b7e8(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_PTR_100b5e80;
    *param_1 = &PTR_PTR_100b5e90;
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== caseD_1009b840 @ 1009b840 ====

/* WARNING: Control flow encountered bad instruction data */

ulonglong switchD_1009b884::caseD_1009b840
                    (ulonglong param_1,ulonglong param_2,undefined8 param_3,ulonglong param_4)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  longlong lVar7;
  ulonglong unaff_r29;
  ulonglong unaff_r30;
  int iVar8;
  ulonglong unaff_r31;
  
  iVar8 = (int)unaff_r30;
code_r0x1009b840:
switchD_1009b884_caseD_1009b848:
  iVar3 = (int)param_1;
  uVar4 = *(uint *)(iVar3 + 0x398);
switchD_1009b884_caseD_1009b850:
  bVar1 = 0 < (longlong)param_4;
  bVar2 = param_4 == 0;
  if (!bVar2) {
switchD_1009b884_caseD_1009b858:
    uVar6 = (ulonglong)*(uint *)(iVar3 + 0x210);
    goto switchD_1009b884_caseD_1009b860;
  }
switchD_1009b884_caseD_1009b8e8:
  goto switchD_1009b884_caseD_1009b8f0;
switchD_1009b884_caseD_1009b860:
switchD_1009b884_caseD_1009b868:
  uVar6 = LZCOUNT((uint)uVar6 & 0xfff);
  goto switchD_1009b884_caseD_1009b870;
switchD_1009b884_caseD_1009b880:
  do {
    uVar5 = param_2;
    switch((int)lVar7) {
    case 0x1009b7e8:
      bVar2 = param_1 == 0;
      unaff_r31 = param_1;
    case 0x1009b7f0:
      if (!bVar2) {
switchD_1009b884_caseD_1009b7f8:
        *(int *)unaff_r31 = (int)param_2 + 0x3ab0;
switchD_1009b884_caseD_1009b800:
        if (!bVar2) {
          uVar4 = (int)param_2 + 0x3ac0;
switchD_1009b884_caseD_1009b808:
          *(uint *)unaff_r31 = uVar4;
        }
        bVar1 = 0 < (short)param_2;
switchD_1009b884_caseD_1009b810:
        param_1 = unaff_r31;
        unaff_r31 = param_1;
        if (bVar1) {
switchD_1009b884_caseD_1009b818:
          FUN_1009c3e0(param_1);
        }
      }
switchD_1009b884_caseD_1009b820:
      param_1 = unaff_r31;
switchD_1009b884_caseD_1009b828:
switchD_1009b884_caseD_1009b830:
      return param_1;
    case 0x1009b7f8:
      goto switchD_1009b884_caseD_1009b7f8;
    case 0x1009b800:
      goto switchD_1009b884_caseD_1009b800;
    case 0x1009b808:
      goto switchD_1009b884_caseD_1009b808;
    case 0x1009b810:
      goto switchD_1009b884_caseD_1009b810;
    case 0x1009b818:
      goto switchD_1009b884_caseD_1009b818;
    case 0x1009b820:
      goto switchD_1009b884_caseD_1009b820;
    case 0x1009b828:
      goto switchD_1009b884_caseD_1009b828;
    case 0x1009b830:
      goto switchD_1009b884_caseD_1009b830;
    case 0x1009b838:
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    case 0x1009b840:
      goto code_r0x1009b840;
    case 0x1009b848:
      goto switchD_1009b884_caseD_1009b848;
    case 0x1009b850:
      goto switchD_1009b884_caseD_1009b850;
    case 0x1009b858:
      goto switchD_1009b884_caseD_1009b858;
    case 0x1009b860:
      goto switchD_1009b884_caseD_1009b860;
    case 0x1009b868:
      goto switchD_1009b884_caseD_1009b868;
    case 0x1009b870:
switchD_1009b884_caseD_1009b870:
      uVar6 = (uVar6 & 0x1fffffff) * 8;
      lVar7 = 0x1009b860;
    case 0x1009b878:
      lVar7 = lVar7 + -0x78 + uVar6;
      break;
    case 0x1009b880:
      goto switchD_1009b884_caseD_1009b880;
    case 0x1009b888:
    case 0x1009b890:
switchD_1009b884_caseD_1009b898:
switchD_1009b884_caseD_1009b8a0:
switchD_1009b884_caseD_1009b8a8:
switchD_1009b884_caseD_1009b8b0:
switchD_1009b884_caseD_1009b8b8:
switchD_1009b884_caseD_1009b8c0:
switchD_1009b884_caseD_1009b8c8:
switchD_1009b884_caseD_1009b8d0:
switchD_1009b884_caseD_1009b8d8:
switchD_1009b884_caseD_1009b8e0:
      goto switchD_1009b884_caseD_1009b8e8;
    case 0x1009b898:
      goto switchD_1009b884_caseD_1009b898;
    case 0x1009b8a0:
      goto switchD_1009b884_caseD_1009b8a0;
    case 0x1009b8a8:
      goto switchD_1009b884_caseD_1009b8a8;
    case 0x1009b8b0:
      goto switchD_1009b884_caseD_1009b8b0;
    case 0x1009b8b8:
      goto switchD_1009b884_caseD_1009b8b8;
    case 0x1009b8c0:
      goto switchD_1009b884_caseD_1009b8c0;
    case 0x1009b8c8:
      goto switchD_1009b884_caseD_1009b8c8;
    case 0x1009b8d0:
      goto switchD_1009b884_caseD_1009b8d0;
    case 0x1009b8d8:
      goto switchD_1009b884_caseD_1009b8d8;
    case 0x1009b8e0:
      goto switchD_1009b884_caseD_1009b8e0;
    case 0x1009b8e8:
      goto switchD_1009b884_caseD_1009b8e8;
    case 0x1009b8f0:
      goto switchD_1009b884_caseD_1009b8f0;
    case 0x1009b8f8:
      goto switchD_1009b884_caseD_1009b8f8;
    case 0x1009b900:
      goto switchD_1009b884_caseD_1009b900;
    case 0x1009b908:
      goto switchD_1009b884_caseD_1009b908;
    case 0x1009b910:
      goto switchD_1009b884_caseD_1009b910;
    case 0x1009b918:
      goto switchD_1009b884_caseD_1009b918;
    case 0x1009b920:
      goto switchD_1009b884_caseD_1009b920;
    case 0x1009b928:
      goto switchD_1009b884_caseD_1009b928;
    case 0x1009b930:
      goto switchD_1009b884_caseD_1009b930;
    case 0x1009b938:
      goto switchD_1009b884_caseD_1009b938;
    case 0x1009b940:
      goto switchD_1009b884_caseD_1009b940;
    case 0x1009b948:
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    case 0x1009b950:
      goto LAB_1009b954;
    case 0x1009b958:
      goto switchD_1009b884_caseD_1009b958;
    case 0x1009b960:
switchD_1009b884_caseD_1009b960:
      *(int *)register0x0000000c = (int)param_1;
      return param_1;
    case 0x1009b968:
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    case 0x1009b970:
    case 0x1009b978:
      unaff_r31 = uVar6;
switchD_1009b884_caseD_1009b980:
      unaff_r30 = param_2;
switchD_1009b884_caseD_1009b988:
      iVar8 = (int)unaff_r30;
      unaff_r29 = param_1;
switchD_1009b884_caseD_1009b990:
      FUN_1009ad00();
switchD_1009b884_caseD_1009b998:
      param_1 = unaff_r29;
      uVar6 = (ulonglong)*(uint *)((int)param_1 + 0x3a0);
      unaff_r29 = param_1;
switchD_1009b884_caseD_1009b9a0:
      uVar5 = (ulonglong)*(uint *)((int)unaff_r31 + 8);
      uVar4 = *(uint *)((int)unaff_r29 + 0x3b0);
switchD_1009b884_caseD_1009b9a8:
      uVar5 = uVar6 + uVar5;
      *(uint *)uVar5 = uVar4;
switchD_1009b884_caseD_1009b9b0:
      *(undefined4 *)((int)uVar5 + 4) = *(undefined4 *)((int)unaff_r29 + 0x3ac);
switchD_1009b884_caseD_1009b9b8:
      *(undefined4 *)((int)uVar5 + 8) = *(undefined4 *)((int)unaff_r29 + 0x3b4);
switchD_1009b884_caseD_1009b9c0:
      *(int *)((int)uVar5 + 0x14) = (int)unaff_r31;
      uVar6 = (ulonglong)*(uint *)(iVar8 + 4);
switchD_1009b884_caseD_1009b9c8:
      uVar4 = *(uint *)((int)unaff_r31 + 4);
      uVar5 = (ulonglong)*(uint *)(iVar8 + 0x14);
switchD_1009b884_caseD_1009b9d0:
      param_4 = (ulonglong)*(byte *)((int)param_2 + -0x6e54);
      uVar6 = uVar6 + uVar4;
switchD_1009b884_caseD_1009b9d8:
      param_1 = caseD_1009b840(param_1,uVar5,uVar6,param_4);
switchD_1009b884_caseD_1009b9e0:
      return param_1;
    case 0x1009b980:
      goto switchD_1009b884_caseD_1009b980;
    case 0x1009b988:
      goto switchD_1009b884_caseD_1009b988;
    case 0x1009b990:
      goto switchD_1009b884_caseD_1009b990;
    case 0x1009b998:
      goto switchD_1009b884_caseD_1009b998;
    case 0x1009b9a0:
      goto switchD_1009b884_caseD_1009b9a0;
    case 0x1009b9a8:
      goto switchD_1009b884_caseD_1009b9a8;
    case 0x1009b9b0:
      goto switchD_1009b884_caseD_1009b9b0;
    case 0x1009b9b8:
      goto switchD_1009b884_caseD_1009b9b8;
    case 0x1009b9c0:
      goto switchD_1009b884_caseD_1009b9c0;
    case 0x1009b9c8:
      goto switchD_1009b884_caseD_1009b9c8;
    case 0x1009b9d0:
      goto switchD_1009b884_caseD_1009b9d0;
    case 0x1009b9d8:
      goto switchD_1009b884_caseD_1009b9d8;
    case 0x1009b9e0:
      goto switchD_1009b884_caseD_1009b9e0;
    }
  } while( true );
switchD_1009b884_caseD_1009b8f0:
switchD_1009b884_caseD_1009b8f8:
switchD_1009b884_caseD_1009b900:
switchD_1009b884_caseD_1009b908:
switchD_1009b884_caseD_1009b910:
switchD_1009b884_caseD_1009b918:
switchD_1009b884_caseD_1009b920:
switchD_1009b884_caseD_1009b928:
switchD_1009b884_caseD_1009b930:
switchD_1009b884_caseD_1009b938:
  if (param_4 != 0) {
switchD_1009b884_caseD_1009b940:
                    /* WARNING: Bad instruction - Truncating control flow here */
    halt_baddata();
  }
LAB_1009b954:
  register0x0000000c = *(BADSPACEBASE **)(iVar3 + 0x3a4);
switchD_1009b884_caseD_1009b958:
  param_1 = (ulonglong)**(uint **)(iVar3 + 0x39c);
  goto switchD_1009b884_caseD_1009b960;
}


// ==== caseD_1009b970 @ 1009b970 ====

void switchD_1009b884::caseD_1009b970(int param_1,int param_2,int param_3)

{
  undefined **ppuVar1;
  undefined4 *puVar2;
  
  ppuVar1 = &_toc;
  FUN_1009ad00();
  puVar2 = (undefined4 *)(*(int *)(param_1 + 0x3a0) + *(int *)(param_3 + 8));
  *puVar2 = *(undefined4 *)(param_1 + 0x3b0);
  puVar2[1] = *(undefined4 *)(param_1 + 0x3ac);
  puVar2[2] = *(undefined4 *)(param_1 + 0x3b4);
  puVar2[5] = param_3;
  caseD_1009b840(param_1,*(undefined4 *)(param_2 + 0x14),
                 (ulonglong)*(uint *)(param_2 + 4) + (ulonglong)*(uint *)(param_3 + 4),
                 *(undefined1 *)(ppuVar1 + -0x1b95));
  return;
}


// ==== caseD_1009bd10 @ 1009bd10 ====

/* WARNING: Control flow encountered bad instruction data */

void switchD_1009bd7c::caseD_1009bd10(int *param_1,longlong param_2,ulonglong param_3)

{
  int iVar1;
  undefined1 *puVar2;
  int iVar3;
  undefined1 *puVar4;
  int *piVar5;
  int in_r13;
  int unaff_r14;
  int unaff_r15;
  int unaff_r16;
  int unaff_r17;
  int unaff_r18;
  int unaff_r19;
  int unaff_r20;
  int unaff_r21;
  int unaff_r22;
  int unaff_r23;
  int unaff_r24;
  int unaff_r25;
  int unaff_r26;
  int unaff_r27;
  int unaff_r28;
  int unaff_r29;
  undefined1 *unaff_r30;
  undefined4 *puVar6;
  int *unaff_r31;
  byte in_cr0;
  byte in_cr1;
  byte in_cr2;
  byte in_cr3;
  byte unaff_cr4;
  byte in_cr5;
  byte in_cr6;
  byte in_cr7;
  int in_LR;
  ulonglong in_USPGR0;
  undefined8 in_f14;
  undefined8 in_f15;
  undefined8 in_f16;
  undefined8 in_f17;
  undefined8 in_f18;
  undefined8 in_f19;
  undefined8 in_f20;
  undefined8 in_f21;
  undefined8 in_f22;
  undefined8 in_f23;
  undefined8 in_f24;
  undefined8 in_f25;
  undefined8 in_f26;
  undefined8 in_f27;
  undefined8 in_f28;
  undefined8 in_f29;
  undefined8 in_f30;
  undefined8 in_f31;
  undefined4 in_vr20_32_0;
  undefined4 in_vr20_32_1;
  undefined4 in_vr20_32_2;
  undefined4 in_vr20_32_3;
  undefined4 in_vr21_32_0;
  undefined4 in_vr21_32_1;
  undefined4 in_vr21_32_2;
  undefined4 in_vr21_32_3;
  undefined4 in_vr22_32_0;
  undefined4 in_vr22_32_1;
  undefined4 in_vr22_32_2;
  undefined4 in_vr22_32_3;
  undefined4 in_vr23_32_0;
  undefined4 in_vr23_32_1;
  undefined4 in_vr23_32_2;
  undefined4 in_vr23_32_3;
  undefined4 in_vr24_32_0;
  undefined4 in_vr24_32_1;
  undefined4 in_vr24_32_2;
  undefined4 in_vr24_32_3;
  undefined4 in_vr25_32_0;
  undefined4 in_vr25_32_1;
  undefined4 in_vr25_32_2;
  undefined4 in_vr25_32_3;
  undefined4 in_vr26_32_0;
  undefined4 in_vr26_32_1;
  undefined4 in_vr26_32_2;
  undefined4 in_vr26_32_3;
  undefined4 in_vr27_32_0;
  undefined4 in_vr27_32_1;
  undefined4 in_vr27_32_2;
  undefined4 in_vr27_32_3;
  undefined4 in_vr28_32_0;
  undefined4 in_vr28_32_1;
  undefined4 in_vr28_32_2;
  undefined4 in_vr28_32_3;
  undefined4 in_vr29_32_0;
  undefined4 in_vr29_32_1;
  undefined4 in_vr29_32_2;
  undefined4 in_vr29_32_3;
  undefined4 in_vr30_32_0;
  undefined4 in_vr30_32_1;
  undefined4 in_vr30_32_2;
  undefined4 in_vr30_32_3;
  undefined4 in_vr31_32_0;
  undefined4 in_vr31_32_1;
  undefined4 in_vr31_32_2;
  undefined4 in_vr31_32_3;
  
code_r0x1009bd10:
  puVar4 = unaff_r30;
  iVar1 = in_LR;
  puVar6 = (undefined4 *)puVar4;
  goto switchD_1009bd7c_caseD_1009bd18;
switchD_1009bd7c_caseD_1009bd78:
  do {
    in_LR = 0x1009bd5c;
    unaff_r30 = (undefined1 *)puVar6;
    switch(iVar3) {
    case 0x1009bce0:
      if (iVar1 != 0) goto switchD_1009bd7c_caseD_1009bce8;
      caseD_1009bea0();
    case 0x1009bcf8:
switchD_1009bd7c_caseD_1009bd00:
switchD_1009bd7c_caseD_1009bd08:
      return;
    case 0x1009bce8:
switchD_1009bd7c_caseD_1009bce8:
      caseD_1009bd10();
    case 0x1009bcf0:
    case 0x1009bd00:
      goto switchD_1009bd7c_caseD_1009bd00;
    case 0x1009bd08:
      goto switchD_1009bd7c_caseD_1009bd08;
    case 0x1009bd10:
      goto code_r0x1009bd10;
    case 0x1009bd18:
switchD_1009bd7c_caseD_1009bd18:
      piVar5 = unaff_r31;
      *(int **)((int)register0x0000000c + -4) = piVar5;
    case 0x1009bd20:
      *(undefined4 **)((int)register0x0000000c + -8) = puVar6;
      *(int *)((int)register0x0000000c + 8) = iVar1;
    case 0x1009bd28:
      *(int **)((int)register0x0000000c + 0x18) = param_1;
      *(int *)((int)register0x0000000c + 0x1c) = (int)param_2;
    case 0x1009bd30:
      puVar6 = (undefined4 *)register0x0000000c;
      *(int *)((int)puVar6 + 0x20) = (int)param_3;
      register0x0000000c = (BADSPACEBASE *)puVar6;
    case 0x1009bd38:
      puVar2 = (undefined1 *)register0x0000000c;
      register0x0000000c = (BADSPACEBASE *)(puVar2 + -0x400);
      *(undefined4 **)register0x0000000c = puVar6;
    case 0x1009bd40:
      unaff_r31 = (int *)(puVar2 + -0x3c0);
      *(int *)(puVar2 + -0x74) = in_r13;
      *(int *)(puVar2 + -0x70) = unaff_r14;
      *(int *)(puVar2 + -0x6c) = unaff_r15;
      *(int *)(puVar2 + -0x68) = unaff_r16;
      *(int *)(puVar2 + -100) = unaff_r17;
      *(int *)(puVar2 + -0x60) = unaff_r18;
      *(int *)(puVar2 + -0x5c) = unaff_r19;
      *(int *)(puVar2 + -0x58) = unaff_r20;
      *(int *)(puVar2 + -0x54) = unaff_r21;
      *(int *)(puVar2 + -0x50) = unaff_r22;
      *(int *)(puVar2 + -0x4c) = unaff_r23;
      *(int *)(puVar2 + -0x48) = unaff_r24;
      *(int *)(puVar2 + -0x44) = unaff_r25;
      *(int *)(puVar2 + -0x40) = unaff_r26;
      *(int *)(puVar2 + -0x3c) = unaff_r27;
      *(int *)(puVar2 + -0x38) = unaff_r28;
      *(int *)(puVar2 + -0x34) = unaff_r29;
      *(undefined4 **)(puVar2 + -0x30) = puVar6;
      *(int **)(puVar2 + -0x2c) = unaff_r31;
    case 0x1009bd48:
      *(undefined1 **)(puVar2 + -0x30) = puVar4;
      *(int **)(puVar2 + -0x2c) = piVar5;
    case 0x1009bd50:
      *(int *)(puVar2 + -0x1b0) = (int)in_USPGR0;
      param_3 = in_USPGR0;
    case 0x1009bd58:
      *(int *)(puVar2 + -0x1b0) = (int)param_3;
    case 0x1009bd60:
      param_3 = LZCOUNT((uint)param_3 & 0xfff);
    case 0x1009bd68:
      param_3 = (param_3 & 0x1fffffff) * 8;
      param_2 = 0x1009bd5c;
    case 0x1009bd70:
      param_2 = param_2 + -0x7c + param_3;
      iVar3 = (int)param_2;
      break;
    case 0x1009bd78:
      goto switchD_1009bd7c_caseD_1009bd78;
    case 0x1009bd80:
      *(undefined4 *)(puVar2 + -0x280) = in_vr20_32_0;
      *(undefined4 *)(puVar2 + -0x27c) = in_vr20_32_1;
      *(undefined4 *)(puVar2 + -0x278) = in_vr20_32_2;
      *(undefined4 *)(puVar2 + -0x274) = in_vr20_32_3;
    case 0x1009bd88:
      *(undefined4 *)(puVar2 + -0x270) = in_vr21_32_0;
      *(undefined4 *)(puVar2 + -0x26c) = in_vr21_32_1;
      *(undefined4 *)(puVar2 + -0x268) = in_vr21_32_2;
      *(undefined4 *)(puVar2 + -0x264) = in_vr21_32_3;
    case 0x1009bd90:
      goto switchD_1009bd7c_caseD_1009bd90;
    case 0x1009bd98:
      goto switchD_1009bd7c_caseD_1009bd98;
    case 0x1009bda0:
      goto switchD_1009bd7c_caseD_1009bda0;
    case 0x1009bda8:
      goto switchD_1009bd7c_caseD_1009bda8;
    case 0x1009bdb0:
      goto switchD_1009bd7c_caseD_1009bdb0;
    case 0x1009bdb8:
      goto switchD_1009bd7c_caseD_1009bdb8;
    case 0x1009bdc0:
      goto switchD_1009bd7c_caseD_1009bdc0;
    case 0x1009bdc8:
      goto switchD_1009bd7c_caseD_1009bdc8;
    case 0x1009bdd0:
      goto switchD_1009bd7c_caseD_1009bdd0;
    case 0x1009bdd8:
      goto switchD_1009bd7c_caseD_1009bdd8;
    case 0x1009bde0:
      goto switchD_1009bd7c_caseD_1009bde0;
    case 0x1009bde8:
      goto switchD_1009bd7c_caseD_1009bde8;
    case 0x1009bdf0:
                    /* WARNING: Bad instruction - Truncating control flow here */
      halt_baddata();
    case 0x1009bdf8:
    case 0x1009be00:
      *(undefined8 *)(puVar2 + -0x138) = in_f14;
      *(undefined8 *)(puVar2 + -0x130) = in_f15;
    case 0x1009be08:
      goto switchD_1009bd7c_caseD_1009be08;
    case 0x1009be10:
      goto switchD_1009bd7c_caseD_1009be10;
    case 0x1009be18:
      goto switchD_1009bd7c_caseD_1009be18;
    case 0x1009be20:
      goto switchD_1009bd7c_caseD_1009be20;
    case 0x1009be28:
      goto switchD_1009bd7c_caseD_1009be28;
    case 0x1009be30:
      goto switchD_1009bd7c_caseD_1009be30;
    case 0x1009be38:
      goto switchD_1009bd7c_caseD_1009be38;
    case 0x1009be40:
      goto switchD_1009bd7c_caseD_1009be40;
    case 0x1009be48:
      goto switchD_1009bd7c_caseD_1009be48;
    case 0x1009be50:
      goto switchD_1009bd7c_caseD_1009be50;
    case 0x1009be58:
      goto switchD_1009bd7c_caseD_1009be58;
    case 0x1009be60:
      goto switchD_1009bd7c_caseD_1009be60;
    case 0x1009be68:
      goto switchD_1009bd7c_caseD_1009be68;
    case 0x1009be70:
      goto switchD_1009bd7c_caseD_1009be70;
    case 0x1009be78:
      goto switchD_1009bd7c_caseD_1009be78;
    case 0x1009be80:
      goto switchD_1009bd7c_caseD_1009be80;
    case 0x1009be88:
      goto switchD_1009bd7c_caseD_1009be88;
    case 0x1009be90:
      goto switchD_1009bd7c_caseD_1009be90;
    case 0x1009be98:
      goto switchD_1009bd7c_caseD_1009be98;
    case 0x1009bea0:
      iVar1 = 0x1009bd5c;
      puVar4 = (undefined1 *)puVar6;
    case 0x1009bea8:
      *(int **)(puVar2 + -0x404) = unaff_r31;
      piVar5 = unaff_r31;
    case 0x1009beb0:
      goto switchD_1009bd7c_caseD_1009beb0;
    case 0x1009beb8:
      goto switchD_1009bd7c_caseD_1009beb8;
    case 0x1009bec0:
      goto switchD_1009bd7c_caseD_1009bec0;
    case 0x1009bec8:
      goto switchD_1009bd7c_caseD_1009bec8;
    case 0x1009bed0:
      goto switchD_1009bd7c_caseD_1009bed0;
    case 0x1009bed8:
      goto switchD_1009bd7c_caseD_1009bed8;
    }
  } while( true );
switchD_1009bd7c_caseD_1009beb0:
  *(undefined4 **)(puVar2 + -0x408) = puVar6;
  *(int *)(puVar2 + -0x3f8) = iVar1;
switchD_1009bd7c_caseD_1009beb8:
  *(int **)(puVar2 + -1000) = param_1;
  *(int *)(puVar2 + -0x3e4) = iVar3;
switchD_1009bd7c_caseD_1009bec0:
  *(int *)(puVar2 + -0x3e0) = (int)param_3;
  puVar6 = (undefined4 *)register0x0000000c;
switchD_1009bd7c_caseD_1009bec8:
  register0x0000000c = (BADSPACEBASE *)(puVar2 + -0x800);
  *(undefined4 **)register0x0000000c = puVar6;
  goto switchD_1009bd7c_caseD_1009bed0;
switchD_1009bd7c_caseD_1009be08:
  *(undefined8 *)(puVar2 + -0x128) = in_f16;
  *(undefined8 *)(puVar2 + -0x120) = in_f17;
switchD_1009bd7c_caseD_1009be10:
  *(undefined8 *)(puVar2 + -0x118) = in_f18;
  *(undefined8 *)(puVar2 + -0x110) = in_f19;
switchD_1009bd7c_caseD_1009be18:
  *(undefined8 *)(puVar2 + -0x108) = in_f20;
  *(undefined8 *)(puVar2 + -0x100) = in_f21;
switchD_1009bd7c_caseD_1009be20:
  *(undefined8 *)(puVar2 + -0xf8) = in_f22;
  *(undefined8 *)(puVar2 + -0xf0) = in_f23;
switchD_1009bd7c_caseD_1009be28:
  *(undefined8 *)(puVar2 + -0xe8) = in_f24;
  *(undefined8 *)(puVar2 + -0xe0) = in_f25;
switchD_1009bd7c_caseD_1009be30:
  *(undefined8 *)(puVar2 + -0xd8) = in_f26;
  *(undefined8 *)(puVar2 + -0xd0) = in_f27;
switchD_1009bd7c_caseD_1009be38:
  *(undefined8 *)(puVar2 + -200) = in_f28;
  *(undefined8 *)(puVar2 + -0xc0) = in_f29;
switchD_1009bd7c_caseD_1009be40:
  *(undefined8 *)(puVar2 + -0xb8) = in_f30;
  *(undefined8 *)(puVar2 + -0xb0) = in_f31;
switchD_1009bd7c_caseD_1009be48:
  *(uint *)(puVar2 + -0x28) =
       (uint)(in_cr0 & 0xf) << 0x1c | (uint)(in_cr1 & 0xf) << 0x18 | (uint)(in_cr2 & 0xf) << 0x14 |
       (uint)(in_cr3 & 0xf) << 0x10 | (uint)(unaff_cr4 & 0xf) << 0xc | (uint)(in_cr5 & 0xf) << 8 |
       (uint)(in_cr6 & 0xf) << 4 | (uint)(in_cr7 & 0xf);
switchD_1009bd7c_caseD_1009be50:
  param_1 = *(int **)register0x0000000c;
  iVar3 = param_1[2];
switchD_1009bd7c_caseD_1009be58:
  *(int **)(puVar2 + -0x24) = param_1;
  *(int **)(puVar2 + -0x1c) = param_1;
switchD_1009bd7c_caseD_1009be60:
  *(int *)(puVar2 + -0x18) = iVar3;
  param_1 = *(int **)((int)puVar6 + 0x18);
switchD_1009bd7c_caseD_1009be68:
  *(int **)(puVar2 + -0x14) = param_1;
  param_1 = *(int **)((int)puVar6 + 0x1c);
switchD_1009bd7c_caseD_1009be70:
  *(int **)(puVar2 + -0x10) = param_1;
  param_1 = *(int **)((int)puVar6 + 0x20);
switchD_1009bd7c_caseD_1009be78:
  *(int **)(puVar2 + -0xc) = param_1;
  param_1 = unaff_r31;
switchD_1009bd7c_caseD_1009be80:
  FUN_1009ba00(param_1);
switchD_1009bd7c_caseD_1009be88:
  goto switchD_1009bd7c_caseD_1009be90;
switchD_1009bd7c_caseD_1009bd90:
  *(undefined4 *)(puVar2 + -0x260) = in_vr22_32_0;
  *(undefined4 *)(puVar2 + -0x25c) = in_vr22_32_1;
  *(undefined4 *)(puVar2 + -600) = in_vr22_32_2;
  *(undefined4 *)(puVar2 + -0x254) = in_vr22_32_3;
switchD_1009bd7c_caseD_1009bd98:
  *(undefined4 *)(puVar2 + -0x250) = in_vr23_32_0;
  *(undefined4 *)(puVar2 + -0x24c) = in_vr23_32_1;
  *(undefined4 *)(puVar2 + -0x248) = in_vr23_32_2;
  *(undefined4 *)(puVar2 + -0x244) = in_vr23_32_3;
switchD_1009bd7c_caseD_1009bda0:
  *(undefined4 *)(puVar2 + -0x240) = in_vr24_32_0;
  *(undefined4 *)(puVar2 + -0x23c) = in_vr24_32_1;
  *(undefined4 *)(puVar2 + -0x238) = in_vr24_32_2;
  *(undefined4 *)(puVar2 + -0x234) = in_vr24_32_3;
switchD_1009bd7c_caseD_1009bda8:
  *(undefined4 *)(puVar2 + -0x230) = in_vr25_32_0;
  *(undefined4 *)(puVar2 + -0x22c) = in_vr25_32_1;
  *(undefined4 *)(puVar2 + -0x228) = in_vr25_32_2;
  *(undefined4 *)(puVar2 + -0x224) = in_vr25_32_3;
switchD_1009bd7c_caseD_1009bdb0:
  *(undefined4 *)(puVar2 + -0x220) = in_vr26_32_0;
  *(undefined4 *)(puVar2 + -0x21c) = in_vr26_32_1;
  *(undefined4 *)(puVar2 + -0x218) = in_vr26_32_2;
  *(undefined4 *)(puVar2 + -0x214) = in_vr26_32_3;
switchD_1009bd7c_caseD_1009bdb8:
  *(undefined4 *)(puVar2 + -0x210) = in_vr27_32_0;
  *(undefined4 *)(puVar2 + -0x20c) = in_vr27_32_1;
  *(undefined4 *)(puVar2 + -0x208) = in_vr27_32_2;
  *(undefined4 *)(puVar2 + -0x204) = in_vr27_32_3;
switchD_1009bd7c_caseD_1009bdc0:
  *(undefined4 *)(puVar2 + -0x200) = in_vr28_32_0;
  *(undefined4 *)(puVar2 + -0x1fc) = in_vr28_32_1;
  *(undefined4 *)(puVar2 + -0x1f8) = in_vr28_32_2;
  *(undefined4 *)(puVar2 + -500) = in_vr28_32_3;
switchD_1009bd7c_caseD_1009bdc8:
  *(undefined4 *)(puVar2 + -0x1f0) = in_vr29_32_0;
  *(undefined4 *)(puVar2 + -0x1ec) = in_vr29_32_1;
  *(undefined4 *)(puVar2 + -0x1e8) = in_vr29_32_2;
  *(undefined4 *)(puVar2 + -0x1e4) = in_vr29_32_3;
switchD_1009bd7c_caseD_1009bdd0:
  *(undefined4 *)(puVar2 + -0x1e0) = in_vr30_32_0;
  *(undefined4 *)(puVar2 + -0x1dc) = in_vr30_32_1;
  *(undefined4 *)(puVar2 + -0x1d8) = in_vr30_32_2;
  *(undefined4 *)(puVar2 + -0x1d4) = in_vr30_32_3;
switchD_1009bd7c_caseD_1009bdd8:
  *(undefined4 *)(puVar2 + -0x1d0) = in_vr31_32_0;
  *(undefined4 *)(puVar2 + -0x1cc) = in_vr31_32_1;
  *(undefined4 *)(puVar2 + -0x1c8) = in_vr31_32_2;
  *(undefined4 *)(puVar2 + -0x1c4) = in_vr31_32_3;
  goto switchD_1009bd7c_caseD_1009bde0;
switchD_1009bd7c_caseD_1009bed0:
  unaff_r31 = (int *)((int)register0x0000000c + 0x40);
  *(int *)((int)register0x0000000c + 0x38c) = in_r13;
  *(int *)((int)register0x0000000c + 0x390) = unaff_r14;
  *(int *)((int)register0x0000000c + 0x394) = unaff_r15;
  *(int *)((int)register0x0000000c + 0x398) = unaff_r16;
  *(int *)((int)register0x0000000c + 0x39c) = unaff_r17;
  *(int *)((int)register0x0000000c + 0x3a0) = unaff_r18;
  *(int *)((int)register0x0000000c + 0x3a4) = unaff_r19;
  *(int *)((int)register0x0000000c + 0x3a8) = unaff_r20;
  *(int *)((int)register0x0000000c + 0x3ac) = unaff_r21;
  *(int *)((int)register0x0000000c + 0x3b0) = unaff_r22;
  *(int *)((int)register0x0000000c + 0x3b4) = unaff_r23;
  *(int *)((int)register0x0000000c + 0x3b8) = unaff_r24;
  *(int *)((int)register0x0000000c + 0x3bc) = unaff_r25;
  *(int *)((int)register0x0000000c + 0x3c0) = unaff_r26;
  *(int *)((int)register0x0000000c + 0x3c4) = unaff_r27;
  *(int *)((int)register0x0000000c + 0x3c8) = unaff_r28;
  *(int *)((int)register0x0000000c + 0x3cc) = unaff_r29;
  *(undefined4 **)((int)register0x0000000c + 0x3d0) = puVar6;
  *(int **)((int)register0x0000000c + 0x3d4) = unaff_r31;
switchD_1009bd7c_caseD_1009bed8:
  unaff_r31[0xe4] = (int)puVar4;
  unaff_r31[0xe5] = (int)piVar5;
  *(undefined8 *)(unaff_r31 + 0xa2) = in_f14;
  *(undefined8 *)(unaff_r31 + 0xa4) = in_f15;
  *(undefined8 *)(unaff_r31 + 0xa6) = in_f16;
  *(undefined8 *)(unaff_r31 + 0xa8) = in_f17;
  *(undefined8 *)(unaff_r31 + 0xaa) = in_f18;
  *(undefined8 *)(unaff_r31 + 0xac) = in_f19;
  *(undefined8 *)(unaff_r31 + 0xae) = in_f20;
  *(undefined8 *)(unaff_r31 + 0xb0) = in_f21;
  *(undefined8 *)(unaff_r31 + 0xb2) = in_f22;
  *(undefined8 *)(unaff_r31 + 0xb4) = in_f23;
  *(undefined8 *)(unaff_r31 + 0xb6) = in_f24;
  *(undefined8 *)(unaff_r31 + 0xb8) = in_f25;
  *(undefined8 *)(unaff_r31 + 0xba) = in_f26;
  *(undefined8 *)(unaff_r31 + 0xbc) = in_f27;
  *(undefined8 *)(unaff_r31 + 0xbe) = in_f28;
  *(undefined8 *)(unaff_r31 + 0xc0) = in_f29;
  *(undefined8 *)(unaff_r31 + 0xc2) = in_f30;
  *(undefined8 *)(unaff_r31 + 0xc4) = in_f31;
  unaff_r31[0xe6] =
       (uint)(in_cr0 & 0xf) << 0x1c | (uint)(in_cr1 & 0xf) << 0x18 | (uint)(in_cr2 & 0xf) << 0x14 |
       (uint)(in_cr3 & 0xf) << 0x10 | (uint)(unaff_cr4 & 0xf) << 0xc | (uint)(in_cr5 & 0xf) << 8 |
       (uint)(in_cr6 & 0xf) << 4 | (uint)(in_cr7 & 0xf);
  iVar1 = *(int *)register0x0000000c;
  iVar3 = *(int *)(iVar1 + 8);
  unaff_r31[0xe7] = iVar1;
  unaff_r31[0xe9] = iVar1;
  unaff_r31[0xea] = iVar3;
  unaff_r31[0xeb] = *(int *)((int)puVar6 + 0x18);
  unaff_r31[0xec] = *(int *)((int)puVar6 + 0x1c);
  unaff_r31[0xed] = *(int *)((int)puVar6 + 0x20);
  FUN_1009ba00(unaff_r31);
  return;
switchD_1009bd7c_caseD_1009bde0:
switchD_1009bd7c_caseD_1009bde8:
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
switchD_1009bd7c_caseD_1009be90:
switchD_1009bd7c_caseD_1009be98:
  return;
}


// ==== caseD_1009bea0 @ 1009bea0 ====

/* WARNING: Heritage AFTER dead removal. Example location: s0x00000008 : 0x1009bf34 */
/* WARNING: Restarted to delay deadcode elimination for space: stack */

void switchD_1009bd7c::caseD_1009bea0(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  byte in_cr0;
  byte in_cr1;
  byte in_cr2;
  byte in_cr3;
  byte unaff_cr4;
  byte in_cr5;
  byte in_cr6;
  byte in_cr7;
  undefined4 in_stack_00000008;
  undefined4 uStack00000018;
  undefined4 uStack0000001c;
  undefined4 uStack00000020;
  undefined1 auStack_3c0 [920];
  uint uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_1c;
  undefined4 uStack_18;
  undefined4 uStack_14;
  undefined4 uStack_10;
  undefined4 uStack_c;
  
  uStack_28 = (uint)(in_cr0 & 0xf) << 0x1c | (uint)(in_cr1 & 0xf) << 0x18 |
              (uint)(in_cr2 & 0xf) << 0x14 | (uint)(in_cr3 & 0xf) << 0x10 |
              (uint)(unaff_cr4 & 0xf) << 0xc | (uint)(in_cr5 & 0xf) << 8 | (uint)(in_cr6 & 0xf) << 4
              | (uint)(in_cr7 & 0xf);
  uStack_18 = in_stack_00000008;
  uStack00000018 = param_1;
  uStack0000001c = param_2;
  uStack00000020 = param_3;
  puStack_24 = (undefined1 *)register0x0000000c;
  puStack_1c = (undefined1 *)register0x0000000c;
  uStack_14 = param_1;
  uStack_10 = param_2;
  uStack_c = param_3;
  FUN_1009ba00(auStack_3c0);
  return;
}


// ==== entry @ 1009c510 ====

void entry(void)

{
  int iVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  undefined4 uVar4;
  undefined1 local_8 [8];
  
  uVar2 = ZEXT48(&_toc);
  FUN_1009c4f0();
  uVar3 = FUN_1009c500();
  iVar1 = (int)uVar2;
  uVar4 = FUN_1009a390(*(undefined4 *)(iVar1 + -0x7394),*(undefined4 *)(iVar1 + -0x7398),
                       uVar2 - 0x8000,uVar2 + 0x6cb8,*(undefined4 *)(iVar1 + -0x73a4),
                       *(undefined4 *)(iVar1 + -0x73a8),uVar3);
  *(undefined4 *)((int)uVar2 + -0x6e40) = uVar4;
  FUN_10000000();
  .debug::_main(0,local_8);
  FUN_1009c890(0);
  return;
}


// ==== Gestalt @ 100a1398 ====

void .glue::Gestalt(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a13ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Gestalt)();
  return;
}


// ==== NewPtrClear @ 100a13b0 ====

void .glue::NewPtrClear(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a13c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewPtrClear)();
  return;
}


// ==== MoreMasters @ 100a13c8 ====

void .glue::MoreMasters(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a13dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MoreMasters)();
  return;
}


// ==== AutoSleepControl @ 100a13e0 ====

void .glue::AutoSleepControl(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a13f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AutoSleepControl)();
  return;
}


// ==== DimmingControl @ 100a13f8 ====

void .glue::DimmingControl(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a140c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DimmingControl)();
  return;
}


// ==== WaitNextEvent @ 100a1410 ====

void .glue::WaitNextEvent(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1424. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::WaitNextEvent)();
  return;
}


// ==== NewPtr @ 100a1428 ====

void .glue::NewPtr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a143c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewPtr)();
  return;
}


// ==== DisposePtr @ 100a1440 ====

void .glue::DisposePtr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1454. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposePtr)();
  return;
}


// ==== ExitToShell @ 100a1458 ====

void .glue::ExitToShell(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a146c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ExitToShell)();
  return;
}


// ==== NumToString @ 100a1470 ====

void .glue::NumToString(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1484. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NumToString)();
  return;
}


// ==== ParamText @ 100a1488 ====

void .glue::ParamText(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a149c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ParamText)();
  return;
}


// ==== GetGDevice @ 100a14a0 ====

void .glue::GetGDevice(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a14b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetGDevice)();
  return;
}


// ==== GetMainDevice @ 100a14b8 ====

void .glue::GetMainDevice(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a14cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetMainDevice)();
  return;
}


// ==== SetGDevice @ 100a14d0 ====

void .glue::SetGDevice(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a14e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetGDevice)();
  return;
}


// ==== ShowCursor @ 100a14e8 ====

void .glue::ShowCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a14fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ShowCursor)();
  return;
}


// ==== Alert @ 100a1500 ====

void .glue::Alert(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1514. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Alert)();
  return;
}


// ==== MPTerminateTask @ 100a1518 ====

void .glue::MPTerminateTask(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a152c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MPTerminateTask)();
  return;
}


// ==== MPDeleteQueue @ 100a1530 ====

void .glue::MPDeleteQueue(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1544. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MPDeleteQueue)();
  return;
}


// ==== SetDepth @ 100a1548 ====

void .glue::SetDepth(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a155c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetDepth)();
  return;
}


// ==== MemError @ 100a1560 ====

void .glue::MemError(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1574. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MemError)();
  return;
}


// ==== BlockMove @ 100a1578 ====

void .glue::BlockMove(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a158c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::BlockMove)();
  return;
}


// ==== DebugStr @ 100a1590 ====

void .glue::DebugStr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a15a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DebugStr)();
  return;
}


// ==== _MPIsFullyInitialized @ 100a15a8 ====

void .glue::_MPIsFullyInitialized(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a15bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::_MPIsFullyInitialized)();
  return;
}


// ==== MPCreateQueue @ 100a15c0 ====

void .glue::MPCreateQueue(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a15d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MPCreateQueue)();
  return;
}


// ==== MPCreateSemaphore @ 100a15d8 ====

void .glue::MPCreateSemaphore(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a15ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MPCreateSemaphore)();
  return;
}


// ==== MPWaitOnSemaphore @ 100a15f0 ====

void .glue::MPWaitOnSemaphore(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1604. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MPWaitOnSemaphore)();
  return;
}


// ==== GetKeys @ 100a1608 ====

void .glue::GetKeys(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a161c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetKeys)();
  return;
}


// ==== MPCreateTask @ 100a1620 ====

void .glue::MPCreateTask(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1634. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MPCreateTask)();
  return;
}


// ==== HUnlock @ 100a1638 ====

void .glue::HUnlock(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a164c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HUnlock)();
  return;
}


// ==== HPurge @ 100a1650 ====

void .glue::HPurge(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1664. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HPurge)();
  return;
}


// ==== DisposeHandle @ 100a1668 ====

void .glue::DisposeHandle(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a167c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeHandle)();
  return;
}


// ==== cos @ 100a1680 ====

double .glue::cos(double __x)

{
  double dVar1;
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1694. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  dVar1 = (double)(**(code **).TVect::cos)();
  return dVar1;
}


// ==== sin @ 100a1698 ====

double .glue::sin(double __x)

{
  double dVar1;
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a16ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  dVar1 = (double)(**(code **).TVect::sin)();
  return dVar1;
}


// ==== sqrt @ 100a16b0 ====

double .glue::sqrt(double __x)

{
  double dVar1;
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a16c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  dVar1 = (double)(**(code **).TVect::sqrt)();
  return dVar1;
}


// ==== GetPort @ 100a16c8 ====

void .glue::GetPort(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a16dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPort)();
  return;
}


// ==== TextFont @ 100a16e0 ====

void .glue::TextFont(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a16f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TextFont)();
  return;
}


// ==== TextSize @ 100a16f8 ====

void .glue::TextSize(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a170c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TextSize)();
  return;
}


// ==== TextFace @ 100a1710 ====

void .glue::TextFace(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1724. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TextFace)();
  return;
}


// ==== SetPort @ 100a1728 ====

void .glue::SetPort(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a173c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetPort)();
  return;
}


// ==== DisposeWindow @ 100a1740 ====

void .glue::DisposeWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1754. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeWindow)();
  return;
}


// ==== GetMBarHeight @ 100a1758 ====

void .glue::GetMBarHeight(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a176c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetMBarHeight)();
  return;
}


// ==== GetNewCWindow @ 100a1770 ====

void .glue::GetNewCWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1784. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetNewCWindow)();
  return;
}


// ==== SetWRefCon @ 100a1788 ====

void .glue::SetWRefCon(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a179c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetWRefCon)();
  return;
}


// ==== SizeWindow @ 100a17a0 ====

void .glue::SizeWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a17b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SizeWindow)();
  return;
}


// ==== MoveWindow @ 100a17b8 ====

void .glue::MoveWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a17cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MoveWindow)();
  return;
}


// ==== SelectWindow @ 100a17d0 ====

void .glue::SelectWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a17e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SelectWindow)();
  return;
}


// ==== ShowWindow @ 100a17e8 ====

void .glue::ShowWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a17fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ShowWindow)();
  return;
}


// ==== GetWindowPort @ 100a1800 ====

void .glue::GetWindowPort(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1814. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetWindowPort)();
  return;
}


// ==== ResError @ 100a1818 ====

void .glue::ResError(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a182c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ResError)();
  return;
}


// ==== NewPalette @ 100a1830 ====

void .glue::NewPalette(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1844. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewPalette)();
  return;
}


// ==== SetEntryUsage @ 100a1848 ====

void .glue::SetEntryUsage(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a185c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetEntryUsage)();
  return;
}


// ==== NSetPalette @ 100a1860 ====

void .glue::NSetPalette(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1874. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NSetPalette)();
  return;
}


// ==== ActivatePalette @ 100a1878 ====

void .glue::ActivatePalette(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a188c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ActivatePalette)();
  return;
}


// ==== AnimatePalette @ 100a1890 ====

void .glue::AnimatePalette(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a18a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AnimatePalette)();
  return;
}


// ==== HLock @ 100a18a8 ====

void .glue::HLock(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a18bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HLock)();
  return;
}


// ==== EraseRect @ 100a18c0 ====

void .glue::EraseRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a18d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EraseRect)();
  return;
}


// ==== IsAntiAliasedTextEnabled @ 100a18d8 ====

void .glue::IsAntiAliasedTextEnabled(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a18ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::IsAntiAliasedTextEnabled)();
  return;
}


// ==== SetAntiAliasedTextEnabled @ 100a18f0 ====

void .glue::SetAntiAliasedTextEnabled(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1904. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetAntiAliasedTextEnabled)();
  return;
}


// ==== DrawString @ 100a1908 ====

void .glue::DrawString(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a191c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DrawString)();
  return;
}


// ==== MoveTo @ 100a1920 ====

void .glue::MoveTo(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1934. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MoveTo)();
  return;
}


// ==== GetWindowPortBounds @ 100a1938 ====

void .glue::GetWindowPortBounds(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a194c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetWindowPortBounds)();
  return;
}


// ==== FrameRect @ 100a1950 ====

void .glue::FrameRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1964. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FrameRect)();
  return;
}


// ==== GlobalToLocal @ 100a1968 ====

void .glue::GlobalToLocal(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a197c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GlobalToLocal)();
  return;
}


// ==== LocalToGlobal @ 100a1980 ====

void .glue::LocalToGlobal(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1994. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LocalToGlobal)();
  return;
}


// ==== InvalWindowRect @ 100a1998 ====

void .glue::InvalWindowRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a19ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::InvalWindowRect)();
  return;
}


// ==== NewRgn @ 100a19b0 ====

void .glue::NewRgn(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a19c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewRgn)();
  return;
}


// ==== GetPortVisibleRegion @ 100a19c8 ====

void .glue::GetPortVisibleRegion(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a19dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortVisibleRegion)();
  return;
}


// ==== EmptyRgn @ 100a19e0 ====

void .glue::EmptyRgn(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a19f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EmptyRgn)();
  return;
}


// ==== LineTo @ 100a19f8 ====

void .glue::LineTo(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LineTo)();
  return;
}


// ==== DetachResource @ 100a1a10 ====

void .glue::DetachResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DetachResource)();
  return;
}


// ==== GetCTSeed @ 100a1a28 ====

void .glue::GetCTSeed(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetCTSeed)();
  return;
}


// ==== PaintRect @ 100a1a40 ====

void .glue::PaintRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PaintRect)();
  return;
}


// ==== BeginUpdate @ 100a1a58 ====

void .glue::BeginUpdate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::BeginUpdate)();
  return;
}


// ==== EndUpdate @ 100a1a70 ====

void .glue::EndUpdate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EndUpdate)();
  return;
}


// ==== RGBForeColor @ 100a1a88 ====

void .glue::RGBForeColor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1a9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::RGBForeColor)();
  return;
}


// ==== RGBBackColor @ 100a1aa0 ====

void .glue::RGBBackColor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ab4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::RGBBackColor)();
  return;
}


// ==== GetForeColor @ 100a1ab8 ====

void .glue::GetForeColor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1acc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetForeColor)();
  return;
}


// ==== GetBackColor @ 100a1ad0 ====

void .glue::GetBackColor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ae4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetBackColor)();
  return;
}


// ==== GetPortTextMode @ 100a1ae8 ====

void .glue::GetPortTextMode(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1afc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortTextMode)();
  return;
}


// ==== GetPortTextSize @ 100a1b00 ====

void .glue::GetPortTextSize(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1b14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortTextSize)();
  return;
}


// ==== GetPortTextFont @ 100a1b18 ====

void .glue::GetPortTextFont(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1b2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortTextFont)();
  return;
}


// ==== GetPortTextFace @ 100a1b30 ====

void .glue::GetPortTextFace(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1b44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortTextFace)();
  return;
}


// ==== StringWidth @ 100a1b48 ====

void .glue::StringWidth(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1b5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::StringWidth)();
  return;
}


// ==== TextMode @ 100a1b60 ====

void .glue::TextMode(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1b74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TextMode)();
  return;
}


// ==== TETextBox @ 100a1b78 ====

void .glue::TETextBox(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1b8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TETextBox)();
  return;
}


// ==== HideWindow @ 100a1b90 ====

void .glue::HideWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ba4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HideWindow)();
  return;
}


// ==== num2dec @ 100a1ba8 ====

void .glue::num2dec(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1bbc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::num2dec)();
  return;
}


// ==== TickCount @ 100a1bc0 ====

void .glue::TickCount(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1bd4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TickCount)();
  return;
}


// ==== FreeMem @ 100a1bd8 ====

void .glue::FreeMem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1bec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FreeMem)();
  return;
}


// ==== GetResource @ 100a1bf0 ====

void .glue::GetResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetResource)();
  return;
}


// ==== GetCursor @ 100a1c08 ====

void .glue::GetCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c1c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetCursor)();
  return;
}


// ==== SetCursor @ 100a1c20 ====

void .glue::SetCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetCursor)();
  return;
}


// ==== GetDialogWindow @ 100a1c38 ====

void .glue::GetDialogWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDialogWindow)();
  return;
}


// ==== GetDialogPort @ 100a1c50 ====

void .glue::GetDialogPort(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDialogPort)();
  return;
}


// ==== UpdateDialog @ 100a1c68 ====

void .glue::UpdateDialog(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::UpdateDialog)();
  return;
}


// ==== GetDialogTextEditHandle @ 100a1c80 ====

void .glue::GetDialogTextEditHandle(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1c94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDialogTextEditHandle)();
  return;
}


// ==== GetDialogKeyboardFocusItem @ 100a1c98 ====

void .glue::GetDialogKeyboardFocusItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1cac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDialogKeyboardFocusItem)();
  return;
}


// ==== DialogCut @ 100a1cb0 ====

void .glue::DialogCut(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1cc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DialogCut)();
  return;
}


// ==== TEToScrap @ 100a1cc8 ====

void .glue::TEToScrap(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1cdc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TEToScrap)();
  return;
}


// ==== DialogCopy @ 100a1ce0 ====

void .glue::DialogCopy(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1cf4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DialogCopy)();
  return;
}


// ==== TEFromScrap @ 100a1cf8 ====

void .glue::TEFromScrap(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TEFromScrap)();
  return;
}


// ==== DialogPaste @ 100a1d10 ====

void .glue::DialogPaste(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DialogPaste)();
  return;
}


// ==== SelectDialogItemText @ 100a1d28 ====

void .glue::SelectDialogItemText(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SelectDialogItemText)();
  return;
}


// ==== GetDialogItem @ 100a1d40 ====

void .glue::GetDialogItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDialogItem)();
  return;
}


// ==== HiliteControl @ 100a1d58 ====

void .glue::HiliteControl(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HiliteControl)();
  return;
}


// ==== NewModalFilterUPP @ 100a1d70 ====

void .glue::NewModalFilterUPP(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewModalFilterUPP)();
  return;
}


// ==== GetNewDialog @ 100a1d88 ====

void .glue::GetNewDialog(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1d9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetNewDialog)();
  return;
}


// ==== SysBeep @ 100a1da0 ====

void .glue::SysBeep(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1db4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SysBeep)();
  return;
}


// ==== ModalDialog @ 100a1db8 ====

void .glue::ModalDialog(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1dcc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ModalDialog)();
  return;
}


// ==== DisposeDialog @ 100a1dd0 ====

void .glue::DisposeDialog(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1de4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeDialog)();
  return;
}


// ==== DisposeModalFilterUPP @ 100a1de8 ====

void .glue::DisposeModalFilterUPP(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1dfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeModalFilterUPP)();
  return;
}


// ==== PtInRect @ 100a1e00 ====

void .glue::PtInRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1e14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PtInRect)();
  return;
}


// ==== StillDown @ 100a1e18 ====

void .glue::StillDown(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1e2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::StillDown)();
  return;
}


// ==== GetIndString @ 100a1e30 ====

void .glue::GetIndString(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1e44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetIndString)();
  return;
}


// ==== OffsetRect @ 100a1e48 ====

void .glue::OffsetRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1e5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OffsetRect)();
  return;
}


// ==== GetPortBounds @ 100a1e60 ====

void .glue::GetPortBounds(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1e74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortBounds)();
  return;
}


// ==== Color2Index @ 100a1e78 ====

void .glue::Color2Index(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1e8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Color2Index)();
  return;
}


// ==== GetPortPixMap @ 100a1e90 ====

void .glue::GetPortPixMap(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ea4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortPixMap)();
  return;
}


// ==== SetRect @ 100a1ea8 ====

void .glue::SetRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ebc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetRect)();
  return;
}


// ==== SetPt @ 100a1ec0 ====

void .glue::SetPt(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ed4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetPt)();
  return;
}


// ==== GetGWorldPixMap @ 100a1ed8 ====

void .glue::GetGWorldPixMap(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1eec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetGWorldPixMap)();
  return;
}


// ==== UnlockPixels @ 100a1ef0 ====

void .glue::UnlockPixels(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::UnlockPixels)();
  return;
}


// ==== DisposeGWorld @ 100a1f08 ====

void .glue::DisposeGWorld(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f1c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeGWorld)();
  return;
}


// ==== GetPixBaseAddr @ 100a1f20 ====

void .glue::GetPixBaseAddr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPixBaseAddr)();
  return;
}


// ==== NewHandle @ 100a1f38 ====

void .glue::NewHandle(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewHandle)();
  return;
}


// ==== NewGWorldFromPtr @ 100a1f50 ====

void .glue::NewGWorldFromPtr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewGWorldFromPtr)();
  return;
}


// ==== GetGWorldDevice @ 100a1f68 ====

void .glue::GetGWorldDevice(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetGWorldDevice)();
  return;
}


// ==== GetPalette @ 100a1f80 ====

void .glue::GetPalette(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1f94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPalette)();
  return;
}


// ==== SetPalette @ 100a1f98 ====

void .glue::SetPalette(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1fac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetPalette)();
  return;
}


// ==== X2Fix @ 100a1fb0 ====

void .glue::X2Fix(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1fc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::X2Fix)();
  return;
}


// ==== EqualString @ 100a1fc8 ====

void .glue::EqualString(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1fdc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EqualString)();
  return;
}


// ==== SetCCursor @ 100a1fe0 ====

void .glue::SetCCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a1ff4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetCCursor)();
  return;
}


// ==== SetFPos @ 100a1ff8 ====

void .glue::SetFPos(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a200c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetFPos)();
  return;
}


// ==== FSRead @ 100a2010 ====

void .glue::FSRead(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2024. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSRead)();
  return;
}


// ==== RecoverHandle @ 100a2028 ====

void .glue::RecoverHandle(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a203c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::RecoverHandle)();
  return;
}


// ==== GetPtrSize @ 100a2040 ====

void .glue::GetPtrSize(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2054. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPtrSize)();
  return;
}


// ==== FSpOpenResFile @ 100a2058 ====

void .glue::FSpOpenResFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a206c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpOpenResFile)();
  return;
}


// ==== Count1Resources @ 100a2070 ====

void .glue::Count1Resources(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2084. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Count1Resources)();
  return;
}


// ==== Get1Resource @ 100a2088 ====

void .glue::Get1Resource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a209c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Get1Resource)();
  return;
}


// ==== DrawPicture @ 100a20a0 ====

void .glue::DrawPicture(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a20b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DrawPicture)();
  return;
}


// ==== SetHandleSize @ 100a20b8 ====

void .glue::SetHandleSize(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a20cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetHandleSize)();
  return;
}


// ==== MoveHHi @ 100a20d0 ====

void .glue::MoveHHi(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a20e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MoveHHi)();
  return;
}


// ==== CloseResFile @ 100a20e8 ====

void .glue::CloseResFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a20fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::CloseResFile)();
  return;
}


// ==== PtrToHand @ 100a2100 ====

void .glue::PtrToHand(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2114. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PtrToHand)();
  return;
}


// ==== HNoPurge @ 100a2118 ====

void .glue::HNoPurge(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a212c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HNoPurge)();
  return;
}


// ==== ReleaseResource @ 100a2130 ====

void .glue::ReleaseResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2144. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ReleaseResource)();
  return;
}


// ==== atan @ 100a2148 ====

double .glue::atan(double __x)

{
  double dVar1;
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a215c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  dVar1 = (double)(**(code **).TVect::atan)();
  return dVar1;
}


// ==== CloseOpenTransportInContext @ 100a2160 ====

void .glue::CloseOpenTransportInContext(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2174. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::CloseOpenTransportInContext)();
  return;
}


// ==== GetDialogItemText @ 100a2178 ====

void .glue::GetDialogItemText(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a218c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDialogItemText)();
  return;
}


// ==== SetControlValue @ 100a2190 ====

void .glue::SetControlValue(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a21a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetControlValue)();
  return;
}


// ==== SetDialogItemText @ 100a21a8 ====

void .glue::SetDialogItemText(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a21bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetDialogItemText)();
  return;
}


// ==== GetControlValue @ 100a21c0 ====

void .glue::GetControlValue(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a21d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetControlValue)();
  return;
}


// ==== GetDateTime @ 100a21d8 ====

void .glue::GetDateTime(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a21ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDateTime)();
  return;
}


// ==== SecondsToDate @ 100a21f0 ====

void .glue::SecondsToDate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2204. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SecondsToDate)();
  return;
}


// ==== UppercaseText @ 100a2208 ====

void .glue::UppercaseText(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a221c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::UppercaseText)();
  return;
}


// ==== DisposeOTNotifyUPP @ 100a2220 ====

void .glue::DisposeOTNotifyUPP(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2234. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeOTNotifyUPP)();
  return;
}


// ==== OTInstallNotifier @ 100a2238 ====

void .glue::OTInstallNotifier(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a224c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTInstallNotifier)();
  return;
}


// ==== OTGetEndpointState @ 100a2250 ====

void .glue::OTGetEndpointState(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2264. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTGetEndpointState)();
  return;
}


// ==== OTBind @ 100a2268 ====

void .glue::OTBind(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a227c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTBind)();
  return;
}


// ==== OTSetAsynchronous @ 100a2280 ====

void .glue::OTSetAsynchronous(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2294. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTSetAsynchronous)();
  return;
}


// ==== OTDontAckSends @ 100a2298 ====

void .glue::OTDontAckSends(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a22ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTDontAckSends)();
  return;
}


// ==== OTInetGetInterfaceInfo @ 100a22b0 ====

void .glue::OTInetGetInterfaceInfo(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a22c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTInetGetInterfaceInfo)();
  return;
}


// ==== OTInitInetAddress @ 100a22c8 ====

void .glue::OTInitInetAddress(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a22dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTInitInetAddress)();
  return;
}


// ==== OTCreateConfiguration @ 100a22e0 ====

void .glue::OTCreateConfiguration(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a22f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTCreateConfiguration)();
  return;
}


// ==== OTOpenEndpointInContext @ 100a22f8 ====

void .glue::OTOpenEndpointInContext(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a230c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTOpenEndpointInContext)();
  return;
}


// ==== OTGetEndpointInfo @ 100a2310 ====

void .glue::OTGetEndpointInfo(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2324. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTGetEndpointInfo)();
  return;
}


// ==== OTSetSynchronous @ 100a2328 ====

void .glue::OTSetSynchronous(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a233c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTSetSynchronous)();
  return;
}


// ==== OTInetStringToAddress @ 100a2340 ====

void .glue::OTInetStringToAddress(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2354. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTInetStringToAddress)();
  return;
}


// ==== OTRemoveNotifier @ 100a2358 ====

void .glue::OTRemoveNotifier(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a236c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTRemoveNotifier)();
  return;
}


// ==== OTUnbind @ 100a2370 ====

void .glue::OTUnbind(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2384. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTUnbind)();
  return;
}


// ==== OTCloseProvider @ 100a2388 ====

void .glue::OTCloseProvider(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a239c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTCloseProvider)();
  return;
}


// ==== OTSndUData @ 100a23a0 ====

void .glue::OTSndUData(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a23b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTSndUData)();
  return;
}


// ==== OTLook @ 100a23b8 ====

void .glue::OTLook(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a23cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTLook)();
  return;
}


// ==== OTRcvUDErr @ 100a23d0 ====

void .glue::OTRcvUDErr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a23e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTRcvUDErr)();
  return;
}


// ==== OTRcvUData @ 100a23e8 ====

void .glue::OTRcvUData(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a23fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTRcvUData)();
  return;
}


// ==== NewOTNotifyUPP @ 100a2400 ====

void .glue::NewOTNotifyUPP(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2414. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewOTNotifyUPP)();
  return;
}


// ==== FindDialogItem @ 100a2418 ====

void .glue::FindDialogItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a242c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FindDialogItem)();
  return;
}


// ==== LUpdate @ 100a2430 ====

void .glue::LUpdate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2444. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LUpdate)();
  return;
}


// ==== LActivate @ 100a2448 ====

void .glue::LActivate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a245c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LActivate)();
  return;
}


// ==== LGetSelect @ 100a2460 ====

void .glue::LGetSelect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2474. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LGetSelect)();
  return;
}


// ==== InsetRect @ 100a2478 ====

void .glue::InsetRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a248c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::InsetRect)();
  return;
}


// ==== SetDialogItem @ 100a2490 ====

void .glue::SetDialogItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a24a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetDialogItem)();
  return;
}


// ==== LNew @ 100a24a8 ====

void .glue::LNew(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a24bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LNew)();
  return;
}


// ==== LAddRow @ 100a24c0 ====

void .glue::LAddRow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a24d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LAddRow)();
  return;
}


// ==== Get1IndResource @ 100a24d8 ====

void .glue::Get1IndResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a24ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Get1IndResource)();
  return;
}


// ==== LSetCell @ 100a24f0 ====

void .glue::LSetCell(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2504. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LSetCell)();
  return;
}


// ==== GetResInfo @ 100a2508 ====

void .glue::GetResInfo(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a251c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetResInfo)();
  return;
}


// ==== LSearch @ 100a2520 ====

void .glue::LSearch(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2534. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LSearch)();
  return;
}


// ==== LSetSelect @ 100a2538 ====

void .glue::LSetSelect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a254c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LSetSelect)();
  return;
}


// ==== LAutoScroll @ 100a2550 ====

void .glue::LAutoScroll(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2564. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LAutoScroll)();
  return;
}


// ==== LSetDrawingMode @ 100a2568 ====

void .glue::LSetDrawingMode(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a257c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LSetDrawingMode)();
  return;
}


// ==== OTInetHostToString @ 100a2580 ====

void .glue::OTInetHostToString(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2594. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTInetHostToString)();
  return;
}


// ==== OTInetAddressToName @ 100a2598 ====

void .glue::OTInetAddressToName(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a25ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTInetAddressToName)();
  return;
}


// ==== HideDialogItem @ 100a25b0 ====

void .glue::HideDialogItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a25c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HideDialogItem)();
  return;
}


// ==== LDispose @ 100a25c8 ====

void .glue::LDispose(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a25dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LDispose)();
  return;
}


// ==== LGetCell @ 100a25e0 ====

void .glue::LGetCell(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a25f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LGetCell)();
  return;
}


// ==== CautionAlert @ 100a25f8 ====

void .glue::CautionAlert(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a260c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::CautionAlert)();
  return;
}


// ==== Get1NamedResource @ 100a2610 ====

void .glue::Get1NamedResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2624. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Get1NamedResource)();
  return;
}


// ==== RemoveResource @ 100a2628 ====

void .glue::RemoveResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a263c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::RemoveResource)();
  return;
}


// ==== LDelRow @ 100a2640 ====

void .glue::LDelRow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2654. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LDelRow)();
  return;
}


// ==== Unique1ID @ 100a2658 ====

void .glue::Unique1ID(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a266c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Unique1ID)();
  return;
}


// ==== AddResource @ 100a2670 ====

void .glue::AddResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2684. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AddResource)();
  return;
}


// ==== WriteResource @ 100a2688 ====

void .glue::WriteResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a269c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::WriteResource)();
  return;
}


// ==== ShowDialogItem @ 100a26a0 ====

void .glue::ShowDialogItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a26b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ShowDialogItem)();
  return;
}


// ==== LClick @ 100a26b8 ====

void .glue::LClick(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a26cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LClick)();
  return;
}


// ==== InitOpenTransportInContext @ 100a26d0 ====

void .glue::InitOpenTransportInContext(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a26e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::InitOpenTransportInContext)();
  return;
}


// ==== OTOpenInternetServicesInContext @ 100a26e8 ====

void .glue::OTOpenInternetServicesInContext(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a26fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OTOpenInternetServicesInContext)();
  return;
}


// ==== IsDialogEvent @ 100a2700 ====

void .glue::IsDialogEvent(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2714. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::IsDialogEvent)();
  return;
}


// ==== DialogSelect @ 100a2718 ====

void .glue::DialogSelect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a272c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DialogSelect)();
  return;
}


// ==== AECreateDesc @ 100a2730 ====

void .glue::AECreateDesc(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2744. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AECreateDesc)();
  return;
}


// ==== AECreateAppleEvent @ 100a2748 ====

void .glue::AECreateAppleEvent(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a275c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AECreateAppleEvent)();
  return;
}


// ==== AESend @ 100a2760 ====

void .glue::AESend(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2774. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AESend)();
  return;
}


// ==== AEDisposeDesc @ 100a2778 ====

void .glue::AEDisposeDesc(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a278c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AEDisposeDesc)();
  return;
}


// ==== GetMouse @ 100a2790 ====

void .glue::GetMouse(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a27a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetMouse)();
  return;
}


// ==== NewAlias @ 100a27a8 ====

void .glue::NewAlias(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a27bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewAlias)();
  return;
}


// ==== FSpCreateResFile @ 100a27c0 ====

void .glue::FSpCreateResFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a27d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpCreateResFile)();
  return;
}


// ==== FSpCreate @ 100a27d8 ====

void .glue::FSpCreate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a27ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpCreate)();
  return;
}


// ==== FSpOpenDF @ 100a27f0 ====

void .glue::FSpOpenDF(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2804. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpOpenDF)();
  return;
}


// ==== FSClose @ 100a2808 ====

void .glue::FSClose(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a281c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSClose)();
  return;
}


// ==== FlushVol @ 100a2820 ====

void .glue::FlushVol(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2834. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FlushVol)();
  return;
}


// ==== GetEOF @ 100a2838 ====

void .glue::GetEOF(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a284c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetEOF)();
  return;
}


// ==== FSWrite @ 100a2850 ====

void .glue::FSWrite(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2864. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSWrite)();
  return;
}


// ==== SetEOF @ 100a2868 ====

void .glue::SetEOF(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a287c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetEOF)();
  return;
}


// ==== GetHandleSize @ 100a2880 ====

void .glue::GetHandleSize(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2894. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetHandleSize)();
  return;
}


// ==== ChangedResource @ 100a2898 ====

void .glue::ChangedResource(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a28ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ChangedResource)();
  return;
}


// ==== FindFolder @ 100a28b0 ====

void .glue::FindFolder(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a28c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FindFolder)();
  return;
}


// ==== FSMakeFSSpec @ 100a28c8 ====

void .glue::FSMakeFSSpec(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a28dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSMakeFSSpec)();
  return;
}


// ==== GetDeviceList @ 100a28e0 ====

void .glue::GetDeviceList(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a28f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDeviceList)();
  return;
}


// ==== GetNextDevice @ 100a28f8 ====

void .glue::GetNextDevice(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a290c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetNextDevice)();
  return;
}


// ==== TestDeviceAttribute @ 100a2910 ====

void .glue::TestDeviceAttribute(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2924. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TestDeviceAttribute)();
  return;
}


// ==== HasDepth @ 100a2928 ====

void .glue::HasDepth(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a293c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HasDepth)();
  return;
}


// ==== UseResFile @ 100a2940 ====

void .glue::UseResFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2954. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::UseResFile)();
  return;
}


// ==== UpdateResFile @ 100a2958 ====

void .glue::UpdateResFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a296c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::UpdateResFile)();
  return;
}


// ==== UniqueID @ 100a2970 ====

void .glue::UniqueID(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2984. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::UniqueID)();
  return;
}


// ==== GetControlHilite @ 100a2988 ====

void .glue::GetControlHilite(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a299c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetControlHilite)();
  return;
}


// ==== HiliteWindow @ 100a29a0 ====

void .glue::HiliteWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a29b4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HiliteWindow)();
  return;
}


// ==== PenNormal @ 100a29b8 ====

void .glue::PenNormal(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a29cc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PenNormal)();
  return;
}


// ==== PenSize @ 100a29d0 ====

void .glue::PenSize(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a29e4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PenSize)();
  return;
}


// ==== FrameRoundRect @ 100a29e8 ====

void .glue::FrameRoundRect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a29fc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FrameRoundRect)();
  return;
}


// ==== GetWRefCon @ 100a2a00 ====

void .glue::GetWRefCon(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2a14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetWRefCon)();
  return;
}


// ==== GetIndPattern @ 100a2a18 ====

void .glue::GetIndPattern(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2a2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetIndPattern)();
  return;
}


// ==== PenPat @ 100a2a30 ====

void .glue::PenPat(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2a44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PenPat)();
  return;
}


// ==== Line @ 100a2a48 ====

void .glue::Line(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2a5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Line)();
  return;
}


// ==== Move @ 100a2a60 ====

void .glue::Move(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2a74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Move)();
  return;
}


// ==== ForeColor @ 100a2a78 ====

void .glue::ForeColor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2a8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ForeColor)();
  return;
}


// ==== GetDblTime @ 100a2a90 ====

void .glue::GetDblTime(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2aa4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetDblTime)();
  return;
}


// ==== GetNextEvent @ 100a2aa8 ====

void .glue::GetNextEvent(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2abc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetNextEvent)();
  return;
}


// ==== DisposeCCursor @ 100a2ac0 ====

void .glue::DisposeCCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2ad4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeCCursor)();
  return;
}


// ==== GetCCursor @ 100a2ad8 ====

void .glue::GetCCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2aec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetCCursor)();
  return;
}


// ==== ShieldCursor @ 100a2af0 ====

void .glue::ShieldCursor(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ShieldCursor)();
  return;
}


// ==== Debugger @ 100a2b08 ====

void .glue::Debugger(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b1c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Debugger)();
  return;
}


// ==== GetWindowFromPort @ 100a2b20 ====

void .glue::GetWindowFromPort(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetWindowFromPort)();
  return;
}


// ==== GetCTable @ 100a2b38 ====

void .glue::GetCTable(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetCTable)();
  return;
}


// ==== MaxBlock @ 100a2b50 ====

void .glue::MaxBlock(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MaxBlock)();
  return;
}


// ==== FSpDelete @ 100a2b68 ====

void .glue::FSpDelete(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpDelete)();
  return;
}


// ==== FSpGetFInfo @ 100a2b80 ====

void .glue::FSpGetFInfo(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2b94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpGetFInfo)();
  return;
}


// ==== OpenCPicture @ 100a2b98 ====

void .glue::OpenCPicture(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2bac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OpenCPicture)();
  return;
}


// ==== GetPortBitMapForCopyBits @ 100a2bb0 ====

void .glue::GetPortBitMapForCopyBits(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2bc4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPortBitMapForCopyBits)();
  return;
}


// ==== CopyBits @ 100a2bc8 ====

void .glue::CopyBits(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2bdc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::CopyBits)();
  return;
}


// ==== ClosePicture @ 100a2be0 ====

void .glue::ClosePicture(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2bf4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ClosePicture)();
  return;
}


// ==== GetQDGlobalsScreenBits @ 100a2bf8 ====

void .glue::GetQDGlobalsScreenBits(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetQDGlobalsScreenBits)();
  return;
}


// ==== GetString @ 100a2c10 ====

void .glue::GetString(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetString)();
  return;
}


// ==== HGetState @ 100a2c28 ====

void .glue::HGetState(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HGetState)();
  return;
}


// ==== HSetState @ 100a2c40 ====

void .glue::HSetState(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HSetState)();
  return;
}


// ==== GetQDGlobalsRandomSeed @ 100a2c58 ====

void .glue::GetQDGlobalsRandomSeed(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetQDGlobalsRandomSeed)();
  return;
}


// ==== SetQDGlobalsRandomSeed @ 100a2c70 ====

void .glue::SetQDGlobalsRandomSeed(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetQDGlobalsRandomSeed)();
  return;
}


// ==== Random @ 100a2c88 ====

void .glue::Random(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2c9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Random)();
  return;
}


// ==== HGetVol @ 100a2ca0 ====

void .glue::HGetVol(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2cb4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HGetVol)();
  return;
}


// ==== ResolveAliasFile @ 100a2cb8 ====

void .glue::ResolveAliasFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2ccc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::ResolveAliasFile)();
  return;
}


// ==== PBGetCatInfoSync @ 100a2cd0 ====

void .glue::PBGetCatInfoSync(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2ce4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PBGetCatInfoSync)();
  return;
}


// ==== GetCurrentProcess @ 100a2ce8 ====

void .glue::GetCurrentProcess(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2cfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetCurrentProcess)();
  return;
}


// ==== GetProcessInformation @ 100a2d00 ====

void .glue::GetProcessInformation(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2d14. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetProcessInformation)();
  return;
}


// ==== FSpDirCreate @ 100a2d18 ====

void .glue::FSpDirCreate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2d2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FSpDirCreate)();
  return;
}


// ==== BlockMoveData @ 100a2d30 ====

void .glue::BlockMoveData(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2d44. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::BlockMoveData)();
  return;
}


// ==== GetNextProcess @ 100a2d48 ====

void .glue::GetNextProcess(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2d5c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetNextProcess)();
  return;
}


// ==== GetPicture @ 100a2d60 ====

void .glue::GetPicture(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2d74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetPicture)();
  return;
}


// ==== SndDisposeChannel @ 100a2d78 ====

void .glue::SndDisposeChannel(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2d8c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SndDisposeChannel)();
  return;
}


// ==== SndNewChannel @ 100a2d90 ====

void .glue::SndNewChannel(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2da4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SndNewChannel)();
  return;
}


// ==== SndDoImmediate @ 100a2da8 ====

void .glue::SndDoImmediate(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2dbc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SndDoImmediate)();
  return;
}


// ==== SndPlay @ 100a2dc0 ====

void .glue::SndPlay(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2dd4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SndPlay)();
  return;
}


// ==== StringToNum @ 100a2dd8 ====

void .glue::StringToNum(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2dec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::StringToNum)();
  return;
}


// ==== NewHandleClear @ 100a2df0 ====

void .glue::NewHandleClear(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e04. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewHandleClear)();
  return;
}


// ==== Button @ 100a2e08 ====

void .glue::Button(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e1c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Button)();
  return;
}


// ==== Fix2X @ 100a2e20 ====

void .glue::Fix2X(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e34. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::Fix2X)();
  return;
}


// ==== FlushEvents @ 100a2e38 ====

void .glue::FlushEvents(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FlushEvents)();
  return;
}


// ==== GetMovieDuration @ 100a2e50 ====

void .glue::GetMovieDuration(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e64. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetMovieDuration)();
  return;
}


// ==== LoadMovieIntoRam @ 100a2e68 ====

void .glue::LoadMovieIntoRam(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e7c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::LoadMovieIntoRam)();
  return;
}


// ==== DisposeMovie @ 100a2e80 ====

void .glue::DisposeMovie(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2e94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisposeMovie)();
  return;
}


// ==== CloseMovieFile @ 100a2e98 ====

void .glue::CloseMovieFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2eac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::CloseMovieFile)();
  return;
}


// ==== MoviesTask @ 100a2eb0 ====

void .glue::MoviesTask(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2ec4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MoviesTask)();
  return;
}


// ==== IsMovieDone @ 100a2ec8 ====

void .glue::IsMovieDone(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2edc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::IsMovieDone)();
  return;
}


// ==== GoToBeginningOfMovie @ 100a2ee0 ====

void .glue::GoToBeginningOfMovie(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2ef4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GoToBeginningOfMovie)();
  return;
}


// ==== StartMovie @ 100a2ef8 ====

void .glue::StartMovie(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::StartMovie)();
  return;
}


// ==== TempFreeMem @ 100a2f10 ====

void .glue::TempFreeMem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f24. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TempFreeMem)();
  return;
}


// ==== EnterMovies @ 100a2f28 ====

void .glue::EnterMovies(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f3c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EnterMovies)();
  return;
}


// ==== OpenMovieFile @ 100a2f40 ====

void .glue::OpenMovieFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f54. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::OpenMovieFile)();
  return;
}


// ==== NewMovieFromFile @ 100a2f58 ====

void .glue::NewMovieFromFile(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::NewMovieFromFile)();
  return;
}


// ==== GetMovieBox @ 100a2f70 ====

void .glue::GetMovieBox(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f84. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetMovieBox)();
  return;
}


// ==== SetMovieBox @ 100a2f88 ====

void .glue::SetMovieBox(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2f9c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetMovieBox)();
  return;
}


// ==== SetMovieGWorld @ 100a2fa0 ====

void .glue::SetMovieGWorld(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2fb4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetMovieGWorld)();
  return;
}


// ==== PrerollMovie @ 100a2fb8 ====

void .glue::PrerollMovie(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2fcc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PrerollMovie)();
  return;
}


// ==== SetMovieActive @ 100a2fd0 ====

void .glue::SetMovieActive(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2fe4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetMovieActive)();
  return;
}


// ==== AEPutParamPtr @ 100a2fe8 ====

void .glue::AEPutParamPtr(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a2ffc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AEPutParamPtr)();
  return;
}


// ==== PBHGetVInfoSync @ 100a3000 ====

void .glue::PBHGetVInfoSync(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3014. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PBHGetVInfoSync)();
  return;
}


// ==== PurgeMem @ 100a3018 ====

void .glue::PurgeMem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a302c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::PurgeMem)();
  return;
}


// ==== CompactMem @ 100a3030 ====

void .glue::CompactMem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3044. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::CompactMem)();
  return;
}


// ==== EqualPt @ 100a3048 ====

void .glue::EqualPt(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a305c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EqualPt)();
  return;
}


// ==== DrawMenuBar @ 100a3060 ====

void .glue::DrawMenuBar(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3074. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DrawMenuBar)();
  return;
}


// ==== GetMenu @ 100a3078 ====

void .glue::GetMenu(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a308c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetMenu)();
  return;
}


// ==== InsertMenu @ 100a3090 ====

void .glue::InsertMenu(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a30a4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::InsertMenu)();
  return;
}


// ==== AppendResMenu @ 100a30a8 ====

void .glue::AppendResMenu(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a30bc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::AppendResMenu)();
  return;
}


// ==== SetItemMark @ 100a30c0 ====

void .glue::SetItemMark(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a30d4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::SetItemMark)();
  return;
}


// ==== EnableMenuItem @ 100a30d8 ====

void .glue::EnableMenuItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a30ec. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EnableMenuItem)();
  return;
}


// ==== DisableMenuItem @ 100a30f0 ====

void .glue::DisableMenuItem(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3104. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DisableMenuItem)();
  return;
}


// ==== EventAvail @ 100a3108 ====

void .glue::EventAvail(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a311c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::EventAvail)();
  return;
}


// ==== FindWindow @ 100a3120 ====

void .glue::FindWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3134. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FindWindow)();
  return;
}


// ==== FrontWindow @ 100a3138 ====

void .glue::FrontWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a314c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::FrontWindow)();
  return;
}


// ==== GetWindowKind @ 100a3150 ====

void .glue::GetWindowKind(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3164. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetWindowKind)();
  return;
}


// ==== MenuSelect @ 100a3168 ====

void .glue::MenuSelect(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a317c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MenuSelect)();
  return;
}


// ==== GetItemMark @ 100a3180 ====

void .glue::GetItemMark(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3194. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::GetItemMark)();
  return;
}


// ==== HiliteMenu @ 100a3198 ====

void .glue::HiliteMenu(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a31ac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::HiliteMenu)();
  return;
}


// ==== DragWindow @ 100a31b0 ====

void .glue::DragWindow(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a31c4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::DragWindow)();
  return;
}


// ==== TrackGoAway @ 100a31c8 ====

void .glue::TrackGoAway(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a31dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::TrackGoAway)();
  return;
}


// ==== MenuKey @ 100a31e0 ====

void .glue::MenuKey(void)

{
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a31f4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **).TVect::MenuKey)();
  return;
}
