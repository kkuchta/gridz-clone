// ==== .__ct__9MacWindowFv @ 1004a150 ====

undefined4 * .debug::___ct__9MacWindowFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__6WindowFv();
  *param_1 = ppuVar1 + -0x18a;
  *(undefined2 *)(param_1 + 1) = 0x6d;
  *(undefined4 *)((int)param_1 + 0x1e) = 0;
  *(undefined4 *)((int)param_1 + 0x22) = 0;
  *(undefined1 *)((int)param_1 + 0x26) = 0;
  return param_1;
}


// ==== .__dt__9MacWindowFv @ 1004a1d0 ====

undefined4 * .debug::___dt__9MacWindowFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1da8;
    if (*(int *)((int)param_1 + 0x1e) != 0) {
      .glue::DisposeWindow();
      *(undefined4 *)((int)param_1 + 0x1e) = 0;
    }
    ___dt__6WindowFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .DrawString__9MacWindowFPcP4RectssUc @ 1004a280 ====

void .debug::_DrawString__9MacWindowFPcP4RectssUc
               (int param_1,undefined8 param_2,int param_3,undefined8 param_4,undefined8 param_5,
               undefined1 param_6)

{
  int local_4c;
  
  _c2pstr(param_2);
  .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
  .glue::SetPort();
  .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  .glue::EraseRect(param_3);
  .glue::MoveTo(*(short *)(param_3 + 2) + 4,*(short *)(param_3 + 4) + -2);
  FUN_100a3200(param_1,param_4,param_5,param_6);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(param_1,param_2);
  _p2cstr(param_2);
  return;
}


// ==== .DrawNumberAsString__9MacWindowFUlP4Rect @ 1004a3a0 ====

void .debug::_DrawNumberAsString__9MacWindowFUlP4Rect(int param_1,undefined8 param_2,int param_3)

{
  int local_13c;
  undefined1 auStack_110 [272];
  
  .glue::NumToString(param_2,auStack_110);
  .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
  .glue::SetPort();
  .glue::SetGDevice(*(undefined4 *)(local_13c + 0x6738));
  .glue::EraseRect(param_3);
  FUN_100a3200(param_1,*(short *)(param_3 + 2) + 4,*(short *)(param_3 + 4) + -2);
  FUN_100a3200(param_1,4,9,0);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  FUN_100a3200(param_1,auStack_110);
  return;
}


// ==== .SaveFontInfo__9MacWindowFv @ 1004a4c0 ====

void .debug::_SaveFontInfo__9MacWindowFv(int param_1)

{
  undefined2 uVar1;
  undefined1 uVar2;
  
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::GetWindowPort();
    uVar1 = .glue::GetPortTextMode();
    *(undefined2 *)(param_1 + 0x2c) = uVar1;
    .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
    uVar1 = .glue::GetPortTextSize();
    *(undefined2 *)(param_1 + 0x2e) = uVar1;
    .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
    uVar1 = .glue::GetPortTextFont();
    *(undefined2 *)(param_1 + 0x28) = uVar1;
    .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
    uVar2 = .glue::GetPortTextFace();
    *(undefined1 *)(param_1 + 0x2a) = uVar2;
  }
  return;
}


// ==== .RestoreFontInfo__9MacWindowFv @ 1004a580 ====

void .debug::_RestoreFontInfo__9MacWindowFv(int param_1)

{
  int local_3c;
  
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::GetWindowPort();
    .glue::SetPort();
    .glue::SetGDevice(*(undefined4 *)(local_3c + 0x6738));
                    /* VCALL slot 0x98: BuildItemsFromList | FixPickupTypes | TextMode */
    FUN_100a3200(param_1,*(undefined2 *)(param_1 + 0x2c));
    .glue::TextSize(*(undefined2 *)(param_1 + 0x2e));
    .glue::TextFont(*(undefined2 *)(param_1 + 0x28));
    .glue::TextFace(*(undefined1 *)(param_1 + 0x2a));
  }
  return;
}


// ==== .GetBounds__9MacWindowFP4Rect @ 1004a640 ====

void .debug::_GetBounds__9MacWindowFP4Rect(int param_1)

