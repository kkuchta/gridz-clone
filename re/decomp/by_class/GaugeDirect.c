// ==== .__ct__11GaugeDirectFv @ 1006ec10 ====

undefined4 * .debug::___ct__11GaugeDirectFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__16ForegroundDirectFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c38];
  *param_1 = ppuVar3 + 0x464;
  uVar1 = *puVar2;
  param_1[0x4c] = 0;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  *(undefined2 *)(param_1 + 0x3f) = 4;
  *(undefined1 *)(param_1 + 0x55) = 0;
  *(undefined4 *)((int)param_1 + 0x156) = uVar1;
  return param_1;
}


// ==== .__dt__11GaugeDirectFv @ 1006eca0 ====

undefined4 * .debug::___dt__11GaugeDirectFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3560;
    ___dt__16ForegroundDirectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .LoadArtPieces__11GaugeDirectFPcPcPc @ 1006ed30 ====

void .debug::_LoadArtPieces__11GaugeDirectFPcPcPc
               (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  undefined4 uVar1;
  
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_2);
  *(undefined4 *)(param_1 + 0x130) = uVar1;
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_3);
  *(undefined4 *)(param_1 + 0x134) = uVar1;
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_4);
  *(undefined4 *)(param_1 + 0x138) = uVar1;
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x130),0,param_1 + 0x13c);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x134),0,param_1 + 0x144);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x138),0,param_1 + 0x14c);
  return;
}


// ==== .AddToScene__11GaugeDirectFP6Camera @ 1006ee30 ====

void .debug::_AddToScene__11GaugeDirectFP6Camera(int param_1,undefined8 param_2)

{
  float fVar1;
  short sVar2;
  short sVar3;
  short sVar4;
  undefined **ppuVar5;
  int iVar6;
  double dVar7;
  int local_5c;
  undefined1 local_30 [8];
  undefined1 local_28 [40];
  
  ppuVar5 = &_toc;
  _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
            (*(undefined4 *)(param_1 + 0x130),*(undefined4 *)(param_1 + 0xf2),0,param_1 + 0x13c,
             param_1 + 0x13c);
  dVar7 = *(double *)ppuVar5[-0x1c39];
  sVar4 = *(short *)(param_1 + 0x146);
  sVar2 = *(short *)(param_1 + 0x146);
  sVar3 = *(short *)(param_1 + 0x14a);
  fVar1 = *(float *)(param_1 + 0x156);
  .glue::OffsetRect(local_28,0,3);
  iVar6 = local_5c;
  _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
            (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0,local_28,local_30);
  if (*(char *)(param_1 + 0x154) != '\0') {
    sVar4 = (sVar4 + (short)(int)(fVar1 * (float)((double)CONCAT44(0x43300000,
                                                                   (int)(short)(sVar3 - sVar2) ^
                                                                   0x80000000) - dVar7))) -
            (short)(((int)*(short *)(param_1 + 0x152) - (int)*(short *)(param_1 + 0x14e)) / 2);
    if (sVar4 < 0) {
      sVar4 = 0;
    }
    else {
      iVar6 = (int)*(short *)(param_1 + 0x142) -
              ((*(short *)(param_1 + 0x152) + 1) - (int)*(short *)(param_1 + 0x14e));
      if (iVar6 < sVar4) {
        sVar4 = (short)iVar6;
      }
    }
    .glue::OffsetRect(local_28,sVar4,0);
    iVar6 = local_5c;
    _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
              (*(undefined4 *)(param_1 + 0x138),*(undefined4 *)(param_1 + 0xf2),0x24,local_28,
               param_1 + 0x14c);
  }
  _AddToScene__16ForegroundDirectFP6Camera(param_1,param_2);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(*(undefined4 *)(iVar6 + 0x5350),param_1,param_1 + 0x128);
  return;
}


// ==== .MakeObject__11GaugeDirectFP9WorldItem @ 1006f040 ====

longlong .debug::_MakeObject__11GaugeDirectFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x15a);
  if (lVar1 != 0) {
    ___ct__11GaugeDirectFv();
  }
  return lVar1;
}


// ==== .GetGaugeRect__11GaugeDirectFP4Rect @ 1006f0c0 ====

void .debug::_GetGaugeRect__11GaugeDirectFP4Rect(int param_1,undefined2 *param_2)

{
  *param_2 = *(undefined2 *)(param_1 + 0x13c);
  param_2[1] = *(undefined2 *)(param_1 + 0x13e);
  param_2[2] = *(undefined2 *)(param_1 + 0x140);
  param_2[3] = *(undefined2 *)(param_1 + 0x142);
  return;
}


// ==== .DrawDebugInfo__11GaugeDirectFP6Window @ 1006f120 ====

void .debug::_DrawDebugInfo__11GaugeDirectFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Gauge_Info__100b35e4);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x156) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b35f0,s_Value_100b35fc,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x156) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .IsEdittable__11GaugeDirectFv @ 1006f200 ====

undefined1 .debug::_IsEdittable__11GaugeDirectFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x154);
}


// ==== .SetGuageRatio__11GaugeDirectFf @ 1006f240 ====

void .debug::_SetGuageRatio__11GaugeDirectFf(double param_1,int param_2)

{
  *(float *)(param_2 + 0x156) = (float)param_1;
  return;
}
