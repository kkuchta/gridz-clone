// ==== .__ct__8GDCPrefsFv @ 1000aa60 ====

undefined4 * .debug::___ct__8GDCPrefsFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__5LFileFv();
  *param_1 = ppuVar1 + -0xd6c;
  *(undefined4 *)((int)param_1 + 0x4e) = 0;
  return param_1;
}


// ==== .__dt__8GDCPrefsFv @ 1000aad0 ====

undefined4 * .debug::___dt__8GDCPrefsFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aee20;
    if (*(int *)((int)param_1 + 0x4e) != 0) {
      _WritePrefs__8GDCPrefsFv();
      .glue::HUnlock(*(undefined4 *)((int)param_1 + 0x4e));
      .glue::HPurge(*(undefined4 *)((int)param_1 + 0x4e));
      .glue::DisposeHandle(*(undefined4 *)((int)param_1 + 0x4e));
      *(undefined4 *)((int)param_1 + 0x4e) = 0;
    }
    ___dt__5LFileFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .CheckSerialNumber__8GDCPrefsFv @ 1000aba0 ====

undefined1 .debug::_CheckSerialNumber__8GDCPrefsFv(int param_1)

{
  int iVar1;
  undefined1 uVar2;
  
  uVar2 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    if ((*(char *)(**(int **)(param_1 + 0x4e) + 0x223) != '\0') &&
       ((iVar1 = _VerifySerialNumber(**(int **)(param_1 + 0x4e) + 0x202), iVar1 == -1 ||
        (iVar1 == 0x58)))) {
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x223) = 0;
    }
    uVar2 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x223);
    .glue::HUnlock();
  }
  return uVar2;
}


// ==== .ReadPrefs__8GDCPrefsFv @ 1000ac80 ====

undefined8 .debug::_ReadPrefs__8GDCPrefsFv(int param_1)

{
  undefined8 uVar1;
  int iVar4;
  undefined8 uVar2;
  char cVar7;
  longlong lVar3;
  uint uVar5;
  undefined2 uVar6;
  undefined1 auStack_170 [7];
  byte local_169;
  undefined2 local_160;
  undefined4 local_15e [17];
  char local_118 [280];
  
  uVar1 = .glue::FindFolder(0xffffffffffff8000,0x70726566,1,&local_160,local_15e);
  if ((short)uVar1 != 0) {
    return uVar1;
  }
  .glue::GetIndString(local_118,1000,1);
  if (local_118[0] == '\0') {
    _ErrorTerminate(0,&DAT_100aee58);
  }
  .glue::FSMakeFSSpec(local_160,local_15e[0],local_118,&local_160);
                    /* VCALL slot 0xc: InitFromItem | SetSpecifier */
  FUN_100a3200(param_1,&local_160);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  uVar1 = FUN_100a3200(param_1,3);
  if ((short)uVar1 == 0) {
    iVar4 = .glue::GetResource(0x53427072,1000);
    *(int *)(param_1 + 0x4e) = iVar4;
    if (iVar4 == 0) {
      uVar1 = .glue::ResError();
    }
    else {
      .glue::DetachResource();
      .glue::HNoPurge(*(undefined4 *)(param_1 + 0x4e));
      if ((*(short *)**(undefined4 **)(param_1 + 0x4e) != 9) ||
         (iVar4 = .glue::GetHandleSize(), iVar4 != 0x256)) {
        uVar2 = .glue::GetResource(0x53427072,1000);
        .glue::RemoveResource();
        .glue::HUnlock(uVar2);
        .glue::HPurge(uVar2);
        .glue::DisposeHandle(uVar2);
        .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
        .glue::HPurge(*(undefined4 *)(param_1 + 0x4e));
        .glue::DisposeHandle(*(undefined4 *)(param_1 + 0x4e));
        *(undefined4 *)(param_1 + 0x4e) = 0;
        _SetDefaultPrefs__8GDCPrefsFv(param_1);
      }
      .glue::GetKeys(auStack_170);
      *(byte *)(**(int **)(param_1 + 0x4e) + 0x224) = local_169 >> 2 & 1;
      cVar7 = _CheckMachineID();
      if (cVar7 == '\0') {
        *(byte *)(**(int **)(param_1 + 0x4e) + 0x204) =
             *(byte *)(**(int **)(param_1 + 0x4e) + 0x204) ^ 0x35;
      }
      iVar4 = .glue::Get1Resource(0x477a3135,0x19c);
      if (iVar4 == 0) {
        *(char *)(**(int **)(param_1 + 0x4e) + 0x206) =
             *(char *)(**(int **)(param_1 + 0x4e) + 0x206) + '\x17';
        lVar3 = .glue::NewHandle(10);
        if (lVar3 != 0) {
          .glue::AddResource(lVar3,0x477a3135,0x19c,&DAT_100aee84);
          .glue::WriteResource(lVar3);
        }
      }
    }
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200(param_1);
  }
  if (*(int *)(param_1 + 0x4e) != 0) {
    uVar5 = .glue::FreeMem();
    if (uVar5 < 0x2af800) {
      uVar6 = .glue::MemError();
      _ErrorTerminate(uVar6,&DAT_100aee8c);
    }
    else if (uVar5 < 0x36b000) {
      *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x22a) = 3;
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22f) = 1;
    }
    else if (uVar5 < 0x4e8400) {
      *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x22a) = 3;
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22f) = 1;
    }
    else if (uVar5 < 0x665800) {
      *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x22a) = 1;
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22f) = 1;
    }
    else {
      *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x22a) = 1;
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22f) = 0;
    }
  }
  return uVar1;
}


