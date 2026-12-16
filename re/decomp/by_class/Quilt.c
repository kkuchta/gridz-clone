// ==== .__ct__5QuiltFv @ 10048b40 ====

undefined4 * .debug::___ct__5QuiltFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__8DataFileFv();
  *param_1 = ppuVar1 + -0x20e;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  *(undefined1 *)(param_1 + 0x19) = 0;
  *(undefined1 *)((int)param_1 + 0x65) = 1;
  return param_1;
}


// ==== .__dt__5QuiltFv @ 10048bc0 ====

undefined4 * .debug::___dt__5QuiltFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b1b98;
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200();
    ___dt__8DataFileFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetPath__5QuiltFPUc @ 10048c60 ====

undefined8 .debug::_SetPath__5QuiltFPUc(undefined8 param_1)

{
  _MakeFileSpec__8DataFileFPUcP6FSSpecP6FSSpec(param_1,&DAT_100b7d48,0);
  return 0;
}


// ==== .GetPatch__5QuiltFUlUlPUcUcPUl @ 10048cc0 ====

undefined4
.debug::_GetPatch__5QuiltFUlUlPUcUcPUl
          (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,char param_5,
          undefined4 *param_6)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  short sVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  if (*(int *)(param_1 + 0x58) != 0) {
    lVar3 = _FindPatch__5QuiltFUlUlPUc();
    if ((lVar3 + 0x10000U & 0xffffffff) == 0xffff) {
      if (param_5 != '\0') {
        _ErrorTerminate(param_2,&DAT_100b1bcf);
      }
    }
    else {
      _BumpCursor();
      sVar4 = _ReadPatch__5QuiltFUl(param_1,lVar3);
      if (sVar4 == 0) {
        iVar2 = (int)lVar3 * 0x3c;
        iVar1 = *(int *)(param_1 + 0x58) + iVar2;
        *(short *)(iVar1 + 0x18) = *(short *)(iVar1 + 0x18) + 1;
        iVar2 = *(int *)(param_1 + 0x58) + iVar2;
        uVar5 = *(undefined4 *)(iVar2 + 0x10);
        if (param_6 != (undefined4 *)0x0) {
          *param_6 = *(undefined4 *)(iVar2 + 8);
        }
      }
      else if (param_5 != '\0') {
        _ErrorTerminate(param_2,&DAT_100b1bb0);
      }
    }
  }
  return uVar5;
}


// ==== .OpenQuilt__5QuiltFPUc @ 10048de0 ====

undefined8 .debug::_OpenQuilt__5QuiltFPUc(longlong param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  uVar1 = .glue::FSMakeFSSpec(DAT_100b7d48,DAT_100b7d4a,param_2,param_1 + 0xc);
  if ((short)uVar1 == 0) {
    uVar1 = _OpenFile__8DataFileFs(param_1,1);
    if ((short)uVar1 == 0) {
      uVar1 = _ReadQuiltDir__5QuiltFv(param_1);
      if ((short)uVar1 != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(param_1);
      }
    }
  }
  return uVar1;
}


// ==== .CloseFile__5QuiltFv @ 10048eb0 ====

void .debug::_CloseFile__5QuiltFv(int param_1)

{
  if (*(int *)(param_1 + 0x54) != 0) {
    _WriteQuilt__5QuiltFv();
    _ReleasePatches__5QuiltFv(param_1);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x54));
    .glue::DisposeHandle(*(undefined4 *)(param_1 + 0x54));
    *(undefined4 *)(param_1 + 0x54) = 0;
    *(undefined4 *)(param_1 + 0x58) = 0;
  }
  _CloseFile__8DataFileFv(param_1);
  return;
}


// ==== .ReleasePatches__5QuiltFv @ 10048f50 ====

void .debug::_ReleasePatches__5QuiltFv(int param_1)

{
  uint uVar1;
  int iVar2;
  
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar2 = 0;
    for (uVar1 = 0; uVar1 < *(uint *)(param_1 + 0x5c); uVar1 = uVar1 + 1) {
      if (*(int *)(*(int *)(param_1 + 0x58) + iVar2 + 0x10) != 0) {
        .glue::DisposePtr();
        *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar2 + 0x10) = 0;
      }
      iVar2 = iVar2 + 0x3c;
    }
  }
  return;
}


