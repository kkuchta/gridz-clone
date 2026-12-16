// ==== .__ct__11SoundSystemFv @ 10011050 ====

undefined4 * .debug::___ct__11SoundSystemFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  
  puVar2 = PTR_DAT_100ab0f4;
  ppuVar3 = &_toc;
  ___ct__9GDCObjectFv();
  uVar1 = *(undefined4 *)puVar2;
  *param_1 = ppuVar3 + -0xc6e;
  *(undefined2 *)(param_1 + 1) = 0x86;
  *(undefined2 *)(param_1 + 3) = 0;
  *(undefined2 *)((int)param_1 + 0xe) = 0;
  *(undefined2 *)(param_1 + 4) = 0xffff;
  *(undefined1 *)((int)param_1 + 0x12) = 0;
  *(undefined1 *)((int)param_1 + 0x13) = 0;
  *(undefined1 *)(param_1 + 5) = 1;
  *(undefined1 *)((int)param_1 + 0x15) = 1;
  *(undefined1 *)((int)param_1 + 0x16) = 0;
  param_1[8] = uVar1;
  param_1[6] = uVar1;
  param_1[7] = uVar1;
  param_1[9] = uVar1;
  param_1[10] = uVar1;
  *(undefined4 *)((int)param_1 + 0x2e) = uVar1;
  *(undefined2 *)(param_1 + 0xd) = 0;
  *(undefined2 *)((int)param_1 + 0x36) = 0;
  param_1[0xf] = 0;
  param_1[0xe] = 0;
  *(undefined2 *)(param_1 + 0x12) = 4;
  *(undefined2 *)((int)param_1 + 0x4a) = 4;
  param_1[0x10] = 0x80;
  param_1[0x13] = 0;
  param_1[0x14] = 0;
  return param_1;
}


// ==== .__dt__11SoundSystemFv @ 10011140 ====

undefined4 * .debug::___dt__11SoundSystemFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s___main__could_not_install_VBL_co_100af1d0 + 0x48;
    if (*(short *)(param_1 + 4) != -1) {
      .glue::CloseResFile();
    }
    _EndSoundSystem__11SoundSystemFv(param_1);
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .StopMusic__11SoundSystemFv @ 100111f0 ====

undefined8 .debug::_StopMusic__11SoundSystemFv(int param_1)

