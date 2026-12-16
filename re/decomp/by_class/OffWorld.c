// ==== .__ct__8OffWorldFv @ 100562c0 ====

undefined4 * .debug::___ct__8OffWorldFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9OffScreenFv();
  *param_1 = ppuVar1 + -0x12;
  *(undefined2 *)(param_1 + 1) = 0x7e;
  *(undefined4 *)((int)param_1 + 0x8a) = 0;
  *(undefined1 *)((int)param_1 + 0x8e) = 0;
  param_1[0x24] = 0;
  *(undefined1 *)(param_1 + 0x25) = 0;
  return param_1;
}


// ==== .__dt__8OffWorldFv @ 10056340 ====

undefined4 * .debug::___dt__8OffWorldFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2388;
    _DisposeGWorld__8OffWorldFv();
    ___dt__9OffScreenFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeOffScreen__8OffWorldFP15OpaqueWindowPtrP4Rect @ 100563e0 ====

undefined8
.debug::_MakeOffScreen__8OffWorldFP15OpaqueWindowPtrP4Rect
          (int param_1,undefined8 param_2,short *param_3)

{
  ushort uVar1;
  int iVar4;
  undefined2 uVar6;
  undefined8 uVar2;
  undefined4 uVar5;
  undefined8 uVar3;
  uint uVar7;
  int iVar8;
  uint local_3c;
  
  uVar1 = *(ushort *)(param_1 + 0x14);
  uVar7 = (((int)(short)uVar1 >> 3) + (uint)((short)uVar1 < 0 && (uVar1 & 7) != 0)) *
          ((int)param_3[3] - (int)param_3[1]) + 0x10;
  iVar8 = (((int)uVar7 >> 4) + (uint)((int)uVar7 < 0 && (uVar7 & 0xf) != 0) & 0xfff) << 4;
  iVar4 = FUN_1009d790((longlong)iVar8 * (longlong)((int)param_3[2] - (int)*param_3));
  *(int *)(param_1 + 0x90) = iVar4;
  if (iVar4 == 0) {
    uVar6 = .glue::MemError();
    _ErrorTerminate(uVar6,(ulonglong)local_3c - 4);
  }
  *(short *)(param_1 + 0x62) = *param_3;
  *(short *)(param_1 + 100) = param_3[1];
  *(short *)(param_1 + 0x66) = param_3[2];
  *(short *)(param_1 + 0x68) = param_3[3];
  uVar2 = .glue::NewGWorldFromPtr
                    (param_1 + 0x8a,*(undefined2 *)(param_1 + 0x14),param_3,0,0,0,
                     *(undefined4 *)(param_1 + 0x90),iVar8);
  if ((short)uVar2 == 0) {
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x8a);
    uVar5 = .glue::GetGWorldDevice(*(undefined4 *)(param_1 + 0x8a));
    *(undefined4 *)(param_1 + 0x10) = uVar5;
    uVar3 = .glue::GetWindowPort(param_2);
    _MatchColors__9OffScreenFP13OpaqueGrafPtr(param_1,uVar3);
  }
  return uVar2;
}


// ==== .EraseToColor__8OffWorldFP8RGBColor @ 10056560 ====

void .debug::_EraseToColor__8OffWorldFP8RGBColor(int param_1,undefined8 param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  int *piVar3;
  uint *puVar4;
  longlong lVar5;
  uint uVar6;
  uint uVar7;
  ulonglong uVar8;
  short local_20 [2];
  short local_1c;
  
  if (*(int *)(param_1 + 0x8a) != 0) {
    uVar2 = .glue::Color2Index(param_2);
    uVar7 = (uint)((uVar2 & 0xff) << 0x18) |
            (uint)((uVar2 & 0xffffffff) << 8) & 0xff00 |
            (uint)((uVar2 & 0xffffffff) << 0x10) & 0xff0000 | (uint)(uVar2 & 0xff);
    .glue::GetPortBounds(*(undefined4 *)(param_1 + 0x8a),local_20);
    piVar3 = (int *).glue::GetPortPixMap(*(undefined4 *)(param_1 + 0x8a));
    uVar2 = ((longlong)(int)(short)(local_1c - local_20[0]) *
             (longlong)(int)((int)*(short *)(*piVar3 + 4) & 0x3fff) & 0xffffffffU) >> 2;
    puVar4 = (uint *).glue::GetPixBaseAddr();
    uVar6 = (uint)uVar2;
    lVar5 = 0;
    if (uVar6 != 0) {
      if (8 < uVar6) {
        uVar8 = (uVar2 - 1 & 0xffffffff) >> 3;
        if (0 < (int)(uVar6 - 8)) {
          do {
            *puVar4 = uVar7;
            lVar5 = lVar5 + 8;
            puVar4[1] = uVar7;
            puVar4[2] = uVar7;
            puVar4[3] = uVar7;
            puVar4[4] = uVar7;
            puVar4[5] = uVar7;
            puVar4[6] = uVar7;
            puVar4[7] = uVar7;
            puVar4 = puVar4 + 8;
            uVar8 = uVar8 - 1;
          } while (uVar8 != 0);
        }
      }
      lVar1 = uVar2 - lVar5;
      if ((int)lVar5 < (int)uVar6) {
        do {
          *puVar4 = uVar7;
          puVar4 = puVar4 + 1;
          lVar1 = lVar1 + -1;
        } while (lVar1 != 0);
      }
    }
  }
  return;
}