// ==== .InitPatches__5QuiltFv @ 10049020 ====

void .debug::_InitPatches__5QuiltFv(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  if (*(int *)(param_1 + 0x58) == 0) {
    return;
  }
  iVar4 = 0;
  for (uVar5 = 0; uVar5 < *(uint *)(param_1 + 0x5c); uVar5 = uVar5 + 1) {
    iVar1 = iVar4 + 0x14;
    *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar4 + 0x10) = 0;
    iVar2 = iVar4 + 0x18;
    iVar3 = iVar4 + 0x1a;
    iVar4 = iVar4 + 0x3c;
    *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar1) = 0;
    *(undefined2 *)(*(int *)(param_1 + 0x58) + iVar2) = 0;
    *(undefined1 *)(*(int *)(param_1 + 0x58) + iVar3) = 0;
  }
  return;
}


// ==== .FindPatchInMemory__5QuiltFPv @ 100490c0 ====

longlong .debug::_FindPatchInMemory__5QuiltFPv(int param_1,int param_2)

{
  ulonglong uVar1;
  longlong lVar2;
  int iVar3;
  
  if (*(int *)(param_1 + 0x58) != 0) {
    lVar2 = 0;
    iVar3 = 0;
    for (uVar1 = (ulonglong)*(uint *)(param_1 + 0x5c); uVar1 != 0; uVar1 = uVar1 - 1) {
      if (*(int *)(*(int *)(param_1 + 0x58) + iVar3 + 0x10) == param_2) {
        return lVar2;
      }
      iVar3 = iVar3 + 0x3c;
      lVar2 = lVar2 + 1;
    }
  }
  return -1;
}


// ==== .ReleasePatch__5QuiltFPv @ 10049140 ====

void .debug::_ReleasePatch__5QuiltFPv(int param_1)

{
  int iVar1;
  undefined **ppuVar2;
  int iVar3;
  
  ppuVar2 = &_toc;
  iVar3 = _FindPatchInMemory__5QuiltFPv();
  if (iVar3 != -1) {
    iVar3 = iVar3 * 0x3c;
    iVar1 = *(int *)(param_1 + 0x58) + iVar3;
    *(short *)(iVar1 + 0x18) = *(short *)(iVar1 + 0x18) + -1;
    iVar1 = *(int *)(param_1 + 0x58) + iVar3;
    if (*(short *)(iVar1 + 0x18) < 1) {
      *(undefined2 *)(iVar1 + 0x18) = 0;
      iVar1 = *(int *)(param_1 + 0x58) + iVar3;
      if (*(int *)(iVar1 + 0xc) != -1) {
        ppuVar2[0x165c] = ppuVar2[0x165c] + -*(int *)(iVar1 + 8);
        .glue::DisposePtr(*(undefined4 *)(*(int *)(param_1 + 0x58) + iVar3 + 0x10));
        *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar3 + 0x10) = 0;
      }
    }
  }
  return;
}


// ==== .FindPatch__5QuiltFUlUlPUc @ 10049230 ====

ulonglong .debug::_FindPatch__5QuiltFUlUlPUc(int param_1,int param_2,int param_3,char *param_4)

{
  int *piVar1;
  char cVar2;
  ulonglong uVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar4 = 0;
    for (uVar3 = 0; (uVar3 & 0xffffffff) < (ulonglong)*(uint *)(param_1 + 0x5c); uVar3 = uVar3 + 1)
    {
      piVar1 = (int *)(*(int *)(param_1 + 0x58) + iVar4);
      if (param_2 == *piVar1) {
        if (param_3 == 0) {
          cVar2 = .glue::EqualString((int)piVar1 + 0x1b,param_4,0,0);
          if (cVar2 != '\0') {
            return uVar3;
          }
        }
        else if (param_3 == piVar1[1]) {
          if (*param_4 == '\0') {
            return uVar3;
          }
          cVar2 = .glue::EqualString((int)piVar1 + 0x1b,param_4,0,0);
          if (cVar2 != '\0') {
            return uVar3;
          }
        }
      }
      iVar4 = iVar4 + 0x3c;
    }
  }
  return 0xffffffffffffffff;
}