{
  if (*(int *)(param_1 + 0x1e) == 0) {
    _ErrorTerminate(0,&DAT_100b1e60);
  }
  else {
    .glue::GetWindowPortBounds();
  }
  return;
}


// ==== .Invalidate__9MacWindowFv @ 1004a6c0 ====

void .debug::_Invalidate__9MacWindowFv(int param_1)

{
  int local_4c;
  undefined1 auStack_20 [32];
  
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::GetWindowPortBounds(*(int *)(param_1 + 0x1e),auStack_20);
    .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
    .glue::SetPort();
    .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
    .glue::InvalWindowRect(*(undefined4 *)(param_1 + 0x1e),auStack_20);
  }
  return;
}


// ==== .IWindow__9MacWindowFv @ 1004a760 ====

void .debug::_IWindow__9MacWindowFv(int param_1)

{
  short sVar1;
  short sVar2;
  short sVar3;
  char cVar7;
  longlong lVar4;
  undefined4 uVar5;
  undefined2 uVar6;
  longlong lVar8;
  int local_4c;
  
  _IWindow__6WindowFv();
  sVar3 = sRam100b8b06;
  sVar2 = sRam100b8b04;
  sVar1 = DAT_100b8b02;
  lVar8 = (longlong)DAT_100b8b00;
  cVar7 = _UsingMenuDevice();
  if (cVar7 != '\0') {
    lVar4 = .glue::GetMBarHeight();
    lVar8 = lVar8 + lVar4;
  }
  uVar5 = .glue::GetNewCWindow(1000,0,0xffffffffffffffff);
  *(undefined4 *)(param_1 + 0x1e) = uVar5;
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
  FUN_100a3200(param_1);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(param_1);
  if (*(int *)(param_1 + 0x1e) == 0) {
    uVar6 = .glue::ResError();
    _ErrorTerminate(uVar6,local_4c + -0x543);
  }
  else {
    .glue::SetWRefCon(*(int *)(param_1 + 0x1e),param_1);
    .glue::SizeWindow(*(undefined4 *)(param_1 + 0x1e),sVar3 - sVar1,sVar2 - (short)lVar8,1);
    .glue::MoveWindow(*(undefined4 *)(param_1 + 0x1e),sVar1,lVar8,0);
    .glue::SelectWindow(*(undefined4 *)(param_1 + 0x1e));
    .glue::ShowWindow(*(undefined4 *)(param_1 + 0x1e));
    .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
    .glue::SetPort();
    .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
  }
  return;
}


// ==== .EraseWindow__9MacWindowFv @ 1004a8e0 ====

void .debug::_EraseWindow__9MacWindowFv(int param_1)

{
  int local_4c;
  undefined1 auStack_20 [32];
  
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::GetWindowPort();
    .glue::SetPort();
    .glue::SetGDevice(*(undefined4 *)(local_4c + 0x6738));
    .glue::GetWindowPortBounds(*(undefined4 *)(param_1 + 0x1e),auStack_20);
    .glue::EraseRect(auStack_20);
  }
  return;
}


// ==== .UpdatePalette__9MacWindowFv @ 1004a980 ====

void .debug::_UpdatePalette__9MacWindowFv(int param_1)

{
  if (((*(char *)(param_1 + 0x26) != '\0') && (*(int *)(param_1 + 0x1e) != 0)) &&
     (*(int *)(param_1 + 0x22) != 0)) {
    .glue::AnimatePalette(*(int *)(param_1 + 0x1e),*(int *)(param_1 + 0x22),1,1,0xfe);
    *(undefined1 *)(param_1 + 0x26) = 0;
  }
  return;
}


// ==== .MakeColorTable__9MacWindowFv @ 1004aa20 ====

void .debug::_MakeColorTable__9MacWindowFv(int param_1)

{
  if (*(int *)(param_1 + 0x22) != 0) {
    .glue::DisposeHandle();
    *(undefined4 *)(param_1 + 0x22) = 0;
  }
  return;
}


// ==== .AttachColorTable__9MacWindowFv @ 1004aaa0 ====

void .debug::_AttachColorTable__9MacWindowFv(int param_1)