{
  char cVar1;
  undefined1 auStack_20 [32];
  
  if (*(char *)(param_1 + 0x12) != '\0') {
    if (*(short *)(param_1 + 0xc) != 0) {
      _SetSongVolume__11SoundSystemFs(param_1,0);
      _SetLoopSongFlag__11SoundSystemFUc(param_1,0);
      _EndSong__11SoundSystemFv(param_1);
      _FreeSong__11SoundSystemFv(param_1);
      while( true ) {
        cVar1 = _IsSongDone__11SoundSystemFv(param_1);
        if (cVar1 != '\0') break;
        .glue::WaitNextEvent(0,auStack_20,10,0);
      }
      *(undefined2 *)(param_1 + 0xc) = 0;
    }
  }
  if (*(int *)(param_1 + 0x38) != 0) {
    .glue::HUnlock();
    .glue::HPurge(*(undefined4 *)(param_1 + 0x38));
    .glue::ReleaseResource(*(undefined4 *)(param_1 + 0x38));
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  if (*(int *)(param_1 + 0x3c) != 0) {
    .glue::HUnlock();
    .glue::HPurge(*(undefined4 *)(param_1 + 0x3c));
    .glue::ReleaseResource(*(undefined4 *)(param_1 + 0x3c));
    *(undefined4 *)(param_1 + 0x3c) = 0;
  }
  return 0;
}


// ==== .StartSoundSystem__11SoundSystemFv @ 10011340 ====

undefined8 .debug::_StartSoundSystem__11SoundSystemFv(int param_1)

{
  ulonglong uVar1;
  int iVar2;
  undefined8 uVar3;
  short sVar4;
  uint local_4c;
  undefined1 local_20 [32];
  
  uVar1 = ZEXT48(&_toc);
  uVar3 = 0;
  _CreateCollection__15KeyedCollectionFPP15KeyedCollectionl(param_1 + 0x50,0xc);
  sVar4 = 0;
  while( true ) {
    if (0xb < sVar4) break;
    iVar2 = .glue::NewPtr(0x424);
    uVar1 = (ulonglong)local_4c;
    if (iVar2 != 0) {
      FUN_1009dc40(iVar2,0,0x424);
      *(undefined2 *)(iVar2 + 0x1e) = 0x80;
      uVar3 = .glue::SndNewChannel(local_20,5,0,0);
      uVar1 = (ulonglong)local_4c;
      if ((short)uVar3 == 0) {
        _AddWithKey__15KeyedCollectionFlUl(*(undefined4 *)(param_1 + 0x50),iVar2,0x20202020);
      }
    }
    sVar4 = sVar4 + 1;
  }
  if ((short)uVar3 == 0) {
    *(undefined1 *)(param_1 + 0x12) = 1;
    _InitSoundVolumes__11SoundSystemFv(param_1);
  }
  else {
    _ErrorCodeAlert((short)uVar3,uVar1 - 0x3172);
  }
  return uVar3;
}


// ==== .EndSoundSystem__11SoundSystemFv @ 10011480 ====

undefined8 .debug::_EndSoundSystem__11SoundSystemFv(int param_1)

{
  if (*(char *)(param_1 + 0x12) != '\0') {
    _StopSoundSystem__11SoundSystemFv();
    _FinisSoundMusicSystem__11SoundSystemFv(param_1);
    *(undefined1 *)(param_1 + 0x12) = 0;
  }
  return 0;
}


// ==== .StopSoundSystem__11SoundSystemFv @ 10011510 ====

undefined8 .debug::_StopSoundSystem__11SoundSystemFv(undefined8 param_1)

{
  short sVar1;
  undefined1 auStack_20 [32];
  
  for (sVar1 = 0; sVar1 < 3; sVar1 = sVar1 + 1) {
    .glue::WaitNextEvent(0xffff,auStack_20,10,0);
  }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(param_1);
  _StopMusic__11SoundSystemFv(param_1);
  for (sVar1 = 0; sVar1 < 3; sVar1 = sVar1 + 1) {
    .glue::WaitNextEvent(0xffff,auStack_20,10,0);
  }
  return 0;
}


// ==== .StopSoundEffects__11SoundSystemFv @ 10011610 ====

undefined8 .debug::_StopSoundEffects__11SoundSystemFv(int param_1)

{
  if ((*(char *)(param_1 + 0x12) != '\0') && (*(char *)(param_1 + 0x13) != '\0')) {
    _EndAllSound__11SoundSystemFv();
    _ReleaseRegisteredSounds__11SoundSystemFv(param_1);
    *(undefined1 *)(param_1 + 0x13) = 0;
  }
  return 0;
}


// ==== .InitSoundSet__11SoundSystemFs @ 100116b0 ====

undefined8 .debug::_InitSoundSet__11SoundSystemFs(int param_1,undefined8 param_2)

{
  uint *puVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200();
  if (*(char *)(param_1 + 0x12) != '\0') {
    puVar1 = (uint *).glue::GetResource(0x536c7374,param_2);
    if (puVar1 == (uint *)0x0) {
      uVar2 = .glue::ResError();
    }
    else {
      .glue::HNoPurge();
      .glue::HLock(puVar1);
      uVar2 = _RegisterSounds__11SoundSystemFPsUc(param_1,(ulonglong)*puVar1 + 2,0);
      .glue::HPurge(puVar1);
      .glue::HUnlock(puVar1);
      .glue::ReleaseResource(puVar1);
      if ((short)uVar2 == 0) {
        *(undefined1 *)(param_1 + 0x13) = 1;
      }
    }
  }
  return uVar2;
}


// ==== .StartSoundEffect__11SoundSystemFs @ 100117d0 ====

undefined8 .debug::_StartSoundEffect__11SoundSystemFs(int param_1,undefined2 param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if ((*(char *)(param_1 + 0x12) != '\0') && (*(char *)(param_1 + 0x14) != '\0')) {
    if (*(char *)(param_1 + 0x13) == '\0') {
      _ErrorCodeAlert(param_2,&DAT_100af280);
    }
    else {
      uVar1 = _AdjustSoundID__11SoundSystemFs();
      uVar2 = _BeginSound__11SoundSystemFsl(param_1,uVar1,0);
      if ((short)uVar2 == 0) {
        *(short *)(param_1 + 0xe) = (short)uVar1;
        _ChangeSoundVolume__11SoundSystemFss(param_1,uVar1,(short)*(undefined4 *)(param_1 + 0x40));
      }
    }
  }
  return uVar2;
}


// ==== .StartLoopedSoundEffect__11SoundSystemFs @ 100118d0 ====

undefined8 .debug::_StartLoopedSoundEffect__11SoundSystemFs(int param_1,undefined2 param_2)

{
  if ((*(char *)(param_1 + 0x12) != '\0') && (*(char *)(param_1 + 0x14) != '\0')) {
    if (*(char *)(param_1 + 0x13) == '\0') {
      _ErrorCodeAlert(param_2,&DAT_100af2a5);
    }
    else {
      _AdjustSoundID__11SoundSystemFs();
    }
  }
  return 0;
}


// ==== .StopSoundEffect__11SoundSystemFs @ 10011970 ====

undefined8 .debug::_StopSoundEffect__11SoundSystemFs(int param_1,short param_2)

{
  undefined8 uVar1;
  
  if (*(char *)(param_1 + 0x12) != '\0') {
    if (*(char *)(param_1 + 0x14) != '\0') {
      if (param_2 == 0) {
        _ErrorCodeAlert(0,&DAT_100af2c9);
        _EndSoundEffects__11SoundSystemFv(param_1);
        *(undefined2 *)(param_1 + 0xe) = 0;
      }
      else {
        uVar1 = _AdjustSoundID__11SoundSystemFs();
        _EndSound__11SoundSystemFs(param_1,uVar1);
        if ((short)uVar1 == *(short *)(param_1 + 0xe)) {
          *(undefined2 *)(param_1 + 0xe) = 0;
        }
      }
    }
  }
  return 0;
}


// ==== .SetSoundVolume__11SoundSystemFss @ 10011a60 ====

void .debug::_SetSoundVolume__11SoundSystemFss(int param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  
  if ((*(char *)(param_1 + 0x12) != '\0') && (*(char *)(param_1 + 0x14) != '\0')) {
    uVar1 = _AdjustSoundID__11SoundSystemFs();
    _ChangeSoundVolume__11SoundSystemFss(param_1,uVar1,param_3);
  }
  return;
}


// ==== .IsSoundFinished__11SoundSystemFs @ 10011b00 ====

undefined8 .debug::_IsSoundFinished__11SoundSystemFs(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 1;
  if ((*(char *)(param_1 + 0x12) != '\0') && (*(char *)(param_1 + 0x14) != '\0')) {
    uVar1 = _AdjustSoundID__11SoundSystemFs();
    uVar1 = _IsThisSoundFXFinished__11SoundSystemFs(param_1,uVar1);
  }
  return uVar1;
}


// ==== .PossibleClosestThing__11SoundSystemFds @ 10011ba0 ====

void .debug::_PossibleClosestThing__11SoundSystemFds
               (double param_1,int param_2,undefined8 param_3,undefined8 param_4,short param_5)

{
  if (param_5 == 0x25) {
    if ((double)*(float *)PTR_DAT_100ab0f4 == (double)*(float *)(param_2 + 0x24)) {
      *(float *)(param_2 + 0x24) = (float)param_1;
      return;
    }
    if ((double)*(float *)(param_2 + 0x24) <= param_1) {
      return;
    }
    *(float *)(param_2 + 0x24) = (float)param_1;
    return;
  }
  if (param_5 < 0x25) {
    if (param_5 != 0x17) {
      return;
    }
    if ((double)*(float *)PTR_DAT_100ab0f4 == (double)*(float *)(param_2 + 0x18)) {
      *(float *)(param_2 + 0x18) = (float)param_1;
      return;
    }
    if ((double)*(float *)(param_2 + 0x18) <= param_1) {
      return;
    }
    *(float *)(param_2 + 0x18) = (float)param_1;
    return;
  }
  if (param_5 == 0x2a) {
    if ((double)*(float *)PTR_DAT_100ab0f4 == (double)*(float *)(param_2 + 0x20)) {
      *(float *)(param_2 + 0x20) = (float)param_1;
      return;
    }
    if ((double)*(float *)(param_2 + 0x20) <= param_1) {
      return;
    }
    *(float *)(param_2 + 0x20) = (float)param_1;
    return;
  }
  if (0x29 < param_5) {
    return;
  }
  if (param_5 < 0x29) {
    return;
  }
  if ((double)*(float *)PTR_DAT_100ab0f4 == (double)*(float *)(param_2 + 0x1c)) {
    *(float *)(param_2 + 0x1c) = (float)param_1;
    return;
  }
  if ((double)*(float *)(param_2 + 0x1c) <= param_1) {
    return;
  }
  *(float *)(param_2 + 0x1c) = (float)param_1;
  return;
}


// ==== .SetMainBase__11SoundSystemFs @ 10011cd0 ====

void .debug::_SetMainBase__11SoundSystemFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x34) = param_2;
  return;
}