// ==== .Register__8GDCPrefsFPUcPUcPUc @ 1000b050 ====

void .debug::_Register__8GDCPrefsFPUcPUcPUc
               (int param_1,undefined8 param_2,undefined8 param_3,byte *param_4)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    _CopyPascalString((ulonglong)**(uint **)(param_1 + 0x4e) + 2,param_2);
    _CopyPascalString((ulonglong)**(uint **)(param_1 + 0x4e) + 0x102,param_3);
    for (sVar1 = 1; sVar1 <= (short)(ushort)*param_4; sVar1 = sVar1 + 1) {
      param_4[sVar1] = param_4[sVar1] ^ 0x53;
    }
    _CopyPascalString((ulonglong)**(uint **)(param_1 + 0x4e) + 0x202,param_4);
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x223) = 1;
    _CheckSerialNumber__8GDCPrefsFv(param_1);
  }
  return;
}


// ==== .DisplayRegistration__8GDCPrefsFPUc @ 1000b170 ====

void .debug::_DisplayRegistration__8GDCPrefsFPUc(int param_1,undefined8 param_2)

{
  byte bVar1;
  byte *pbVar2;
  byte *pbVar3;
  short sVar4;
  byte *pbVar5;
  undefined1 local_40;
  byte local_3f [63];
  
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    if (*(char *)(**(int **)(param_1 + 0x4e) + 0x223) == '\0') {
      .glue::ParamText(param_2,&DAT_100aeebc,&DAT_100aeec0,&DAT_100aeec4);
    }
    else {
      bVar1 = *(byte *)(**(int **)(param_1 + 0x4e) + 0x202);
      pbVar5 = local_3f;
      pbVar3 = pbVar5;
      for (sVar4 = 1; sVar4 <= (short)(ushort)bVar1; sVar4 = sVar4 + 1) {
        *pbVar3 = *(byte *)(**(int **)(param_1 + 0x4e) + sVar4 + 0x202) ^ 0x53;
        pbVar3 = pbVar3 + 1;
      }
      .glue::ParamText(param_2,(ulonglong)**(uint **)(param_1 + 0x4e) + 2,
                       (ulonglong)**(uint **)(param_1 + 0x4e) + 0x102,&local_40);
      pbVar3 = local_3f;
      for (sVar4 = 1; sVar4 <= (short)(ushort)bVar1; sVar4 = sVar4 + 1) {
        pbVar2 = pbVar3 + -1;
        pbVar3 = pbVar3 + 1;
        *pbVar5 = *pbVar5 + *pbVar2;
        pbVar5 = pbVar5 + 1;
      }
    }
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .SetDefaultPrefs__8GDCPrefsFv @ 1000b2e0 ====

void .debug::_SetDefaultPrefs__8GDCPrefsFv(int param_1)

{
  undefined4 uVar1;
  
  if (*(int *)(param_1 + 0x4e) == 0) {
    uVar1 = .glue::NewHandle(0x256);
    *(undefined4 *)(param_1 + 0x4e) = uVar1;
  }
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    *(undefined2 *)**(undefined4 **)(param_1 + 0x4e) = 9;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 2) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x102) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x202) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x223) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x225) = 1;
    *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x22a) = 3;
    *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x228) = 4;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x226) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22e) = 1;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22c) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22d) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x231) = 2;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22f) = 0;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x230) = 1;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x252) = 4;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x253) = 4;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x254) = 4;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
    _SetDefaultControls__8GDCPrefsFv(param_1);
  }
  return;
}