{
  longlong lVar1;
  undefined4 local_20 [8];
  
  if ((*(int *)(param_1 + 0x1e) != 0) && (*(int *)(param_1 + 0x22) != 0)) {
    .glue::GetPort(local_20);
    .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
    .glue::SetPort();
    lVar1 = .glue::NewPalette(0x100,*(undefined4 *)(param_1 + 0x22),0xc,0);
    if (lVar1 != 0) {
      .glue::SetEntryUsage(lVar1,0,10,0);
      .glue::SetEntryUsage(lVar1,0xff,10,0);
      .glue::NSetPalette(*(undefined4 *)(param_1 + 0x1e),lVar1,0xffffffffffffe000);
      .glue::ActivatePalette(*(undefined4 *)(param_1 + 0x1e));
    }
    .glue::SetPort(local_20[0]);
  }
  return;
}


// ==== .CycleAllColors__9MacWindowFv @ 1004abc0 ====

void .debug::_CycleAllColors__9MacWindowFv(int param_1)

{
  undefined2 uVar1;
  undefined2 uVar2;
  int iVar3;
  undefined4 uVar4;
  undefined2 *puVar5;
  int iVar6;
  short sVar7;
  int iVar8;
  
  iVar3 = **(int **)(param_1 + 0x22);
  uVar4 = *(undefined4 *)(iVar3 + 0x12);
  uVar2 = *(undefined2 *)(iVar3 + 0x16);
  iVar6 = iVar3 + 0x10;
  uVar1 = *(undefined2 *)(iVar3 + 0x10);
  iVar8 = iVar6;
  for (sVar7 = 1; sVar7 < 0xf6; sVar7 = sVar7 + 8) {
    *(undefined2 *)(iVar8 + 2) = *(undefined2 *)(iVar6 + 10);
    *(undefined2 *)(iVar8 + 4) = *(undefined2 *)(iVar6 + 0xc);
    *(undefined2 *)(iVar8 + 6) = *(undefined2 *)(iVar6 + 0xe);
    *(undefined2 *)(iVar8 + 10) = *(undefined2 *)(iVar6 + 0x12);
    *(undefined2 *)(iVar8 + 0xc) = *(undefined2 *)(iVar6 + 0x14);
    *(undefined2 *)(iVar8 + 0xe) = *(undefined2 *)(iVar6 + 0x16);
    *(undefined2 *)(iVar8 + 0x12) = *(undefined2 *)(iVar6 + 0x1a);
    *(undefined2 *)(iVar8 + 0x14) = *(undefined2 *)(iVar6 + 0x1c);
    *(undefined2 *)(iVar8 + 0x16) = *(undefined2 *)(iVar6 + 0x1e);
    *(undefined2 *)(iVar8 + 0x1a) = *(undefined2 *)(iVar6 + 0x22);
    *(undefined2 *)(iVar8 + 0x1c) = *(undefined2 *)(iVar6 + 0x24);
    *(undefined2 *)(iVar8 + 0x1e) = *(undefined2 *)(iVar6 + 0x26);
    *(undefined2 *)(iVar8 + 0x22) = *(undefined2 *)(iVar6 + 0x2a);
    *(undefined2 *)(iVar8 + 0x24) = *(undefined2 *)(iVar6 + 0x2c);
    *(undefined2 *)(iVar8 + 0x26) = *(undefined2 *)(iVar6 + 0x2e);
    *(undefined2 *)(iVar8 + 0x2a) = *(undefined2 *)(iVar6 + 0x32);
    *(undefined2 *)(iVar8 + 0x2c) = *(undefined2 *)(iVar6 + 0x34);
    *(undefined2 *)(iVar8 + 0x2e) = *(undefined2 *)(iVar6 + 0x36);
    *(undefined2 *)(iVar8 + 0x32) = *(undefined2 *)(iVar6 + 0x3a);
    *(undefined2 *)(iVar8 + 0x34) = *(undefined2 *)(iVar6 + 0x3c);
    *(undefined2 *)(iVar8 + 0x36) = *(undefined2 *)(iVar6 + 0x3e);
    *(undefined2 *)(iVar8 + 0x3a) = *(undefined2 *)(iVar6 + 0x42);
    *(undefined2 *)(iVar8 + 0x3c) = *(undefined2 *)(iVar6 + 0x44);
    puVar5 = (undefined2 *)(iVar6 + 0x46);
    iVar6 = iVar6 + 0x40;
    *(undefined2 *)(iVar8 + 0x3e) = *puVar5;
    iVar8 = iVar8 + 0x40;
  }
  iVar8 = iVar3 + 8 + sVar7 * 8;
  *(undefined2 *)(iVar8 + 2) = *(undefined2 *)(iVar8 + 10);
  *(undefined2 *)(iVar8 + 4) = *(undefined2 *)(iVar8 + 0xc);
  *(undefined2 *)(iVar8 + 6) = *(undefined2 *)(iVar8 + 0xe);
  *(undefined2 *)(iVar8 + 10) = *(undefined2 *)(iVar8 + 0x12);
  *(undefined2 *)(iVar8 + 0xc) = *(undefined2 *)(iVar8 + 0x14);
  *(undefined2 *)(iVar8 + 0xe) = *(undefined2 *)(iVar8 + 0x16);
  *(undefined2 *)(iVar8 + 0x12) = *(undefined2 *)(iVar8 + 0x1a);
  *(undefined2 *)(iVar8 + 0x14) = *(undefined2 *)(iVar8 + 0x1c);
  *(undefined2 *)(iVar8 + 0x16) = *(undefined2 *)(iVar8 + 0x1e);
  *(undefined2 *)(iVar8 + 0x1a) = *(undefined2 *)(iVar8 + 0x22);
  *(undefined2 *)(iVar8 + 0x1c) = *(undefined2 *)(iVar8 + 0x24);
  *(undefined2 *)(iVar8 + 0x1e) = *(undefined2 *)(iVar8 + 0x26);
  *(undefined2 *)(iVar8 + 0x22) = *(undefined2 *)(iVar8 + 0x2a);
  *(undefined2 *)(iVar8 + 0x24) = *(undefined2 *)(iVar8 + 0x2c);
  *(undefined2 *)(iVar8 + 0x26) = *(undefined2 *)(iVar8 + 0x2e);
  *(undefined2 *)(iVar3 + 0x7f8) = uVar1;
  *(undefined4 *)(iVar3 + 0x7fa) = uVar4;
  *(undefined2 *)(iVar3 + 0x7fe) = uVar2;
  .glue::AnimatePalette(*(undefined4 *)(param_1 + 0x1e),*(undefined4 *)(param_1 + 0x22),1,1,0xfe);
  return;
}