// ==== .SetCurrentBase__11SoundSystemFs @ 10011d10 ====

void .debug::_SetCurrentBase__11SoundSystemFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x36) = param_2;
  return;
}


// ==== .AdjustSoundID__11SoundSystemFs @ 10011d50 ====

short .debug::_AdjustSoundID__11SoundSystemFs(int param_1,short param_2)

{
  return *(short *)(param_1 + 0x36) + (param_2 - *(short *)(param_1 + 0x34));
}


// ==== .OpenSoundFile__11SoundSystemFPUc @ 10011da0 ====

undefined8 .debug::_OpenSoundFile__11SoundSystemFPUc(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined2 uVar2;
  undefined1 uStack_160;
  undefined1 uStack_15f;
  undefined2 local_15e;
  undefined4 local_15c;
  undefined1 auStack_158 [72];
  undefined1 auStack_110 [272];
  
  if (*(short *)(param_1 + 0x10) != -1) {
    .glue::CloseResFile();
    *(undefined2 *)(param_1 + 0x10) = 0xffff;
  }
  uVar1 = .glue::HGetVol(auStack_110,&local_15e,&local_15c);
  if ((short)uVar1 == 0) {
    uVar1 = .glue::FSMakeFSSpec(local_15e,local_15c,param_2,auStack_158);
    if ((short)uVar1 == 0) {
      uVar1 = .glue::ResolveAliasFile(auStack_158,1,&uStack_160,&uStack_15f);
      if ((short)uVar1 == 0) {
        uVar2 = .glue::FSpOpenResFile(auStack_158,1);
        *(undefined2 *)(param_1 + 0x10) = uVar2;
      }
      else {
        _ErrorTerminate((short)uVar1,&DAT_100af2e1);
      }
    }
    else {
      _ErrorTerminate((short)uVar1,&DAT_100af2f9);
    }
  }
  else {
    _ErrorTerminate((short)uVar1,&DAT_100af318);
  }
  return uVar1;
}