// ==== .InvalidateSerialNumber__8GDCPrefsFv @ 1000b470 ====

void .debug::_InvalidateSerialNumber__8GDCPrefsFv(int param_1)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    *(char *)(**(int **)(param_1 + 0x4e) + 0x205) =
         *(char *)(**(int **)(param_1 + 0x4e) + 0x205) + '7';
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x223) = 1;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .WritePrefs__8GDCPrefsFv @ 1000b520 ====

void .debug::_WritePrefs__8GDCPrefsFv(int param_1)

{
  short sVar3;
  undefined4 *puVar2;
  undefined8 uVar1;
  
  if (*(int *)(param_1 + 0x4e) != 0) {
    sVar3 = .glue::FSpOpenResFile(param_1 + 4,3);
    *(short *)(param_1 + 0x4c) = sVar3;
    if (sVar3 != -1) {
      puVar2 = (undefined4 *).glue::GetResource(0x53427072,1000);
      if (puVar2 == (undefined4 *)0x0) {
        .glue::AddResource(*(undefined4 *)(param_1 + 0x4e),0x53427072,1000,&DAT_100aeeea);
        .glue::WriteResource(*(undefined4 *)(param_1 + 0x4e));
        .glue::DetachResource(*(undefined4 *)(param_1 + 0x4e));
        .glue::HNoPurge(*(undefined4 *)(param_1 + 0x4e));
      }
      else {
        .glue::HUnlock();
        uVar1 = .glue::GetHandleSize(*(undefined4 *)(param_1 + 0x4e));
        .glue::SetHandleSize(puVar2,uVar1);
        sVar3 = .glue::MemError();
        if (sVar3 != 0) {
          _ErrorTerminate(sVar3,&DAT_100aeecf);
        }
        .glue::HLock(puVar2);
        .glue::HLock(*(undefined4 *)(param_1 + 0x4e));
        .glue::BlockMove(**(undefined4 **)(param_1 + 0x4e),*puVar2,0x256);
        .glue::HUnlock(puVar2);
        .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
        .glue::ChangedResource(puVar2);
        .glue::WriteResource(puVar2);
      }
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
      FUN_100a3200(param_1);
    }
  }
  return;
}


// ==== .CreatePrefs__8GDCPrefsFv @ 1000b6d0 ====

void .debug::_CreatePrefs__8GDCPrefsFv(undefined8 param_1)

{
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1,0x4772647a,0x70726566,0x12);
  _SetDefaultPrefs__8GDCPrefsFv(param_1);
  _WritePrefs__8GDCPrefsFv(param_1);
  return;
}


// ==== .OpenResourceFork__8GDCPrefsFs @ 1000b760 ====

undefined8 .debug::_OpenResourceFork__8GDCPrefsFs(int param_1,undefined1 param_2)