// ==== .LoadColorTable__9MacWindowFv @ 1004add0 ====

void .debug::_LoadColorTable__9MacWindowFv(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x22) != 0) {
    .glue::DisposeHandle();
    *(undefined4 *)(param_1 + 0x22) = 0;
  }
  if (*(int *)(param_1 + 0x22) != 0) {
    .glue::DetachResource();
    uVar1 = .glue::GetCTSeed();
    *(undefined4 *)**(undefined4 **)(param_1 + 0x22) = uVar1;
    *(undefined2 *)(**(int **)(param_1 + 0x22) + 4) = 0;
  }
  *(undefined1 *)(param_1 + 0x26) = 1;
  return;
}


// ==== .CycleIndexes__9MacWindowFsPs @ 1004ae90 ====

void .debug::_CycleIndexes__9MacWindowFsPs(int param_1,short param_2,short *param_3)

{
  undefined2 uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined4 uVar4;
  short *psVar5;
  int iVar6;
  int iVar7;
  short *psVar8;
  undefined2 *puVar9;
  short *psVar10;
  int iVar11;
  int iVar12;
  
  if (1 < param_2) {
    if (*(int *)(param_1 + 0x22) != 0) {
      .glue::HLock();
      iVar12 = (int)(short)(param_2 + -2);
      iVar11 = **(int **)(param_1 + 0x22) + 8;
      puVar9 = (undefined2 *)(iVar11 + param_3[(short)(param_2 + -1)] * 8);
      uVar4 = *(undefined4 *)(puVar9 + 1);
      uVar3 = puVar9[3];
      psVar10 = param_3 + iVar12;
      uVar1 = *puVar9;
      psVar8 = psVar10;
      while( true ) {
        if ((short)iVar12 < 0) break;
        sVar2 = *psVar10;
        psVar10 = psVar10 + -1;
        psVar5 = psVar8 + 1;
        psVar8 = psVar8 + -1;
        iVar7 = iVar11 + sVar2 * 8;
        iVar6 = iVar11 + *psVar5 * 8;
        *(undefined2 *)(iVar6 + 2) = *(undefined2 *)(iVar7 + 2);
        iVar12 = iVar12 + -1;
        *(undefined2 *)(iVar6 + 4) = *(undefined2 *)(iVar7 + 4);
        *(undefined2 *)(iVar6 + 6) = *(undefined2 *)(iVar7 + 6);
      }
      puVar9 = (undefined2 *)(iVar11 + *param_3 * 8);
      *puVar9 = uVar1;
      *(undefined4 *)(puVar9 + 1) = uVar4;
      puVar9[3] = uVar3;
      *(undefined1 *)(param_1 + 0x26) = 1;
      .glue::HUnlock(*(undefined4 *)(param_1 + 0x22));
    }
  }
  return;
}