// ==== .FindMinRect__8OffWorldFP4Rect @ 100566c0 ====

void .debug::_FindMinRect__8OffWorldFP4Rect(undefined8 param_1,short *param_2)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  uint uVar4;
  short sVar5;
  char *pcVar6;
  char *pcVar7;
  short local_20;
  short local_1e;
  short local_1c;
  short local_1a;
  
  local_20 = *param_2;
  local_1e = param_2[1];
  local_1c = param_2[2];
  local_1a = param_2[3];
  .glue::OffsetRect(&local_20,-param_2[1],-*param_2);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  iVar3 = FUN_100a3200(param_1);
  uVar4 = _GetRowBytes__9OffScreenFv(param_1);
  uVar4 = uVar4 & 0xffff;
  bVar1 = false;
  pcVar2 = (char *)((int)param_2[1] + iVar3 + uVar4 * (int)*param_2);
  pcVar7 = pcVar2;
  do {
    sVar5 = local_20;
    pcVar6 = pcVar7;
    do {
      if (*pcVar6 != '\0') {
        bVar1 = true;
      }
      pcVar6 = pcVar6 + uVar4;
      sVar5 = sVar5 + 1;
    } while ((!bVar1) && (sVar5 < local_1c));
    if (bVar1) break;
    pcVar7 = pcVar7 + 1;
    local_1e = local_1e + 1;
  } while (local_1e < local_1a);
  bVar1 = false;
  pcVar7 = pcVar2 + ((int)param_2[3] - (int)param_2[1]) + -1;
  do {
    sVar5 = local_20;
    pcVar6 = pcVar7;
    do {
      if (*pcVar6 != '\0') {
        bVar1 = true;
      }
      pcVar6 = pcVar6 + uVar4;
      sVar5 = sVar5 + 1;
    } while ((!bVar1) && (sVar5 < local_1c));
    if (bVar1) break;
    pcVar7 = pcVar7 + -1;
    local_1a = local_1a + -1;
  } while (local_1e < local_1a);
  bVar1 = false;
  pcVar7 = pcVar2 + local_1e;
  do {
    sVar5 = local_1e;
    pcVar6 = pcVar7;
    do {
      if (*pcVar6 != '\0') {
        bVar1 = true;
      }
      pcVar6 = pcVar6 + 1;
      sVar5 = sVar5 + 1;
    } while ((!bVar1) && (sVar5 < local_1a));
    if (bVar1) break;
    pcVar7 = pcVar7 + uVar4;
    local_20 = local_20 + 1;
  } while (local_20 < local_1c);
  bVar1 = false;
  pcVar2 = pcVar2 + (int)local_1e + uVar4 * (((int)param_2[2] - (int)*param_2) + -1);
  do {
    sVar5 = local_1e;
    pcVar7 = pcVar2;
    do {
      if (*pcVar7 != '\0') {
        bVar1 = true;
      }
      pcVar7 = pcVar7 + 1;
      sVar5 = sVar5 + 1;
    } while ((!bVar1) && (sVar5 < local_1a));
    if (bVar1) break;
    pcVar2 = pcVar2 + -uVar4;
    local_1c = local_1c + -1;
  } while (local_20 < local_1c);
  *param_2 = local_20;
  param_2[1] = local_1e;
  param_2[2] = local_1c;
  param_2[3] = local_1a;
  return;
}


// ==== .FlattenPort__8OffWorldFv @ 100569d0 ====

undefined8 .debug::_FlattenPort__8OffWorldFv(int param_1)