{
  short sVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  sVar1 = .glue::FSpOpenResFile(param_1 + 4,param_2);
  *(short *)(param_1 + 0x4c) = sVar1;
  if ((sVar1 == -1) && (uVar2 = .glue::ResError(), (short)uVar2 == -0x2b)) {
    _CreatePrefs__8GDCPrefsFv(param_1);
    sVar1 = .glue::FSpOpenResFile(param_1 + 4,param_2);
    *(short *)(param_1 + 0x4c) = sVar1;
    if (sVar1 == -1) {
      uVar2 = .glue::ResError();
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}


// ==== .GetHandle__8GDCPrefsFPUc @ 1000b850 ====

void .debug::_GetHandle__8GDCPrefsFPUc(int param_1,undefined8 param_2)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    _CopyPascalString(param_2,(ulonglong)**(uint **)(param_1 + 0x4e) + 0x102);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .GetUserName__8GDCPrefsFPUc @ 1000b8f0 ====

void .debug::_GetUserName__8GDCPrefsFPUc(int param_1,undefined8 param_2)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    _CopyPascalString(param_2,(ulonglong)**(uint **)(param_1 + 0x4e) + 2);
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .GetSerialIndex__8GDCPrefsFv @ 1000b990 ====

undefined8 .debug::_GetSerialIndex__8GDCPrefsFv(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0xffffffffffffffff;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    if (*(char *)(**(int **)(param_1 + 0x4e) + 0x223) != '\0') {
      uVar1 = _VerifySerialNumber(**(int **)(param_1 + 0x4e) + 0x202);
    }
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return uVar1;
}


// ==== .GetScreenMode__8GDCPrefsFv @ 1000ba40 ====

undefined8 .debug::_GetScreenMode__8GDCPrefsFv(int param_1)

{
  short sVar1;
  undefined8 uVar2;
  int local_3c;
  
  uVar2 = 4;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    sVar1 = *(short *)(**(int **)(param_1 + 0x4e) + 0x228);
    if (6 < sVar1) {
      sVar1 = 4;
    }
    if (sVar1 < 2) {
      sVar1 = 4;
    }
    uVar2 = _CheckScreenMode__6WindowFs(*(undefined4 *)(local_3c + 0x59c0),sVar1);
    *(short *)(**(int **)(param_1 + 0x4e) + 0x228) = (short)uVar2;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return uVar2;
}


// ==== .GetMemoryMode__8GDCPrefsFv @ 1000bb10 ====

short .debug::_GetMemoryMode__8GDCPrefsFv(int param_1)

{
  short sVar1;
  
  sVar1 = 1;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    sVar1 = *(short *)(**(int **)(param_1 + 0x4e) + 0x22a);
    if (3 < sVar1) {
      sVar1 = 1;
    }
    if (sVar1 < 1) {
      sVar1 = 1;
    }
    *(short *)(**(int **)(param_1 + 0x4e) + 0x22a) = sVar1;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return sVar1;
}


// ==== .SetScreenMode__8GDCPrefsFs @ 1000bbd0 ====

void .debug::_SetScreenMode__8GDCPrefsFs(int param_1,undefined2 param_2)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    *(undefined2 *)(**(int **)(param_1 + 0x4e) + 0x228) = param_2;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .GetInterlaceMode__8GDCPrefsFv @ 1000bc60 ====

undefined1 .debug::_GetInterlaceMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22c);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .GetExtraInterlaceMode__8GDCPrefsFv @ 1000bcf0 ====

undefined1 .debug::_GetExtraInterlaceMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22d);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .GetExtraCameraMode__8GDCPrefsFv @ 1000bd90 ====

undefined1 .debug::_GetExtraCameraMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22e);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .GetScaledResMode__8GDCPrefsFv @ 1000be30 ====

undefined1 .debug::_GetScaledResMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x22f);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .GetSoundMode__8GDCPrefsFv @ 1000bec0 ====

undefined1 .debug::_GetSoundMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x230);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .GetMusicMode__8GDCPrefsFv @ 1000bf50 ====

undefined1 .debug::_GetMusicMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x231);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .GetControls__8GDCPrefsFPUc @ 1000bfe0 ====

