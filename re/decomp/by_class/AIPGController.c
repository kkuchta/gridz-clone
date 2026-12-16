// ==== .__ct__14AIPGControllerFv @ 1005ff00 ====

undefined4 * .debug::___ct__14AIPGControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__14UIPGControllerFv();
  *param_1 = ppuVar1 + 0x16c;
  param_1[0x30] = 0;
  param_1[0x31] = 0;
  *(undefined2 *)(param_1 + 0x33) = 0;
  *(undefined2 *)((int)param_1 + 0xca) = 0;
  *(undefined2 *)(param_1 + 0x32) = 0;
  param_1[0x34] = 0;
  *(undefined1 *)((int)param_1 + 0xce) = 0;
  *(undefined2 *)(param_1 + 0x35) = 0x3c;
  return param_1;
}


// ==== .__dt__14AIPGControllerFv @ 1005ff90 ====

undefined4 * .debug::___dt__14AIPGControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2980;
    ___dt__14UIPGControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__14AIPGControllerFP5Thing @ 10060020 ====

undefined8 .debug::_PrivateChange__14AIPGControllerFP5Thing(int param_1,longlong param_2)

{
  int iVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  char cVar4;
  
  ppuVar3 = &_toc;
  if ((param_2 != 0) && (cVar4 = _IsInGame__17PlayerPieceSpriteFv(param_2), cVar4 != '\0')) {
    iVar1 = *(int *)(param_1 + 0xd0);
    puVar2 = ppuVar3[0x19a3];
    *(undefined **)(param_1 + 0xd0) = puVar2 + iVar1;
    if ((undefined *)(int)*(short *)(param_1 + 0xd4) < puVar2 + iVar1) {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
      FUN_100a3200(param_1);
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
      FUN_100a3200(param_1,param_2);
    }
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    FUN_100a3200(param_1,param_2);
    _LimitMotion__14UIPGControllerFP5Thing(param_1,param_2);
  }
  return 0;
}


// ==== .CheckMove__14AIPGControllerFP5Thing @ 10060120 ====

void .debug::_CheckMove__14AIPGControllerFP5Thing(void)

{
  return;
}


// ==== .SetTileLocation__14AIPGControllerFll @ 10060160 ====

void .debug::_SetTileLocation__14AIPGControllerFll
               (int param_1,undefined4 param_2,undefined4 param_3)

{
  *(undefined4 *)(param_1 + 0xc0) = param_2;
  *(undefined4 *)(param_1 + 0xc4) = param_3;
  return;
}


// ==== .ExpandLimits__14AIPGControllerFP5RwV3dP5RwV3d @ 100601b0 ====

void .debug::_ExpandLimits__14AIPGControllerFP5RwV3dP5RwV3d(void)

{
  return;
}


// ==== .ResetMoveRate__14AIPGControllerFv @ 10060200 ====

void .debug::_ResetMoveRate__14AIPGControllerFv(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  int iVar4;
  
  uVar2 = DAT_100b7720;
  uVar3 = _GetOwner__11PieceSpriteFv(*(undefined4 *)(param_1 + 0xc));
  iVar4 = _RelativeEnergy__13PowerGridGameFs(uVar2,uVar3);
  if (iVar4 < 500) {
    if (iVar4 < -499) {
      uVar1 = (int)*(short *)(param_1 + 0xd4) << 3;
      iVar4 = (int)uVar1 / 10 +
              ((int)(uVar1 | (uint)(int)*(short *)(param_1 + 0xd4) >> 0x1d) >> 0x1f);
      *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) - (iVar4 - (iVar4 >> 0x1f));
    }
    else {
      *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) - (int)*(short *)(param_1 + 0xd4);
    }
  }
  else {
    iVar4 = *(short *)(param_1 + 0xd4) * 0xc;
    iVar4 = iVar4 / 10 + (iVar4 >> 0x1f);
    *(int *)(param_1 + 0xd0) = *(int *)(param_1 + 0xd0) - (iVar4 - (iVar4 >> 0x1f));
  }
  return;
}