{
  ushort uVar1;
  uint uVar2;
  undefined2 uVar6;
  undefined8 uVar3;
  int iVar5;
  longlong lVar4;
  int iVar7;
  longlong lVar8;
  undefined8 uVar9;
  uint local_4c;
  
  uVar9 = 0;
  if ((*(int *)(param_1 + 0x16) == 0) && (*(int *)(param_1 + 0x8a) != 0)) {
    uVar6 = _GetRowBytes__9OffScreenFv();
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar3 = FUN_100a3200(param_1);
    uVar1 = *(ushort *)(param_1 + 0x14);
    iVar7 = (int)*(short *)(param_1 + 0x68) - (int)*(short *)(param_1 + 100);
    uVar2 = iVar7 * (((int)(short)uVar1 >> 3) + (uint)((short)uVar1 < 0 && (uVar1 & 7) != 0));
    *(short *)(param_1 + 0x1a) = (short)uVar2;
    lVar8 = (longlong)*(short *)(param_1 + 0x66) - (longlong)*(short *)(param_1 + 0x62);
    iVar5 = .glue::NewHandle((longlong)(int)lVar8 * (longlong)(int)(uVar2 & 0xffff));
    *(int *)(param_1 + 0x16) = iVar5;
    if (iVar5 == 0) {
      uVar9 = .glue::MemError();
      _ErrorTerminate((short)uVar9,(ulonglong)local_4c + 0x94);
    }
    else {
      .glue::HLock();
      uVar1 = *(ushort *)(param_1 + 0x14);
      lVar4 = (longlong)iVar7 *
              (longlong)
              (int)(((int)(short)uVar1 >> 3) + (uint)((short)uVar1 < 0 && (uVar1 & 7) != 0));
      _PixMapCopy__FiiiPUciiiPUc
                (lVar4,lVar8,uVar6,uVar3,lVar4,lVar8,*(undefined2 *)(param_1 + 0x1a),
                 **(undefined4 **)(param_1 + 0x16));
      .glue::HUnlock(*(undefined4 *)(param_1 + 0x16));
      _DisposeGWorld__8OffWorldFv(param_1);
    }
  }
  return uVar9;
}


// ==== .EraseToColor__8OffWorldFP4RectP8RGBColor @ 10056b30 ====

void .debug::_EraseToColor__8OffWorldFP4RectP8RGBColor
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  .glue::GetPortPixMap(*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  FUN_100a3200(param_1);
  _GetRowBytes__9OffScreenFv(param_1);
  .glue::Color2Index(param_3);
  return;
}


// ==== .BindTexture__8OffWorldFs @ 10056be0 ====

void .debug::_BindTexture__8OffWorldFs(void)

{
  return;
}


// ==== .GetTextureCoords__8OffWorldFsPfPfPfPf @ 10056c10 ====

void .debug::_GetTextureCoords__8OffWorldFsPfPfPfPf(void)

{
  return;
}


// ==== .DisposeGWorld__8OffWorldFv @ 10056c50 ====

void .debug::_DisposeGWorld__8OffWorldFv(int param_1)

{
  int iVar1;
  int local_3c;
  
  if (*(int *)(param_1 + 0x8a) != 0) {
    if ((*(int *)(param_1 + 0x90) == 0) && (iVar1 = .glue::GetGWorldPixMap(), iVar1 != 0)) {
      .glue::UnlockPixels();
    }
    .glue::DisposeGWorld(*(undefined4 *)(param_1 + 0x8a));
    *(undefined4 *)(param_1 + 0x8a) = 0;
    *(undefined4 *)(param_1 + 0xc) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0;
    if (*(int *)(param_1 + 0x90) != 0) {
      if (*(char *)(param_1 + 0x94) == '\0') {
        FUN_1009d7d0();
      }
      else {
        _ReleasePatch__5QuiltFPv(*(undefined4 *)(local_3c + 0x5890));
      }
      *(undefined4 *)(param_1 + 0x90) = 0;
    }
  }
  return;
}


// ==== .MakeOffScreen__8OffWorldFP15OpaqueWindowPtrP4RectPvUs @ 10056d30 ====

undefined8
.debug::_MakeOffScreen__8OffWorldFP15OpaqueWindowPtrP4RectPvUs
          (int param_1,undefined8 param_2,undefined2 *param_3,undefined8 param_4,undefined2 param_5)

{
  undefined8 uVar1;
  undefined4 uVar3;
  undefined8 uVar2;
  
  *(undefined2 *)(param_1 + 0x62) = *param_3;
  *(undefined2 *)(param_1 + 100) = param_3[1];
  *(undefined2 *)(param_1 + 0x66) = param_3[2];
  *(undefined2 *)(param_1 + 0x68) = param_3[3];
  uVar1 = .glue::NewGWorldFromPtr
                    (param_1 + 0x8a,*(undefined2 *)(param_1 + 0x14),param_3,0,0,0,param_4,param_5);
  if ((short)uVar1 == 0) {
    *(int *)(param_1 + 0x90) = (int)param_4;
    *(undefined1 *)(param_1 + 0x94) = 1;
    *(undefined4 *)(param_1 + 0xc) = *(undefined4 *)(param_1 + 0x8a);
    uVar3 = .glue::GetGWorldDevice(*(undefined4 *)(param_1 + 0x8a));
    *(undefined4 *)(param_1 + 0x10) = uVar3;
    uVar2 = .glue::GetWindowPort(param_2);
    _MatchColors__9OffScreenFP13OpaqueGrafPtr(param_1,uVar2);
  }
  return uVar1;
}
