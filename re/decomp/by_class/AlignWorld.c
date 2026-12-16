// ==== .__ct__10AlignWorldFv @ 1005a560 ====

undefined4 * .debug::___ct__10AlignWorldFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__8OffWorldFv();
  *param_1 = ppuVar1 + 0xa8;
  *(undefined4 *)((int)param_1 + 0x96) = 0;
  *(undefined4 *)((int)param_1 + 0xa2) = 0;
  *(undefined2 *)((int)param_1 + 0xa6) = 0;
  return param_1;
}


// ==== .__dt__10AlignWorldFv @ 1005a5e0 ====

undefined4 * .debug::___dt__10AlignWorldFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2670;
    ___dt__8OffWorldFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeOffScreen__10AlignWorldFP15OpaqueWindowPtrP4Rect @ 1005a670 ====

undefined8
.debug::_MakeOffScreen__10AlignWorldFP15OpaqueWindowPtrP4Rect
          (int param_1,undefined8 param_2,short *param_3)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  uint uVar4;
  int iVar7;
  undefined2 uVar9;
  undefined8 uVar5;
  undefined4 uVar8;
  undefined8 uVar6;
  int iVar10;
  uint local_3c;
  
  *(short *)(param_1 + 0x62) = *param_3;
  *(short *)(param_1 + 100) = param_3[1];
  *(short *)(param_1 + 0x66) = param_3[2];
  *(short *)(param_1 + 0x68) = param_3[3];
  *(short *)(param_1 + 0x9a) = *param_3;
  *(short *)(param_1 + 0x9c) = param_3[1];
  *(short *)(param_1 + 0x9e) = param_3[2];
  *(short *)(param_1 + 0xa0) = param_3[3];
  sVar1 = *param_3;
  sVar2 = param_3[2];
  if ((int)param_3[3] - (int)param_3[1] < 0x20) {
    uVar3 = *(ushort *)(param_1 + 0x14);
    *(short *)(param_1 + 0xa6) =
         (short)(0x20 / (int)((((int)(short)uVar3 >> 3) +
                              (uint)((short)uVar3 < 0 && (uVar3 & 7) != 0)) *
                             ((int)param_3[3] - (int)param_3[1]))) + 1;
  }
  else {
    *(undefined2 *)(param_1 + 0xa6) = 1;
  }
  uVar3 = *(ushort *)(param_1 + 0x14);
  uVar4 = (((int)(short)uVar3 >> 3) + (uint)((short)uVar3 < 0 && (uVar3 & 7) != 0)) *
          ((int)param_3[3] - (int)param_3[1]) + 0x10;
  iVar10 = (((int)uVar4 >> 4) + (uint)((int)uVar4 < 0 && (uVar4 & 0xf) != 0) & 0xfff) << 4;
  iVar7 = FUN_1009d790((longlong)iVar10 *
                       (longlong)((int)(short)(sVar2 + *(short *)(param_1 + 0xa6)) - (int)sVar1));
  *(int *)(param_1 + 0x90) = iVar7;
  if (iVar7 == 0) {
    uVar9 = .glue::MemError();
    _ErrorTerminate(uVar9,(ulonglong)local_3c + 0x2e4);
  }
  uVar5 = .glue::NewGWorldFromPtr
                    (param_1 + 0x8a,*(undefined2 *)(param_1 + 0x14),param_3,0,0,0,
                     *(undefined4 *)(param_1 + 0x90),iVar10);
  if ((short)uVar5 == 0) {
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x8a);
    uVar8 = .glue::GetGWorldDevice(*(undefined4 *)(param_1 + 0x8a));
    *(undefined4 *)(param_1 + 0x10) = uVar8;
    iVar7 = _GetBaseAddr__9OffScreenFv(param_1);
    uVar4 = iVar7 + 0x1fU & 0xffffffe0;
    *(uint *)(param_1 + 0x96) = uVar4;
    iVar7 = uVar4 - iVar7;
    *(int *)(param_1 + 0xa2) = iVar7;
    *(short *)(param_1 + 100) = *(short *)(param_1 + 100) + (short)iVar7;
    uVar6 = .glue::GetWindowPort(param_2);
    _MatchColors__9OffScreenFP13OpaqueGrafPtr(param_1,uVar6);
  }
  return uVar5;
}


// ==== .GetBaseAddr__10AlignWorldFv @ 1005a890 ====

undefined4 .debug::_GetBaseAddr__10AlignWorldFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x96);
}


// ==== .GetOffset__10AlignWorldFPsPs @ 1005a8d0 ====

void .debug::_GetOffset__10AlignWorldFPsPs(int param_1,undefined2 *param_2,undefined2 *param_3)

{
  *param_2 = (short)*(undefined4 *)(param_1 + 0xa2);
  *param_3 = 0;
  return;
}


// ==== .GetPortRect__10AlignWorldFP4Rect @ 1005a920 ====

void .debug::_GetPortRect__10AlignWorldFP4Rect(int param_1,int param_2)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    .glue::GetPortBounds();
    *(short *)(param_2 + 4) = *(short *)(param_2 + 4) - *(short *)(param_1 + 0xa6);
  }
  return;
}