// ==== .SetEffectVolume__11SoundSystemFs @ 10011f00 ====

void .debug::_SetEffectVolume__11SoundSystemFs(int param_1,short param_2)

{
  *(short *)(param_1 + 0x48) = param_2;
  *(int *)(param_1 + 0x40) = ((int)param_2 << 8) >> 3;
  return;
}


// ==== .SetMusicVolume__11SoundSystemFs @ 10011f50 ====

void .debug::_SetMusicVolume__11SoundSystemFs(int param_1,short param_2)

{
  *(short *)(param_1 + 0x4a) = param_2;
  _SetSongVolume__11SoundSystemFs(param_1,(short)(((int)param_2 << 8) >> 3));
  return;
}


// ==== .GetEffectLevel__11SoundSystemFv @ 10011fc0 ====

undefined2 .debug::_GetEffectLevel__11SoundSystemFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x48);
}


// ==== .InitSoundVolumes__11SoundSystemFv @ 10012000 ====

void .debug::_InitSoundVolumes__11SoundSystemFv(void)

{
  return;
}


// ==== .StartSoundEffectIfInScene__11SoundSystemFsP5Thing @ 10012040 ====

undefined8
.debug::_StartSoundEffectIfInScene__11SoundSystemFsP5Thing
          (undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  char cVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  if (((int)param_3 != 0) && (cVar1 = _IsInScene__5ThingFv(param_3), cVar1 != '\0')) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    uVar2 = FUN_100a3200(param_1,param_2);
  }
  return uVar2;
}