void .debug::_GetControls__8GDCPrefsFPUc(int param_1,int param_2)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    for (sVar1 = 0; sVar1 < 0x20; sVar1 = sVar1 + 8) {
      *(undefined1 *)(param_2 + sVar1) = *(undefined1 *)(**(int **)(param_1 + 0x4e) + sVar1 + 0x232)
      ;
      *(undefined1 *)(param_2 + (short)(sVar1 + 1)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 1) + 0x232);
      *(undefined1 *)(param_2 + (short)(sVar1 + 2)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 2) + 0x232);
      *(undefined1 *)(param_2 + (short)(sVar1 + 3)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 3) + 0x232);
      *(undefined1 *)(param_2 + (short)(sVar1 + 4)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 4) + 0x232);
      *(undefined1 *)(param_2 + (short)(sVar1 + 5)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 5) + 0x232);
      *(undefined1 *)(param_2 + (short)(sVar1 + 6)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 6) + 0x232);
      *(undefined1 *)(param_2 + (short)(sVar1 + 7)) =
           *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 7) + 0x232);
    }
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .GetTilePixelDoublingMode__8GDCPrefsFv @ 1000c160 ====

undefined1 .debug::_GetTilePixelDoublingMode__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x226);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .SetDefaultControls__8GDCPrefsFv @ 1000c200 ====

void .debug::_SetDefaultControls__8GDCPrefsFv(int param_1)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x232) = 0x12;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x233) = 0x13;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x234) = 0x14;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x235) = 0x15;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x236) = 0x17;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x237) = 0x16;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x238) = 0x1a;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x239) = 0x1c;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x23a) = 0x19;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x23b) = 0x1d;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x23c) = 0x7b;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x23d) = 0x7e;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x23e) = 0x7d;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x23f) = 0xb;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x240) = 0x7c;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x241) = 0xf;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x242) = 0x2d;
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x243) = 0x31;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .SetControls__8GDCPrefsFPUc @ 1000c3a0 ====

void .debug::_SetControls__8GDCPrefsFPUc(int param_1,int param_2)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    for (sVar1 = 0; sVar1 < 0x20; sVar1 = sVar1 + 8) {
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + sVar1 + 0x232) = *(undefined1 *)(param_2 + sVar1)
      ;
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 1) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 1));
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 2) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 2));
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 3) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 3));
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 4) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 4));
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 5) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 5));
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 6) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 6));
      *(undefined1 *)(**(int **)(param_1 + 0x4e) + (short)(sVar1 + 7) + 0x232) =
           *(undefined1 *)(param_2 + (short)(sVar1 + 7));
    }
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .SetEffectVolume__8GDCPrefsFUc @ 1000c520 ====

void .debug::_SetEffectVolume__8GDCPrefsFUc(int param_1,undefined1 param_2)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x252) = param_2;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .SetMidiVolume__8GDCPrefsFUc @ 1000c5b0 ====

void .debug::_SetMidiVolume__8GDCPrefsFUc(int param_1,undefined1 param_2)

{
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x253) = param_2;
    .glue::HUnlock(*(undefined4 *)(param_1 + 0x4e));
  }
  return;
}


// ==== .GetEffectVolume__8GDCPrefsFv @ 1000c640 ====

byte .debug::_GetEffectVolume__8GDCPrefsFv(int param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    bVar1 = *(byte *)(**(int **)(param_1 + 0x4e) + 0x252);
    .glue::HUnlock();
  }
  if (8 < bVar1) {
    bVar1 = 4;
  }
  return bVar1;
}


// ==== .GetMidiVolume__8GDCPrefsFv @ 1000c6e0 ====

undefined1 .debug::_GetMidiVolume__8GDCPrefsFv(int param_1)

{
  undefined1 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x4e) != 0) {
    .glue::HLock();
    uVar1 = *(undefined1 *)(**(int **)(param_1 + 0x4e) + 0x253);
    .glue::HUnlock();
  }
  return uVar1;
}


// ==== .AddHostToPrefs__8GDCPrefsFPUcPUc @ 1000c770 ====

/* WARNING: Removing unreachable block (ram,0x1000c818) */
/* WARNING: Removing unreachable block (ram,0x1000c7e4) */

void .debug::_AddHostToPrefs__8GDCPrefsFPUcPUc(undefined8 param_1,undefined8 param_2,byte *param_3)