// ==== .ReadQuilt__5QuiltFv @ 10049350 ====

undefined8 .debug::_ReadQuilt__5QuiltFv(int param_1)

{
  undefined8 uVar1;
  ulonglong uVar2;
  int iVar3;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar3 = 0;
    for (uVar2 = 0; (uVar2 & 0xffffffff) < (ulonglong)*(uint *)(param_1 + 0x5c); uVar2 = uVar2 + 1)
    {
      if (*(int *)(*(int *)(param_1 + 0x58) + iVar3 + 0x10) == 0) {
        uVar1 = _ReadPatch__5QuiltFUl(param_1,uVar2);
        if ((short)uVar1 != 0) {
          return uVar1;
        }
        *(short *)(*(int *)(param_1 + 0x58) + iVar3 + 0x18) =
             *(short *)(*(int *)(param_1 + 0x58) + iVar3 + 0x18) + 1;
      }
      iVar3 = iVar3 + 0x3c;
    }
  }
  return uVar1;
}


// ==== .ReadPatch__5QuiltFUl @ 10049420 ====

undefined8 .debug::_ReadPatch__5QuiltFUl(int param_1,int param_2)

{
  int iVar3;
  longlong lVar1;
  undefined8 uVar2;
  int iVar4;
  undefined8 uVar5;
  int local_7c;
  byte local_50;
  undefined1 local_4c [4];
  undefined1 auStack_48 [16];
  undefined1 auStack_38 [56];
  
  uVar5 = 0;
  iVar4 = *(int *)(param_1 + 0x58);
  if (iVar4 != 0) {
    param_2 = param_2 * 0x3c;
    iVar3 = iVar4 + param_2;
    if (*(int *)(iVar3 + 0x10) == 0) {
      if (*(int *)(iVar3 + 0xc) == -1) {
        uVar5 = 0xffffffffffffff40;
      }
      else {
        while (0 < DAT_100b7d44) {
          .glue::WaitNextEvent(0,auStack_48,2,0);
        }
        uVar5 = .glue::SetFPos(*(undefined2 *)(param_1 + 0x52),1,
                               *(undefined4 *)(*(int *)(param_1 + 0x58) + param_2 + 0xc));
        if ((short)uVar5 == 0) {
          iVar4 = *(int *)(*(int *)(param_1 + 0x58) + param_2 + 8);
          lVar1 = .glue::NewPtr();
          if (lVar1 == 0) {
            uVar5 = .glue::MemError();
            _ErrorTerminate((short)uVar5,&DAT_100b1c0d);
          }
          else {
            uVar5 = .glue::FSRead(*(undefined2 *)(param_1 + 0x52),local_4c,lVar1);
            if ((short)uVar5 == 0) {
              *(int *)(*(int *)(param_1 + 0x58) + param_2 + 0x10) = (int)lVar1;
            }
            else {
              _ErrorTerminate((short)uVar5,&DAT_100b1be8);
              .glue::DisposePtr(lVar1);
            }
            *(int *)(local_7c + 0x5970) = *(int *)(local_7c + 0x5970) + iVar4;
          }
        }
        else {
          _ErrorTerminate((short)uVar5,&DAT_100b1c3e);
        }
      }
    }
    else {
      local_50 = *(byte *)(iVar3 + 0x1a);
      while ((local_50 & 2) != 0) {
        .glue::WaitNextEvent(0,auStack_38,2,0);
        iVar4 = *(int *)(param_1 + 0x58);
        local_50 = *(byte *)(param_2 + iVar4 + 0x1a);
      }
      if (*(int *)(iVar4 + param_2 + 0x14) != 0) {
        uVar2 = .glue::RecoverHandle();
        .glue::HUnlock();
        .glue::DisposeHandle(uVar2);
        *(undefined4 *)(*(int *)(param_1 + 0x58) + param_2 + 0x14) = 0;
      }
    }
  }
  return uVar5;
}


// ==== .Purge__5QuiltFv @ 10049650 ====

