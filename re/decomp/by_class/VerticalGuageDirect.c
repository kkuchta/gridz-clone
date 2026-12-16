// ==== .__ct__19VerticalGuageDirectFv @ 1006dfa0 ====

undefined4 * .debug::___ct__19VerticalGuageDirectFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__11GaugeDirectFv();
  *param_1 = ppuVar1 + 0x422;
  *(undefined2 *)(param_1 + 1) = 0x8d;
  *(undefined4 *)((int)param_1 + 0x15a) = 0;
  return param_1;
}


// ==== .__dt__19VerticalGuageDirectFv @ 1006e020 ====

undefined4 * .debug::___dt__19VerticalGuageDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3458;
    ___dt__11GaugeDirectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__19VerticalGuageDirectFP9WorldItem @ 1006e0c0 ====

longlong .debug::_MakeObject__19VerticalGuageDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x15e);
  if (lVar1 != 0) {
    ___ct__19VerticalGuageDirectFv();
  }
  return lVar1;
}


// ==== .AddToScene__19VerticalGuageDirectFP6Camera @ 1006e140 ====

void .debug::_AddToScene__19VerticalGuageDirectFP6Camera(int param_1,undefined8 param_2)

{
  short sVar1;
  int iVar2;
  int local_6c;
  undefined1 local_40 [8];
  undefined1 local_38 [8];
  undefined1 local_30 [48];
  
  _Use__9OffScreenFv(*(undefined4 *)(param_1 + 0xf2));
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(*(undefined4 *)(param_1 + 0xf2),local_30);
  sVar1 = *(short *)(param_1 + 0x140);
  iVar2 = *(int *)(param_1 + 0x1c);
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  if (100 < iVar2) {
    iVar2 = 100;
  }
  .glue::OffsetRect(local_38,0,
                    -(*(short *)(param_1 + 0x13c) +
                     (short)(int)(((float)((double)CONCAT44(0x43300000,
                                                            (int)(short)(sVar1 - *(short *)(param_1 
                                                  + 0x13c)) ^ 0x80000000) -
                                          **(double **)(local_6c + -0x70f4)) *
                                  (float)((double)CONCAT44(0x43300000,100U - iVar2 ^ 0x80000000) -
                                         **(double **)(local_6c + -0x70f4))) /
                                 **(float **)(local_6c + -0x70f0))));
  _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
            (*(undefined4 *)(param_1 + 0x130),*(undefined4 *)(param_1 + 0xf2),0,local_38,local_40);
  if (*(int *)(param_1 + 0x15a) != -1) {
    _DrawScore__19VerticalGuageDirectFs(param_1,sVar1 + 2);
  }
  _AddToScene__16ForegroundDirectFP6Camera(param_1,param_2);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(*(undefined4 *)(local_6c + 0x5350),param_1,param_1 + 0x128);
  return;
}


// ==== .LoadArtPieces__19VerticalGuageDirectFv @ 1006e330 ====

void .debug::_LoadArtPieces__19VerticalGuageDirectFv(undefined8 param_1)

{
  _LoadArtPieces__19VerticalGuageDirectFPc(param_1,s_YellowPurpleBar_PICR_100b34e4);
  return;
}


// ==== .zInitFromFile__19VerticalGuageDirectFPc @ 1006e3a0 ====

void .debug::_zInitFromFile__19VerticalGuageDirectFPc(undefined8 param_1)

{
  _InitFromFile__10BackgroundFPc();
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
  FUN_100a3200(param_1);
  return;
}


// ==== .LoadArtPieces__19VerticalGuageDirectFPc @ 1006e420 ====

void .debug::_LoadArtPieces__19VerticalGuageDirectFPc(int param_1,undefined8 param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  undefined4 uVar3;
  uint local_3c;
  
  uVar1 = ZEXT48(&_toc);
  uVar2 = _GetAnimWorld__9AnimWorldFPc(param_2);
  *(int *)(param_1 + 0x130) = (int)uVar2;
  if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(uVar2,0,param_1 + 0x13c);
    uVar1 = (ulonglong)local_3c;
  }
  uVar3 = _GetAnimWorld__9AnimWorldFPc(uVar1 + 0x1129);
  *(undefined4 *)(param_1 + 0x134) = uVar3;
  return;
}


// ==== .DrawScore__19VerticalGuageDirectFs @ 1006e4d0 ====

void .debug::_DrawScore__19VerticalGuageDirectFs(int param_1,undefined8 param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_20 [8];
  undefined1 auStack_18 [24];
  
  iVar3 = *(int *)(param_1 + 0x15a);
  if (99999 < iVar3) {
    iVar3 = 99999;
  }
  if (*(int *)(param_1 + 0x134) == 0) {
    return;
  }
  .glue::SetRect(auStack_18,0,0,8,6);
  .glue::OffsetRect(auStack_18,0,param_2);
  if (iVar3 < 10000) {
    bVar1 = false;
    if (iVar3 < 1000) goto LAB_1006e674;
  }
  else {
    iVar2 = iVar3 / 10000 + (iVar3 >> 0x1f);
    iVar2 = iVar2 - (iVar2 >> 0x1f);
    iVar3 = iVar3 + iVar2 * -10000;
    .glue::SetRect(auStack_20,0,0,8,6);
    .glue::OffsetRect(auStack_20,0,(short)iVar2 * 6);
    _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
              (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0,auStack_18,
               auStack_20);
    .glue::OffsetRect(auStack_18,0,6);
  }
  iVar2 = iVar3 / 1000 + (iVar3 >> 0x1f);
  iVar2 = iVar2 - (iVar2 >> 0x1f);
  iVar3 = iVar3 + iVar2 * -1000;
  bVar1 = true;
  .glue::SetRect(auStack_20,0,0,8,6);
  .glue::OffsetRect(auStack_20,0,(short)iVar2 * 6);
  _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
            (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0,auStack_18,
             auStack_20);
  .glue::OffsetRect(auStack_18,0,6);
LAB_1006e674:
  if ((bVar1) || (bVar1 = false, 99 < iVar3)) {
    iVar2 = iVar3 / 100 + (iVar3 >> 0x1f);
    iVar2 = iVar2 - (iVar2 >> 0x1f);
    iVar3 = iVar3 + iVar2 * -100;
    bVar1 = true;
    .glue::SetRect(auStack_20,0,0,8,6);
    .glue::OffsetRect(auStack_20,0,(short)iVar2 * 6);
    _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
              (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0,auStack_18,
               auStack_20);
    .glue::OffsetRect(auStack_18,0,6);
  }
  if ((bVar1) || (9 < iVar3)) {
    iVar2 = iVar3 / 10 + (iVar3 >> 0x1f);
    iVar2 = iVar2 - (iVar2 >> 0x1f);
    iVar3 = iVar3 + iVar2 * -10;
    .glue::SetRect(auStack_20,0,0,8,6);
    .glue::OffsetRect(auStack_20,0,(short)iVar2 * 6);
    _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
              (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0,auStack_18,
               auStack_20);
    .glue::OffsetRect(auStack_18,0,6);
  }
  .glue::SetRect(auStack_20,0,0,8,6);
  .glue::OffsetRect(auStack_20,0,(short)iVar3 * 6);
  _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
            (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0,auStack_18,
             auStack_20);
  return;
}


// ==== .SetEnergyValue__19VerticalGuageDirectFl @ 1006e850 ====

void .debug::_SetEnergyValue__19VerticalGuageDirectFl(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x15a) = param_2;
  return;
}
