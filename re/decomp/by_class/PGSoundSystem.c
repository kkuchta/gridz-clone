// ==== .__ct__13PGSoundSystemFv @ 100129f0 ====

undefined4 * .debug::___ct__13PGSoundSystemFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__11SoundSystemFv();
  *param_1 = ppuVar1 + -0xc20;
  *(undefined2 *)(param_1 + 0x15) = 0;
  *(undefined1 *)((int)param_1 + 0x56) = 0;
  *(undefined1 *)((int)param_1 + 0x57) = 1;
  return param_1;
}


// ==== .__dt__13PGSoundSystemFv @ 10012a70 ====

undefined4 * .debug::___dt__13PGSoundSystemFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100af350;
    ___dt__11SoundSystemFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .StartBackgroundSound__13PGSoundSystemFv @ 10012b00 ====

void .debug::_StartBackgroundSound__13PGSoundSystemFv(int param_1)

{
  if (*(char *)(param_1 + 0x56) == '\0') {
    if (*(short *)(param_1 + 0x54) != 0) {
      _StartLoopedSoundEffect__11SoundSystemFs();
      _SetSoundVolume__11SoundSystemFss
                (param_1,*(undefined2 *)(param_1 + 0x54),(short)(*(int *)(param_1 + 0x40) >> 1));
      *(undefined1 *)(param_1 + 0x56) = 1;
    }
  }
  return;
}


// ==== .InitSoundSet__13PGSoundSystemFs @ 10012bb0 ====

undefined8 .debug::_InitSoundSet__13PGSoundSystemFs(int param_1,undefined8 param_2)

{
  undefined2 uVar1;
  ulonglong uVar2;
  uint *puVar3;
  short sVar4;
  undefined8 uVar5;
  uint local_4c;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  
  uVar5 = 0;
  local_20 = *(undefined4 *)PTR_s_qIqJqKqLqMqN__100ab0fc;
  local_1c = *(undefined4 *)(PTR_s_qIqJqKqLqMqN__100ab0fc + 4);
  local_18 = *(undefined4 *)(PTR_s_qIqJqKqLqMqN__100ab0fc + 8);
  FUN_100a3200();
  if (*(char *)(param_1 + 0x12) != '\0') {
    puVar3 = (uint *).glue::GetResource(0x536c7374,param_2);
    if (puVar3 == (uint *)0x0) {
      uVar5 = .glue::ResError();
    }
    else {
      .glue::HNoPurge();
      .glue::HLock(puVar3);
      uVar2 = (ulonglong)local_4c;
      if (*(short *)(*puVar3 + 2) == -2) {
        sVar4 = _GetRandom(6);
        uVar1 = *(undefined2 *)((int)&local_20 + sVar4 * 2);
        *(undefined2 *)(param_1 + 0x54) = uVar1;
        *(undefined2 *)(*puVar3 + 2) = uVar1;
      }
      else {
        *(undefined2 *)(param_1 + 0x54) = 0;
      }
      uVar5 = _RegisterSounds__11SoundSystemFPsUc(param_1,(ulonglong)*puVar3 + 2,0);
      sVar4 = (short)uVar5;
      if (sVar4 != 0) {
        _ErrorTerminate(sVar4,uVar2 - 0x3058);
      }
      .glue::HPurge(puVar3);
      .glue::HUnlock(puVar3);
      .glue::ReleaseResource(puVar3);
      if (sVar4 == 0) {
        *(undefined1 *)(param_1 + 0x13) = 1;
      }
    }
  }
  return uVar5;
}


// ==== .StopSoundEffects__13PGSoundSystemFv @ 10012d50 ====

undefined8 .debug::_StopSoundEffects__13PGSoundSystemFv(int param_1)

{
  _StopSoundEffects__11SoundSystemFv();
  *(undefined1 *)(param_1 + 0x56) = 0;
  *(undefined2 *)(param_1 + 0x54) = 0;
  return 0;
}


// ==== .SetHackerSoundState__13PGSoundSystemFUc @ 10012dd0 ====

void .debug::_SetHackerSoundState__13PGSoundSystemFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x57) = param_2;
  return;
}


// ==== .StartSoundEffect__13PGSoundSystemFs @ 10012e20 ====

undefined8 .debug::_StartSoundEffect__13PGSoundSystemFs(int param_1,short param_2)

{
  undefined8 uVar1;
  bool bVar2;
  
  bVar2 = true;
  uVar1 = 0;
  if ((*(char *)(param_1 + 0x57) == '\0') && (param_2 == 0x698d)) {
    bVar2 = false;
  }
  if (bVar2) {
    uVar1 = _StartSoundEffect__11SoundSystemFs();
  }
  return uVar1;
}