void .debug::_Purge__5QuiltFv(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar3 = 0;
    for (uVar2 = 0; uVar2 < *(uint *)(param_1 + 0x5c); uVar2 = uVar2 + 1) {
      iVar1 = *(int *)(param_1 + 0x58) + iVar3;
      if ((*(int *)(iVar1 + 0x10) != 0) && (*(short *)(iVar1 + 0x18) < 1)) {
        .glue::DisposePtr();
        *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar3 + 0x10) = 0;
        *(undefined2 *)(*(int *)(param_1 + 0x58) + iVar3 + 0x18) = 0;
      }
      iVar3 = iVar3 + 0x3c;
    }
  }
  return;
}


// ==== .AddPatch__5QuiltFUlUlPUcPvUl @ 10049720 ====

undefined8
.debug::_AddPatch__5QuiltFUlUlPUcPvUl
          (int param_1,undefined4 param_2,undefined4 param_3,undefined8 param_4,undefined8 param_5,
          undefined8 param_6)

{
  int iVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  
  uVar3 = 0xffffffffffffffff;
  if (*(char *)(param_1 + 0x65) != '\0') {
    return 0;
  }
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar1 = _FindPatch__5QuiltFUlUlPUc();
    if (iVar1 != -1) {
      iVar1 = *(int *)(param_1 + 0x58) + iVar1 * 0x3c;
      if (*(int *)(iVar1 + 0xc) != -1) {
        return 0;
      }
      if (*(int *)(iVar1 + 0x10) == 0) {
        uVar3 = _ReplacePatch__5QuiltFPvUlUl(param_1,param_5,param_6);
        return uVar3;
      }
      return 0;
    }
    if (*(uint *)(param_1 + 0x60) <= *(uint *)(param_1 + 0x5c)) {
      .glue::HUnlock(*(undefined4 *)(param_1 + 0x54));
      .glue::SetHandleSize
                (*(undefined4 *)(param_1 + 0x54),
                 ((ulonglong)*(uint *)(param_1 + 0x60) + 0x32) * 0x3c);
      .glue::MoveHHi(*(undefined4 *)(param_1 + 0x54));
      .glue::HLock(*(undefined4 *)(param_1 + 0x54));
      uVar3 = .glue::MemError();
      if ((short)uVar3 != 0) {
        _ErrorCodeAlert((short)uVar3,&DAT_100b1c5b);
        return uVar3;
      }
      *(undefined4 *)(param_1 + 0x58) = **(undefined4 **)(param_1 + 0x54);
      *(int *)(param_1 + 0x60) = *(int *)(param_1 + 0x60) + 0x32;
    }
    uVar2 = .glue::NewPtr(param_6);
    *(undefined4 *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 0x10) = uVar2;
    iVar1 = *(int *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 0x10);
    if (iVar1 == 0) {
      uVar3 = .glue::MemError();
      _ErrorCodeAlert((short)uVar3,&DAT_100b1c8d);
      return uVar3;
    }
    FUN_1009d960(iVar1,param_5,param_6);
    *(undefined4 *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c) = param_2;
    *(undefined4 *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 4) = param_3;
    *(int *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 8) = (int)param_6;
    *(undefined4 *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 0xc) = 0xffffffff;
    *(undefined2 *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 0x18) = 1;
    *(undefined1 *)(*(int *)(param_1 + 0x58) + *(int *)(param_1 + 0x5c) * 0x3c + 0x1a) = 0;
    _PL_strcpy((ulonglong)*(uint *)(param_1 + 0x58) +
               (ulonglong)*(uint *)(param_1 + 0x5c) * 0x3c + 0x1b,param_4);
    *(undefined1 *)(param_1 + 100) = 1;
    *(int *)(param_1 + 0x5c) = *(int *)(param_1 + 0x5c) + 1;
  }
  return uVar3;
}


// ==== .WriteQuilt__5QuiltFv @ 100499d0 ====

undefined8 .debug::_WriteQuilt__5QuiltFv(int param_1)