// ==== .PauseSoundSystem__11SoundSystemFv @ 10012100 ====

void .debug::_PauseSoundSystem__11SoundSystemFv(int param_1)

{
  if (*(char *)(param_1 + 0x16) == '\0') {
    *(undefined1 *)(param_1 + 0x16) = 1;
    return;
  }
  return;
}


// ==== .ResumeSoundSystem__11SoundSystemFv @ 10012150 ====

void .debug::_ResumeSoundSystem__11SoundSystemFv(int param_1)

{
  if (*(char *)(param_1 + 0x16) == '\0') {
    return;
  }
  *(undefined1 *)(param_1 + 0x16) = 0;
  return;
}


// ==== .RegisterSounds__11SoundSystemFPsUc @ 100121a0 ====

undefined8 .debug::_RegisterSounds__11SoundSystemFPsUc(int param_1,short *param_2)

{
  short sVar1;
  longlong lVar2;
  undefined2 uVar3;
  undefined8 uVar4;
  
  uVar4 = 0;
  _CreateCollection__15KeyedCollectionFPP15KeyedCollectionl(param_1 + 0x4c,0x32);
  sVar1 = *param_2;
  while( true ) {
    param_2 = param_2 + 1;
    if (sVar1 == 0) {
      return uVar4;
    }
    if ((short)uVar4 != 0) break;
    lVar2 = .glue::Get1Resource(0x736e6420,sVar1);
    if (lVar2 == 0) {
      uVar4 = .glue::ResError();
    }
    else {
      .glue::DetachResource();
      .glue::HUnlock(lVar2);
      .glue::MoveHHi(lVar2);
      .glue::HLock(lVar2);
      uVar3 = _AdjustSoundID__11SoundSystemFs(param_1,sVar1);
      _AddWithKey__15KeyedCollectionFlUl(*(undefined4 *)(param_1 + 0x4c),lVar2,uVar3);
    }
    sVar1 = *param_2;
  }
  return uVar4;
}


// ==== .ReleaseRegisteredSounds__11SoundSystemFv @ 100122c0 ====

void .debug::_ReleaseRegisteredSounds__11SoundSystemFv(int param_1)

{
  if (*(int *)(param_1 + 0x4c) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x4c),PTR_PTR_100aa9c0,0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
  }
  return;
}


// ==== .SetSongVolume__11SoundSystemFs @ 10012360 ====

void .debug::_SetSongVolume__11SoundSystemFs(void)

{
  return;
}


// ==== .SetLoopSongFlag__11SoundSystemFUc @ 100123a0 ====

void .debug::_SetLoopSongFlag__11SoundSystemFUc(void)

{
  return;
}


// ==== .EndSong__11SoundSystemFv @ 100123e0 ====

void .debug::_EndSong__11SoundSystemFv(void)

{
  return;
}


// ==== .FreeSong__11SoundSystemFv @ 10012410 ====

void .debug::_FreeSong__11SoundSystemFv(void)

{
  return;
}


// ==== .IsSongDone__11SoundSystemFv @ 10012440 ====