{
  ushort uVar1;
  undefined1 local_20 [32];
  
  do {
    uVar1 = .glue::Unique1ID(0x53545220);
  } while (uVar1 < 0x3e9);
  .glue::PtrToHand(param_3,local_20,(ulonglong)*param_3 + 1);
  return;
}


// ==== .OpenIPPrefs__8GDCPrefsFv @ 1000c880 ====

void .debug::_OpenIPPrefs__8GDCPrefsFv(int param_1)

{
  short sVar2;
  undefined4 *puVar1;
  
  if (*(int *)(param_1 + 0x4e) != 0) {
    sVar2 = .glue::FSpOpenResFile(param_1 + 4,3);
    *(short *)(param_1 + 0x4c) = sVar2;
    if (sVar2 != -1) {
      puVar1 = (undefined4 *).glue::Get1Resource(0x67727a48,1000);
      if (puVar1 == (undefined4 *)0x0) {
        DAT_100b78d0 = 0;
      }
      else {
        .glue::HLock();
        FUN_1009d960(&DAT_100b78d0,(char *)*puVar1,(longlong)*(char *)*puVar1 + 1);
        .glue::HUnlock(puVar1);
      }
    }
  }
  return;
}


// ==== .CloseIPPrefs__8GDCPrefsFv @ 1000c970 ====

void .debug::_CloseIPPrefs__8GDCPrefsFv(int param_1)

{
  if ((*(int *)(param_1 + 0x4e) != 0) && (*(short *)(param_1 + 0x4c) != -1)) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200();
  }
  return;
}


// ==== .GetPref__8GDCPrefsFPUcPUl @ 1000c9e0 ====

undefined8 .debug::_GetPref__8GDCPrefsFPUcPUl(int param_1,undefined8 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0;
  *param_3 = 0;
  bVar1 = *(short *)(param_1 + 0x4c) == -1;
  if (bVar1) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(param_1,3);
  }
  if (*(short *)(param_1 + 0x4c) != -1) {
    .glue::UseResFile();
    puVar2 = (undefined4 *).glue::Get1NamedResource(0x554c4e47,param_2);
    if (puVar2 != (undefined4 *)0x0) {
      .glue::HLock();
      *param_3 = *(undefined4 *)*puVar2;
      .glue::HUnlock(puVar2);
      uVar3 = 1;
    }
  }
  if ((*(short *)(param_1 + 0x4c) != -1) && (bVar1)) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200(param_1);
  }
  return uVar3;
}


// ==== .SetPref__8GDCPrefsFPUcPUl @ 1000caf0 ====

undefined8 .debug::_SetPref__8GDCPrefsFPUcPUl(int param_1,undefined8 param_2,undefined4 *param_3)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined8 uVar3;
  
  uVar3 = 0;
  bVar1 = *(short *)(param_1 + 0x4c) == -1;
  if (bVar1) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(param_1,3);
  }
  if (*(short *)(param_1 + 0x4c) != -1) {
    .glue::UseResFile();
    puVar2 = (undefined4 *).glue::Get1NamedResource(0x554c4e47,param_2);
    if (puVar2 == (undefined4 *)0x0) {
      puVar2 = (undefined4 *).glue::NewHandle(4);
      if (puVar2 != (undefined4 *)0x0) {
        *(undefined4 *)*puVar2 = *param_3;
        uVar3 = .glue::UniqueID(0x554c4e47);
        .glue::AddResource(puVar2,0x554c4e47,uVar3,param_2);
        .glue::WriteResource(puVar2);
        .glue::UpdateResFile(*(undefined2 *)(param_1 + 0x4c));
        uVar3 = 1;
      }
    }
    else {
      *(undefined4 *)*puVar2 = *param_3;
      .glue::ChangedResource();
      .glue::WriteResource(puVar2);
      .glue::UpdateResFile(*(undefined2 *)(param_1 + 0x4c));
      uVar3 = 1;
    }
  }
  if ((*(short *)(param_1 + 0x4c) != -1) && (bVar1)) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    FUN_100a3200(param_1);
  }
  return uVar3;
}