{
  int iVar1;
  undefined8 uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined1 local_30 [48];
  
  uVar2 = 0xffffffffffffffff;
  if (*(char *)(param_1 + 0x65) == '\0') {
    if (((*(int *)(param_1 + 0x58) != 0) && (*(char *)(param_1 + 100) != '\0')) &&
       (uVar2 = _ReadQuilt__5QuiltFv(), (short)uVar2 == 0)) {
      iVar4 = 0;
      .glue::SetEOF(*(undefined2 *)(param_1 + 0x52),0);
      .glue::SetFPos(*(undefined2 *)(param_1 + 0x52),1,0);
      uVar3 = 0;
      iVar5 = 0;
      while ((uVar3 < *(uint *)(param_1 + 0x5c) &&
             (uVar2 = .glue::FSWrite(*(undefined2 *)(param_1 + 0x52),local_30,
                                     *(undefined4 *)(*(int *)(param_1 + 0x58) + iVar5 + 0x10)),
             (short)uVar2 == 0))) {
        iVar1 = iVar5 + 8;
        *(int *)(*(int *)(param_1 + 0x58) + iVar5 + 0xc) = iVar4;
        iVar5 = iVar5 + 0x3c;
        uVar3 = uVar3 + 1;
        iVar4 = iVar4 + *(int *)(*(int *)(param_1 + 0x58) + iVar1);
      }
      _WriteQuiltDir__5QuiltFv(param_1);
      *(undefined1 *)(param_1 + 100) = 0;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== .ReadQuiltDir__5QuiltFv @ 10049b20 ====

undefined8 .debug::_ReadQuiltDir__5QuiltFv(int param_1)

{
  undefined4 uVar1;
  undefined8 uVar2;
  int iVar4;
  ulonglong uVar3;
  undefined8 uVar5;
  
  uVar5 = 0;
  uVar2 = .glue::FSpOpenResFile(param_1 + 0xc,1);
  if ((short)uVar2 == -1) {
    uVar5 = .glue::ResError();
  }
  else {
    iVar4 = .glue::GetResource(0x71446972,1000);
    *(int *)(param_1 + 0x54) = iVar4;
    if (iVar4 == 0) {
      uVar5 = .glue::ResError();
    }
    else {
      .glue::DetachResource();
      .glue::MoveHHi(*(undefined4 *)(param_1 + 0x54));
      .glue::HLock(*(undefined4 *)(param_1 + 0x54));
      .glue::CloseResFile(uVar2);
      *(undefined4 *)(param_1 + 0x58) = **(undefined4 **)(param_1 + 0x54);
      uVar3 = .glue::GetHandleSize(*(undefined4 *)(param_1 + 0x54));
      uVar1 = (undefined4)((uVar3 & 0xffffffff) / 0x3c);
      *(undefined4 *)(param_1 + 0x5c) = uVar1;
      *(undefined4 *)(param_1 + 0x60) = uVar1;
      _InitPatches__5QuiltFv(param_1);
    }
  }
  return uVar5;
}


// ==== .NewQuilt__5QuiltFPUc @ 10049c50 ====

undefined8 .debug::_NewQuilt__5QuiltFPUc(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  int iVar2;
  
  uVar1 = .glue::FSMakeFSSpec(DAT_100b7d48,DAT_100b7d4a,param_2,param_1 + 0xc);
  if ((short)uVar1 == -0x2b) {
    uVar1 = .glue::FSpCreate(param_1 + 0xc,0x4772647a,0x71754c54,0xffffffffffffffff);
    *(undefined1 *)(param_1 + 0x65) = 0;
  }
  if ((short)uVar1 == 0) {
    uVar1 = .glue::FSpOpenDF(param_1 + 0xc,3,param_1 + 0x52);
    if ((short)uVar1 == 0) {
      iVar2 = .glue::NewHandleClear(3000);
      *(int *)(param_1 + 0x54) = iVar2;
      if (iVar2 != 0) {
        .glue::MoveHHi();
        .glue::HLock(*(undefined4 *)(param_1 + 0x54));
        *(undefined4 *)(param_1 + 0x58) = **(undefined4 **)(param_1 + 0x54);
        *(undefined4 *)(param_1 + 0x5c) = 0;
        *(undefined4 *)(param_1 + 0x60) = 0x32;
      }
      *(undefined1 *)(param_1 + 100) = 1;
      .glue::SetEOF(*(undefined2 *)(param_1 + 0x52),0);
    }
  }
  return uVar1;
}


// ==== .WriteQuiltDir__5QuiltFv @ 10049d90 ====

void .debug::_WriteQuiltDir__5QuiltFv(int param_1)

{
  undefined8 uVar1;
  longlong lVar2;
  uint local_3c;
  
  if (*(char *)(param_1 + 0x65) == '\0') {
    uVar1 = .glue::FSpOpenResFile(param_1 + 0xc,3);
    if ((short)uVar1 == -1) {
      .glue::FSpCreateResFile(param_1 + 0xc,0x4772647a,0x71754c54,0xffffffffffffffff);
      uVar1 = .glue::FSpOpenResFile(param_1 + 0xc,3);
    }
    if (((short)uVar1 != -1) && (*(int *)(param_1 + 0x54) != 0)) {
      lVar2 = .glue::GetResource(0x71446972,1000);
      if (lVar2 != 0) {
        .glue::RemoveResource();
        .glue::DisposeHandle(lVar2);
      }
      .glue::HUnlock(*(undefined4 *)(param_1 + 0x54));
      .glue::SetHandleSize
                (*(undefined4 *)(param_1 + 0x54),(ulonglong)*(uint *)(param_1 + 0x5c) * 0x3c);
      .glue::AddResource(*(undefined4 *)(param_1 + 0x54),0x71446972,1000,(ulonglong)local_3c - 0x716
                        );
      .glue::WriteResource(*(undefined4 *)(param_1 + 0x54));
      .glue::DetachResource(*(undefined4 *)(param_1 + 0x54));
      .glue::MoveHHi(*(undefined4 *)(param_1 + 0x54));
      .glue::HLock(*(undefined4 *)(param_1 + 0x54));
      .glue::CloseResFile(uVar1);
      *(undefined4 *)(param_1 + 0x58) = **(undefined4 **)(param_1 + 0x54);
      *(undefined4 *)(param_1 + 0x60) = *(undefined4 *)(param_1 + 0x5c);
    }
  }
  return;
}


// ==== .ReplacePatch__5QuiltFPvUlUl @ 10049f30 ====

undefined8
.debug::_ReplacePatch__5QuiltFPvUlUl(int param_1,undefined8 param_2,undefined8 param_3,int param_4)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 uVar3;
  uint local_3c;
  
  if (*(char *)(param_1 + 0x65) == '\0') {
    param_4 = param_4 * 0x3c;
    uVar3 = .glue::NewPtr(param_3);
    *(undefined4 *)(*(int *)(param_1 + 0x58) + param_4 + 0x10) = uVar3;
    iVar1 = *(int *)(*(int *)(param_1 + 0x58) + param_4 + 0x10);
    if (iVar1 == 0) {
      uVar2 = .glue::MemError();
      _ErrorCodeAlert((short)uVar2,(ulonglong)local_3c - 0x743);
    }
    else {
      FUN_1009d960(iVar1,param_2,param_3);
      *(int *)(*(int *)(param_1 + 0x58) + param_4 + 8) = (int)param_3;
      uVar2 = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x58) + param_4 + 0xc) = 0xffffffff;
      *(undefined2 *)(*(int *)(param_1 + 0x58) + param_4 + 0x18) = 1;
      *(undefined1 *)(*(int *)(param_1 + 0x58) + param_4 + 0x1a) = 0;
      *(undefined1 *)(param_1 + 100) = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}


// ==== .CountPatches__5QuiltFUlPUc @ 1004a070 ====

longlong .debug::_CountPatches__5QuiltFUlPUc(int param_1,int param_2,char *param_3)

{
  int *piVar1;
  char cVar2;
  longlong lVar3;
  uint uVar4;
  int iVar5;
  
  lVar3 = 0;
  if (*(int *)(param_1 + 0x58) != 0) {
    iVar5 = 0;
    for (uVar4 = 0; uVar4 < *(uint *)(param_1 + 0x5c); uVar4 = uVar4 + 1) {
      piVar1 = (int *)(*(int *)(param_1 + 0x58) + iVar5);
      if (((param_2 == *piVar1) && (*param_3 != '\0')) &&
         (cVar2 = .glue::EqualString((int)piVar1 + 0x1b,param_3,0,0), cVar2 != '\0')) {
        lVar3 = lVar3 + 1;
      }
      iVar5 = iVar5 + 0x3c;
    }
  }
  return lVar3;
}