// ==== .UseBlackPalette__9MacWindowFv @ 1004aff0 ====

void .debug::_UseBlackPalette__9MacWindowFv(int param_1)

{
  int iVar1;
  int iVar2;
  short sVar3;
  
  if (*(int **)(param_1 + 0x22) != (int *)0x0) {
    iVar2 = **(int **)(param_1 + 0x22);
    iVar1 = iVar2 + 0x10;
    for (sVar3 = 1; sVar3 < 0xf7; sVar3 = sVar3 + 8) {
      *(undefined2 *)(iVar1 + 6) = 0;
      *(undefined2 *)(iVar1 + 4) = 0;
      *(undefined2 *)(iVar1 + 2) = 0;
      *(undefined2 *)(iVar1 + 0xe) = 0;
      *(undefined2 *)(iVar1 + 0xc) = 0;
      *(undefined2 *)(iVar1 + 10) = 0;
      *(undefined2 *)(iVar1 + 0x16) = 0;
      *(undefined2 *)(iVar1 + 0x14) = 0;
      *(undefined2 *)(iVar1 + 0x12) = 0;
      *(undefined2 *)(iVar1 + 0x1e) = 0;
      *(undefined2 *)(iVar1 + 0x1c) = 0;
      *(undefined2 *)(iVar1 + 0x1a) = 0;
      *(undefined2 *)(iVar1 + 0x26) = 0;
      *(undefined2 *)(iVar1 + 0x24) = 0;
      *(undefined2 *)(iVar1 + 0x22) = 0;
      *(undefined2 *)(iVar1 + 0x2e) = 0;
      *(undefined2 *)(iVar1 + 0x2c) = 0;
      *(undefined2 *)(iVar1 + 0x2a) = 0;
      *(undefined2 *)(iVar1 + 0x36) = 0;
      *(undefined2 *)(iVar1 + 0x34) = 0;
      *(undefined2 *)(iVar1 + 0x32) = 0;
      *(undefined2 *)(iVar1 + 0x3e) = 0;
      *(undefined2 *)(iVar1 + 0x3c) = 0;
      *(undefined2 *)(iVar1 + 0x3a) = 0;
      iVar1 = iVar1 + 0x40;
    }
    iVar2 = iVar2 + 8 + sVar3 * 8;
    *(undefined2 *)(iVar2 + 6) = 0;
    *(undefined2 *)(iVar2 + 4) = 0;
    *(undefined2 *)(iVar2 + 2) = 0;
    *(undefined2 *)(iVar2 + 0xe) = 0;
    *(undefined2 *)(iVar2 + 0xc) = 0;
    *(undefined2 *)(iVar2 + 10) = 0;
    *(undefined2 *)(iVar2 + 0x16) = 0;
    *(undefined2 *)(iVar2 + 0x14) = 0;
    *(undefined2 *)(iVar2 + 0x12) = 0;
    *(undefined2 *)(iVar2 + 0x1e) = 0;
    *(undefined2 *)(iVar2 + 0x1c) = 0;
    *(undefined2 *)(iVar2 + 0x1a) = 0;
    *(undefined2 *)(iVar2 + 0x26) = 0;
    *(undefined2 *)(iVar2 + 0x24) = 0;
    *(undefined2 *)(iVar2 + 0x22) = 0;
    *(undefined2 *)(iVar2 + 0x2e) = 0;
    *(undefined2 *)(iVar2 + 0x2c) = 0;
    *(undefined2 *)(iVar2 + 0x2a) = 0;
    .glue::AnimatePalette(*(undefined4 *)(param_1 + 0x1e),*(undefined4 *)(param_1 + 0x22),1,1,0xfe);
  }
  return;
}


