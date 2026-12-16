// ==== .__ct__9AnimGaugeFv @ 1000ccb0 ====

undefined4 * .debug::___ct__9AnimGaugeFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__11GaugeDirectFv();
  *param_1 = ppuVar1 + -0xd34;
  *(undefined2 *)(param_1 + 1) = 0x90;
  *(undefined2 *)((int)param_1 + 0x15a) = 0;
  *(undefined2 *)(param_1 + 0x57) = 0;
  return param_1;
}


// ==== .__dt__9AnimGaugeFv @ 1000cd30 ====

undefined4 * .debug::___dt__9AnimGaugeFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s_Power_FTP_Preferences_100aeeeb + 0x15;
    ___dt__11GaugeDirectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__9AnimGaugeFP9WorldItem @ 1000cdc0 ====

longlong .debug::_MakeObject__9AnimGaugeFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x15e);
  if (lVar1 != 0) {
    ___ct__9AnimGaugeFv();
  }
  return lVar1;
}


// ==== .LoadArtPieces__9AnimGaugeFPcPcPc @ 1000ce40 ====

void .debug::_LoadArtPieces__9AnimGaugeFPcPcPc(int param_1,undefined8 param_2,undefined8 param_3)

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


// ==== .SetBackImage__9AnimGaugeFs @ 1000cf00 ====

void .debug::_SetBackImage__9AnimGaugeFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x15a) = param_2;
  return;
}


// ==== .AddToScene__9AnimGaugeFP6Camera @ 1000cf40 ====

void .debug::_AddToScene__9AnimGaugeFP6Camera(int param_1,undefined8 param_2)

{
  short sVar1;
  undefined **ppuVar2;
  short sVar3;
  int local_4c;
  
  ppuVar2 = &_toc;
  _CopyTo__9OffScreenFP9OffScreensP4Rects
            (*(undefined4 *)(param_1 + 0x130),*(undefined4 *)(param_1 + 0xf2),0,param_1 + 0x13c,
             *(undefined2 *)(param_1 + 0x15a));
  sVar3 = _GetNumFrames__9OffScreenFv(*(undefined4 *)(param_1 + 0x134));
  sVar1 = (short)(int)(*(float *)(param_1 + 0x156) *
                      (float)((double)CONCAT44(0x43300000,(int)sVar3 ^ 0x80000000) -
                             *(double *)ppuVar2[-0x1cc9]));
  if (sVar1 < 0) {
    sVar1 = 0;
  }
  else if (sVar3 <= sVar1) {
    sVar1 = sVar3 + -1;
  }
  sVar3 = *(short *)(param_1 + 0x15c);
  if (sVar3 < sVar1) {
    *(short *)(param_1 + 0x15c) = sVar3 + 1;
  }
  else if (sVar1 < sVar3) {
    *(short *)(param_1 + 0x15c) = sVar3 + -1;
  }
                    /* VCALL slot 0x84: DrawInsideLayer | FindClearDirection | FindSurfaceHeight |
                       HandleISpEvent | LoadArtPieces | NilShooter | PrivateBuildCurrentViewMatrix |
                       SaveFontInfo | SetOwner | zSetPointValue */
  FUN_100a3200(param_1);
  _CopyTo__9OffScreenFP9OffScreensP4Rects
            (*(undefined4 *)(param_1 + 0x134),*(undefined4 *)(param_1 + 0xf2),0x24,param_1 + 0x13c,
             *(undefined2 *)(param_1 + 0x15c));
  _AddToScene__16ForegroundDirectFP6Camera(param_1,param_2);
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
  FUN_100a3200(*(undefined4 *)(local_4c + 0x5350),param_1,param_1 + 0x13c);
  return;
}


// ==== .DrawInsideLayer__9AnimGaugeFv @ 1000d0b0 ====

void .debug::_DrawInsideLayer__9AnimGaugeFv(void)

{
  return;
}