undefined8 .debug::_IsSongDone__11SoundSystemFv(void)

{
  return 1;
}


// ==== .FinisSoundMusicSystem__11SoundSystemFv @ 10012480 ====

void .debug::_FinisSoundMusicSystem__11SoundSystemFv(int param_1)

{
  if (*(int *)(param_1 + 0x50) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x50),PTR_PTR_100aa9bc,0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
    FUN_100a3200();
    if (*(int *)(param_1 + 0x50) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0x50),1);
    }
    *(undefined4 *)(param_1 + 0x50) = 0;
  }
  if (*(int *)(param_1 + 0x4c) != 0) {
    _ReleaseRegisteredSounds__11SoundSystemFv(param_1);
    if (*(int *)(param_1 + 0x4c) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0x4c),1);
    }
    *(undefined4 *)(param_1 + 0x4c) = 0;
  }
  return;
}


// ==== .EndAllSound__11SoundSystemFv @ 10012580 ====

void .debug::_EndAllSound__11SoundSystemFv(void)

{
  _EndSoundEffects__11SoundSystemFv();
  return;
}


// ==== .EndSoundEffects__11SoundSystemFv @ 100125e0 ====

void .debug::_EndSoundEffects__11SoundSystemFv(int param_1)

{
  if (*(int *)(param_1 + 0x50) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x50),PTR_PTR_100aa9b8,0);
  }
  return;
}


// ==== .ChangeSoundVolume__11SoundSystemFss @ 10012660 ====

void .debug::_ChangeSoundVolume__11SoundSystemFss(void)

{
  return;
}


// ==== .EndSound__11SoundSystemFs @ 100126a0 ====

/* WARNING: Removing unreachable block (ram,0x10012700) */

undefined8 .debug::_EndSound__11SoundSystemFs(int param_1)

{
  undefined2 uVar1;
  undefined1 local_20 [32];
  
  if (*(int *)(param_1 + 0x50) != 0) {
    uVar1 = _AdjustSoundID__11SoundSystemFs();
    _GetFromKey__15KeyedCollectionFUlPl(*(undefined4 *)(param_1 + 0x50),uVar1,local_20);
  }
  return 0;
}


// ==== .IsThisSoundFXFinished__11SoundSystemFs @ 10012750 ====

undefined8 .debug::_IsThisSoundFXFinished__11SoundSystemFs(void)

{
  return 1;
}


// ==== .BeginSound__11SoundSystemFsl @ 100127a0 ====

/* WARNING: Removing unreachable block (ram,0x1001280c) */
/* WARNING: Removing unreachable block (ram,0x10012818) */
/* WARNING: Removing unreachable block (ram,0x1001284c) */
/* WARNING: Removing unreachable block (ram,0x10012870) */

undefined8 .debug::_BeginSound__11SoundSystemFsl(int param_1)

{
  undefined2 uVar1;
  undefined8 unaff_r30;
  undefined1 local_20 [32];
  
  if (*(int *)(param_1 + 0x4c) != 0) {
    uVar1 = _AdjustSoundID__11SoundSystemFs();
    _GetFromKey__15KeyedCollectionFUlPl(*(undefined4 *)(param_1 + 0x4c),uVar1,local_20);
    unaff_r30 = 0xffffffffffffffd5;
  }
  return unaff_r30;
}


// ==== .DisposeTheSoundChannel__11SoundSystemFll @ 100128e0 ====

undefined8 .debug::_DisposeTheSoundChannel__11SoundSystemFll(longlong param_1)

{
  if (param_1 != 0) {
    .glue::SndDisposeChannel(param_1,1);
    .glue::DisposePtr(param_1);
  }
  return 0;
}


// ==== .StopTheSoundChannel__11SoundSystemFll @ 10012970 ====

undefined8 .debug::_StopTheSoundChannel__11SoundSystemFll(ulonglong param_1)

{
  undefined1 local_10 [16];
  
  if ((param_1 & 0xffffffff) != 0) {
    .glue::SndDoImmediate(param_1,local_10);
  }
  return 0;
}