// ==== .DrawColorTable__9MacWindowFv @ 1004b150 ====

void .debug::_DrawColorTable__9MacWindowFv(void)

{
  bool bVar1;
  uint uVar2;
  short sVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined1 uVar8;
  short sVar7;
  short sVar9;
  
  sVar9 = 0;
  sVar7 = -1;
  piVar4 = (int *)_GetOurDevice();
  uVar2 = (int)*(short *)((int *)**(int **)(*piVar4 + 0x16) + 1) & 0x3fff;
  iVar6 = uVar2 * 0x1d6 + *(int *)**(int **)(*piVar4 + 0x16) + 0x28;
  iVar5 = iVar6 + uVar2;
  while( true ) {
    bVar1 = 0xff < sVar7;
    sVar7 = sVar7 + 1;
    if (bVar1) break;
    uVar8 = (undefined1)sVar7;
    *(undefined1 *)(iVar6 + sVar9) = uVar8;
    sVar3 = sVar9 + 1;
    *(undefined1 *)(iVar5 + sVar9) = uVar8;
    sVar9 = sVar9 + 2;
    *(undefined1 *)(iVar6 + sVar3) = uVar8;
    *(undefined1 *)(iVar5 + sVar3) = uVar8;
  }
  return;
}


// ==== .Use__9MacWindowFv @ 1004b220 ====

void .debug::_Use__9MacWindowFv(int param_1)

{
  int local_2c;
  
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::GetWindowPort();
    .glue::SetPort();
    .glue::SetGDevice(*(undefined4 *)(local_2c + 0x6738));
  }
  return;
}


// ==== .GetNativeWindowPtr__9MacWindowFv @ 1004b290 ====

undefined4 .debug::_GetNativeWindowPtr__9MacWindowFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x1e);
}


// ==== .IsVisible__9MacWindowFv @ 1004b2d0 ====

bool .debug::_IsVisible__9MacWindowFv(int param_1)

{
  undefined4 uVar2;
  undefined8 uVar1;
  char cVar3;
  int local_3c;
  
  if (DAT_100ab566 == '\0') {
    uVar2 = .glue::NewRgn();
    *(undefined4 *)(local_3c + -0x6e68) = uVar2;
    *(undefined1 *)(local_3c + -0x6e6a) = 1;
  }
  uVar1 = .glue::GetWindowPort(*(undefined4 *)(param_1 + 0x1e));
  .glue::GetPortVisibleRegion(uVar1,*(undefined4 *)(local_3c + -0x6e68));
  cVar3 = .glue::EmptyRgn(*(undefined4 *)(local_3c + -0x6e68));
  return cVar3 == '\0';
}


// ==== .GlobalToLocal__9MacWindowFP5Point @ 1004b380 ====

void .debug::_GlobalToLocal__9MacWindowFP5Point(undefined8 param_1,undefined8 param_2)

{
  .glue::GlobalToLocal(param_2);
  return;
}


// ==== .SaveColors__9MacWindowFv @ 1004b3e0 ====

void .debug::_SaveColors__9MacWindowFv(longlong param_1)

{
  .glue::GetForeColor(param_1 + 0x30);
  .glue::GetBackColor(param_1 + 0x36);
  return;
}


// ==== .RestoreColors__9MacWindowFv @ 1004b450 ====

void .debug::_RestoreColors__9MacWindowFv(longlong param_1)

{
  .glue::RGBForeColor(param_1 + 0x30);
  .glue::RGBBackColor(param_1 + 0x36);
  return;
}


// ==== .SetForeColor__9MacWindowFP8RGBColor @ 1004b4c0 ====

