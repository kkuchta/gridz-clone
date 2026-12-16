// ==== .__ct__18IPDirectConnectionFv @ 10023340 ====

int * .debug::___ct__18IPDirectConnectionFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__20OTInternetConnectionFv();
  *param_1 = (int)(ppuVar1 + -0x9c7);
  *(undefined2 *)(param_1 + 1) = 0x75;
  *(undefined4 *)((int)param_1 + 0x14d2) = 0;
  param_1[2] = 0x44524354;
  *(undefined2 *)(param_1 + 0xa7) = 0xcac2;
  return param_1;
}


// ==== .__dt__18IPDirectConnectionFv @ 100233e0 ====

undefined4 * .debug::___dt__18IPDirectConnectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100afcb4;
    *(undefined4 *)((int)param_1 + 0x14d2) = 0;
    ___dt__20OTInternetConnectionFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .JoinGame__18IPDirectConnectionFPUcPUcUc @ 10023480 ====

undefined8 .debug::_JoinGame__18IPDirectConnectionFPUcPUcUc(longlong param_1)

{
  int iVar2;
  char cVar3;
  undefined8 uVar1;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined1 auStack_250 [256];
  undefined1 auStack_150 [256];
  undefined4 local_50;
  
  uVar4 = 0;
  iVar2 = _GetNetGame__4GameFv(DAT_100b7720);
  if (iVar2 != 0) {
    _GetNetGame__4GameFv(DAT_100b7720);
    cVar3 = _IsGameRanger__7NetGameFv();
    if (cVar3 != '\0') {
      uVar5 = 1;
      uVar1 = FUN_100a0c70();
      FUN_100a0720(&DAT_100b78d0,uVar1,0x100);
      goto LAB_10023518;
    }
  }
  uVar5 = _DoHostListDialog(0);
  uVar5 = ((-uVar5 | uVar5) & 0xffffffff) >> 0x1f;
LAB_10023518:
  if (uVar5 == 0) {
    uVar4 = 0x333;
  }
  else if (DAT_100b78d0 != '\0') {
    FUN_100a0700(auStack_250,&DAT_100b78d0);
    .glue::OTSetSynchronous(DAT_100b77c8);
    uVar1 = .glue::OTInetStringToAddress(DAT_100b77c8,auStack_250,auStack_150);
    .glue::OTSetAsynchronous(DAT_100b77c8);
    if ((int)uVar1 == 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      uVar4 = FUN_100a3200(param_1);
      if ((short)uVar4 == 0) {
        .glue::OTInitInetAddress(param_1 + 0x26c,0xcac2,local_50);
      }
      else {
        _ErrorCodeAlert((short)uVar4,s__There_was_an_error_opening_the_s_100afd18);
      }
    }
    else {
      _ErrorCodeAlert(uVar1,s__There_was_an_error_opening_the_s_100afd18 + 0x27);
    }
  }
  return uVar4;
}


// ==== .GetListenConnection__18IPDirectConnectionFv @ 10023640 ====

undefined4 .debug::_GetListenConnection__18IPDirectConnectionFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x14d2);
}


// ==== .SetListenConnection__18IPDirectConnectionFP20OTInternetConnection @ 10023690 ====

void .debug::_SetListenConnection__18IPDirectConnectionFP20OTInternetConnection
               (int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0x14d2) = param_2;
  return;
}