void .debug::_SetForeColor__9MacWindowFP8RGBColor(undefined8 param_1,undefined8 param_2)

{
  .glue::RGBForeColor(param_2);
  return;
}


// ==== .SetBackColor__9MacWindowFP8RGBColor @ 1004b520 ====

void .debug::_SetBackColor__9MacWindowFP8RGBColor(int param_1,undefined2 *param_2)

{
  *(undefined2 *)(param_1 + 0x10) = *param_2;
  *(undefined2 *)(param_1 + 0x12) = param_2[1];
  *(undefined2 *)(param_1 + 0x14) = param_2[2];
  .glue::RGBBackColor(param_2);
  return;
}


// ==== .PaintRect__9MacWindowFP4Rect @ 1004b5a0 ====

void .debug::_PaintRect__9MacWindowFP4Rect(undefined8 param_1,undefined8 param_2)

{
  .glue::PaintRect(param_2);
  return;
}


// ==== .MoveTo__9MacWindowFss @ 1004b600 ====

void .debug::_MoveTo__9MacWindowFss(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  .glue::MoveTo(param_2,param_3);
  return;
}


// ==== .LineTo__9MacWindowFss @ 1004b660 ====

void .debug::_LineTo__9MacWindowFss(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  .glue::LineTo(param_2,param_3);
  return;
}


// ==== .TextMode__9MacWindowFs @ 1004b6c0 ====

void .debug::_TextMode__9MacWindowFs(undefined8 param_1,undefined8 param_2)

{
  .glue::TextMode(param_2);
  return;
}


// ==== .DrawString__9MacWindowFPUc @ 1004b720 ====

void .debug::_DrawString__9MacWindowFPUc(undefined8 param_1,undefined8 param_2)

{
  char cVar1;
  undefined2 local_20 [16];
  
  cVar1 = '\0';
  if ((.TVect::IsAntiAliasedTextEnabled != (undefined *)0x0) &&
     (cVar1 = .glue::IsAntiAliasedTextEnabled(local_20), cVar1 != '\0')) {
    .glue::SetAntiAliasedTextEnabled(0,0);
  }
  .glue::DrawString(param_2);
  if (cVar1 != '\0') {
    .glue::SetAntiAliasedTextEnabled(1,local_20[0]);
  }
  return;
}


// ==== .StringWidth__9MacWindowFPUc @ 1004b7f0 ====

void .debug::_StringWidth__9MacWindowFPUc(undefined8 param_1,undefined8 param_2)

{
  .glue::StringWidth(param_2);
  return;
}


// ==== .FrameRect__9MacWindowFP4Rect @ 1004b850 ====

void .debug::_FrameRect__9MacWindowFP4Rect(undefined8 param_1,undefined8 param_2)

{
  .glue::FrameRect(param_2);
  return;
}


// ==== .LocalToGlobal__9MacWindowFP5Point @ 1004b8b0 ====

void .debug::_LocalToGlobal__9MacWindowFP5Point(undefined8 param_1,undefined8 param_2)

{
  .glue::LocalToGlobal(param_2);
  return;
}


// ==== .BeginUpdate__9MacWindowFv @ 1004b910 ====

void .debug::_BeginUpdate__9MacWindowFv(int param_1)

{
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::BeginUpdate();
  }
  return;
}


// ==== .EndUpdate__9MacWindowFv @ 1004b970 ====

void .debug::_EndUpdate__9MacWindowFv(int param_1)

{
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::EndUpdate();
  }
  return;
}


// ==== .TextBox__9MacWindowFPclP4Rects @ 1004b9d0 ====

void .debug::_TextBox__9MacWindowFPclP4Rects
               (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
               undefined8 param_5)

{
  .glue::TETextBox(param_2,param_3,param_4,param_5);
  return;
}


// ==== .Show__9MacWindowFv @ 1004ba40 ====

void .debug::_Show__9MacWindowFv(int param_1)

{
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::ShowWindow();
  }
  return;
}


// ==== .Hide__9MacWindowFv @ 1004baa0 ====

void .debug::_Hide__9MacWindowFv(int param_1)

{
  if (*(int *)(param_1 + 0x1e) != 0) {
    .glue::HideWindow();
  }
  return;
}
