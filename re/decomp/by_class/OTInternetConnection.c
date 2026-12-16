// ==== .__ct__20OTInternetConnectionFv @ 10024160 ====

undefined4 * .debug::___ct__20OTInternetConnectionFv(undefined4 *param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined4 uVar3;
  
  ppuVar2 = &_toc;
  ___ct__13NetConnectionFv();
  *param_1 = ppuVar2 + -0x967;
  *(undefined2 *)(param_1 + 1) = 0x74;
  *(undefined4 *)((int)param_1 + 0x266) = 0;
  param_1[6] = 0;
  *(undefined1 *)((int)param_1 + 0x26a) = 0;
  FUN_1009dc40((int)param_1 + 0x1e,0,0x228);
  FUN_1009dc40((int)param_1 + 0x29e,0,0x5ed);
  FUN_1009dc40((int)param_1 + 0x88b,0,0xbb9);
  FUN_1009dc40(param_1 + 0xa3,0,0x10);
  FUN_1009dc40(param_1 + 0x9b,0,0x10);
  FUN_1009dc40(param_1 + 0x9f,0,0x10);
  puVar1 = ppuVar2[-0x1e17];
  param_1[5] = 0x578;
  *(undefined1 *)(param_1 + 7) = 0;
  *(undefined2 *)(param_1 + 0xa7) = 0;
  uVar3 = .glue::NewOTNotifyUPP(puVar1);
  param_1[0x511] = uVar3;
  return param_1;
}


// ==== .__dt__20OTInternetConnectionFv @ 10024290 ====

undefined4 * .debug::___dt__20OTInternetConnectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100afe34;
    if (*(int *)((int)param_1 + 0x266) != 0) {
      _otq_destroy__FP5otq_t();
      *(undefined4 *)((int)param_1 + 0x266) = 0;
    }
    if (param_1[0x511] != 0) {
      .glue::DisposeOTNotifyUPP();
    }
    ___dt__13NetConnectionFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeNetNode__20OTInternetConnectionFv @ 10024360 ====

longlong .debug::_MakeNetNode__20OTInternetConnectionFv(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x286);
  if (lVar1 != 0) {
    ___ct__6IPNodeFv();
  }
  return lVar1;
}


// ==== .HasConnectionFailed__20OTInternetConnectionFv @ 100243e0 ====

undefined8 .debug::_HasConnectionFailed__20OTInternetConnectionFv(void)

{
  return 0;
}


// ==== .Shutdown__20OTInternetConnectionFv @ 10024430 ====

undefined8 .debug::_Shutdown__20OTInternetConnectionFv(int param_1)

{
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  FUN_100a3200();
  if (*(char *)(param_1 + 0x26a) != '\0') {
    if (*(int *)(param_1 + 0x18) != 0) {
      _CloseTheEndpoint__20OTInternetConnectionFP9TEndpoint(param_1);
      *(undefined4 *)(param_1 + 0x18) = 0;
    }
    *(undefined1 *)(param_1 + 0x26a) = 0;
  }
  if (*(int *)(param_1 + 0x266) != 0) {
    _otq_destroy__FP5otq_t();
    *(undefined4 *)(param_1 + 0x266) = 0;
  }
  return 0;
}


// ==== .CloseConnection__20OTInternetConnectionFUc @ 10024500 ====

undefined8 .debug::_CloseConnection__20OTInternetConnectionFUc(int param_1)

{
  *(undefined1 *)(param_1 + 0xd) = 0;
  if (*(char *)(param_1 + 0xc) != '\0') {
    *(undefined1 *)(param_1 + 0xc) = 0;
  }
  *(undefined4 *)(param_1 + 0x270) = 0;
  *(undefined2 *)(param_1 + 0x26e) = 0;
  *(undefined2 *)(param_1 + 0x27e) = 0;
  *(undefined4 *)(param_1 + 0x280) = 0;
  if (*(int *)(param_1 + 0x266) != 0) {
    _otq_clear__FP5otq_t();
  }
  return 0;
}


// ==== .CloseTheEndpoint__20OTInternetConnectionFP9TEndpoint @ 100245a0 ====

undefined8
.debug::_CloseTheEndpoint__20OTInternetConnectionFP9TEndpoint(undefined8 param_1,undefined8 param_2)

{
  .glue::OTSetSynchronous(param_2);
  .glue::OTRemoveNotifier(param_2);
  .glue::OTUnbind(param_2);
  .glue::OTCloseProvider(param_2);
  return 0;
}


// ==== .AdvertiseService__20OTInternetConnectionFPUcPUcUc @ 10024650 ====

undefined8
.debug::_AdvertiseService__20OTInternetConnectionFPUcPUcUc
          (int param_1,byte *param_2,byte *param_3,char param_4)

{
  undefined **ppuVar1;
  ulonglong uVar2;
  undefined4 uVar3;
  ushort uVar4;
  
  ppuVar1 = &_toc;
  if ((param_4 != '\0') && (uVar2 = _ConnectToGameLister__20OTInternetConnectionFv(), uVar2 != 0)) {
    *(undefined **)(param_1 + 0x1448) = ppuVar1[0x159a];
    *(undefined2 *)(param_1 + 0x1450) = 2;
    if (ppuVar1[0x14ba] == (undefined *)0x0) {
      *(undefined4 *)(param_1 + 0x144c) = 0xffffffff;
    }
    else {
      uVar3 = _GetSerialIndex__8GDCPrefsFv();
      *(undefined4 *)(param_1 + 0x144c) = uVar3;
    }
    uVar4 = (ushort)*param_2;
    if (0x3f < *param_2) {
      uVar4 = 0x3f;
    }
    FUN_100a0720(param_1 + 0x1452,param_2,(longlong)(short)uVar4 + 1);
    uVar4 = (ushort)*param_3;
    if (0x3f < *param_3) {
      uVar4 = 0x3f;
    }
    FUN_100a0720(param_1 + 0x1492,param_3,(longlong)(short)uVar4 + 1);
    _SendData__7NetGameFP13NetConnectionUcPc(ppuVar1[0x14fd],uVar2,0xd,param_1 + 0x1448);
    *(undefined1 *)(param_1 + 0xe) = 1;
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    FUN_100a3200(uVar2);
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(uVar2,0);
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(uVar2,1);
    }
  }
  return 0;
}


// ==== .GetNextMessageHeader__20OTInternetConnectionFP16NetMessageHeader @ 10024810 ====

undefined8
.debug::_GetNextMessageHeader__20OTInternetConnectionFP16NetMessageHeader
          (int param_1,undefined1 *param_2)

{
  undefined8 uVar1;
  
  param_2[1] = 0;
  if (*(char *)(param_1 + 0x11) == '\0') {
    uVar1 = _otq_get__FP5otq_tPUcUl(*(undefined4 *)(param_1 + 0x266),param_2,4);
    *(undefined1 *)(param_1 + 0x10) = *param_2;
    *(undefined1 *)(param_1 + 0x11) = param_2[1];
    *(undefined1 *)(param_1 + 0x12) = param_2[2];
    *(undefined1 *)(param_1 + 0x13) = param_2[3];
  }
  else {
    uVar1 = 0;
    *param_2 = *(undefined1 *)(param_1 + 0x10);
    param_2[1] = *(undefined1 *)(param_1 + 0x11);
    param_2[2] = *(undefined1 *)(param_1 + 0x12);
    param_2[3] = *(undefined1 *)(param_1 + 0x13);
  }
  return uVar1;
}


// ==== .OpenSocket__20OTInternetConnectionFv @ 10024910 ====

undefined2 .debug::_OpenSocket__20OTInternetConnectionFv(int param_1)

{
  int iVar1;
  longlong lVar2;
  undefined1 local_20 [32];
  
  lVar2 = 0;
  if (*(char *)(param_1 + 0x26a) == '\0') {
    if (*(int *)(param_1 + 0x1444) == 0) {
      _ErrorCodeAlert(0,&DAT_100afe98);
    }
    lVar2 = .glue::OTInstallNotifier
                      (*(undefined4 *)(param_1 + 0x18),*(undefined4 *)(param_1 + 0x1444),param_1);
    if (lVar2 == 0) {
      iVar1 = .glue::OTGetEndpointState(*(undefined4 *)(param_1 + 0x18));
      if (iVar1 == 1) {
        lVar2 = .glue::OTBind(*(undefined4 *)(param_1 + 0x18),local_20,0);
        if ((lVar2 == 0) &&
           (lVar2 = .glue::OTSetAsynchronous(*(undefined4 *)(param_1 + 0x18)), lVar2 == 0)) {
          lVar2 = .glue::OTDontAckSends(*(undefined4 *)(param_1 + 0x18));
          *(undefined1 *)(param_1 + 0x26a) = 1;
        }
      }
    }
    if ((int)lVar2 != 0) {
      _ErrorCodeAlert(lVar2,s_OTNotifyUPP_is_NULL__There_was_a_100afe99 + 0x14);
    }
  }
  return (short)lVar2;
}


// ==== .ReadData__20OTInternetConnectionFPcl @ 10024a60 ====

void .debug::_ReadData__20OTInternetConnectionFPcl(int param_1)

{
  short sVar1;
  
  sVar1 = _otq_get__FP5otq_tPUcUl(*(undefined4 *)(param_1 + 0x266));
  if (sVar1 == 0) {
    *(undefined1 *)(param_1 + 0x11) = 0;
  }
  return;
}


// ==== .WriteBuffer__20OTInternetConnectionFPUcUl @ 10024ae0 ====

undefined2 .debug::_WriteBuffer__20OTInternetConnectionFPUcUl(int param_1)

{
  int iVar1;
  int iVar2;
  undefined1 local_40 [64];
  
  if (*(int *)(param_1 + 0x270) == 0) {
    if (*(int *)(param_1 + 0x280) == 0) {
      return 0;
    }
    *(undefined2 *)(param_1 + 0x26c) = *(undefined2 *)(param_1 + 0x27c);
    *(undefined2 *)(param_1 + 0x26e) = *(undefined2 *)(param_1 + 0x27e);
    *(undefined4 *)(param_1 + 0x270) = *(undefined4 *)(param_1 + 0x280);
    *(undefined8 *)(param_1 + 0x274) = *(undefined8 *)(param_1 + 0x284);
  }
  do {
    iVar1 = .glue::OTSndUData(*(undefined4 *)(param_1 + 0x18),local_40);
    if ((iVar1 == -0xc56) && (iVar2 = .glue::OTLook(*(undefined4 *)(param_1 + 0x18)), iVar2 == 0x40)
       ) {
      _HandleErrorUDERR__FP9TEndpoint(*(undefined4 *)(param_1 + 0x18));
      iVar1 = 0x29a;
    }
  } while (iVar1 == 0x29a);
  return (short)iVar1;
}


// ==== .WriteData__20OTInternetConnectionFP16NetMessageHeaderPc @ 10024c10 ====

undefined2
.debug::_WriteData__20OTInternetConnectionFP16NetMessageHeaderPc
          (int param_1,undefined1 *param_2,undefined8 param_3)

{
  undefined1 uVar1;
  int iVar3;
  int iVar4;
  undefined8 uVar2;
  uint local_6c;
  undefined1 local_40 [64];
  
  uVar1 = *param_2;
  if (*(int *)(param_1 + 0x270) == 0) {
    if (*(int *)(param_1 + 0x280) == 0) {
      return 0;
    }
    *(undefined2 *)(param_1 + 0x26c) = *(undefined2 *)(param_1 + 0x27c);
    *(undefined2 *)(param_1 + 0x26e) = *(undefined2 *)(param_1 + 0x27e);
    *(undefined4 *)(param_1 + 0x270) = *(undefined4 *)(param_1 + 0x280);
    *(undefined8 *)(param_1 + 0x274) = *(undefined8 *)(param_1 + 0x284);
  }
  FUN_1009d960(param_1 + 0x88b,param_2,4);
  FUN_1009d960(param_1 + 0x88f,param_3,uVar1);
  do {
    iVar3 = .glue::OTSndUData(*(undefined4 *)(param_1 + 0x18),local_40);
    if ((iVar3 == -0xc56) && (iVar4 = .glue::OTLook(*(undefined4 *)(param_1 + 0x18)), iVar4 == 0x40)
       ) {
      _HandleErrorUDERR__FP9TEndpoint(*(undefined4 *)(param_1 + 0x18));
      iVar3 = 0x29a;
    }
  } while (iVar3 == 0x29a);
  if (iVar3 != 0) {
    uVar2 = .glue::OTGetEndpointState(*(undefined4 *)(param_1 + 0x18));
    _ErrorCodeAlert(uVar2,(ulonglong)local_6c - 0x24fb);
  }
  return (short)iVar3;
}


// ==== .RequestConnectionTo__20OTInternetConnectionFPUcP7NetNode @ 10024db0 ====

undefined8 .debug::_RequestConnectionTo__20OTInternetConnectionFPUcP7NetNode(undefined8 param_1)

{
  _SetConnectionOpen__13NetConnectionFUc(param_1,1);
  return 0;
}


// ==== .StartListening__20OTInternetConnectionFv @ 10024e30 ====

undefined8 .debug::_StartListening__20OTInternetConnectionFv(int param_1)

{
  *(undefined1 *)(param_1 + 0x1c) = 1;
  return 0;
}


// ==== .GetBuffer__20OTInternetConnectionFv @ 10024e80 ====

longlong .debug::_GetBuffer__20OTInternetConnectionFv(longlong param_1)

{
  return param_1 + 0x29e;
}


// ==== .IsListening__20OTInternetConnectionFv @ 10024ec0 ====

undefined1 .debug::_IsListening__20OTInternetConnectionFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x1c);
}


// ==== .GetRecievedAddressPtr__20OTInternetConnectionFv @ 10024f00 ====

longlong .debug::_GetRecievedAddressPtr__20OTInternetConnectionFv(longlong param_1)

{
  return param_1 + 0x27c;
}


// ==== .StopListening__20OTInternetConnectionFv @ 10024f50 ====

undefined8 .debug::_StopListening__20OTInternetConnectionFv(int param_1)

{
  *(undefined1 *)(param_1 + 0x1c) = 0;
  return 0;
}


// ==== .GetQueue__20OTInternetConnectionFv @ 10024fa0 ====

undefined4 .debug::_GetQueue__20OTInternetConnectionFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x266);
}


// ==== .DrawDebugInfo__20OTInternetConnectionFP6Window @ 10024fe0 ====

void .debug::_DrawDebugInfo__20OTInternetConnectionFP6Window(int param_1,undefined8 param_2)

{
  undefined1 auStack_110 [272];
  
  FUN_100a05e0(auStack_110,s__s____04x___08x_100aff0b,s_Rcv__Port__Host_100aff1b,
               *(undefined2 *)(param_1 + 0x27e),*(undefined4 *)(param_1 + 0x280));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  FUN_100a05e0(auStack_110,s__s____04x___08x_100aff0b,s_Snd__Port__Host_100aff2b,
               *(undefined2 *)(param_1 + 0x26e),*(undefined4 *)(param_1 + 0x270));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}


// ==== .SetSocket__20OTInternetConnectionFUs @ 100250c0 ====

void .debug::_SetSocket__20OTInternetConnectionFUs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x29c) = param_2;
  return;
}


// ==== .Init__20OTInternetConnectionFv @ 10025100 ====

undefined2 .debug::_Init__20OTInternetConnectionFv(int param_1)

{
  undefined4 uVar2;
  undefined8 uVar1;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  longlong lVar7;
  uint local_4c;
  undefined1 local_20 [2];
  undefined2 uStack_1e;
  
  uStack_1e = 0;
  if (*(int *)(param_1 + 0x266) == 0) {
    uVar2 = _otq_create__Fv();
    *(undefined4 *)(param_1 + 0x266) = uVar2;
  }
  .glue::OTInetGetInterfaceInfo(param_1 + 0x1e,0xffffffffffffffff);
  .glue::OTInitInetAddress
            (param_1 + 0x28c,*(undefined2 *)(param_1 + 0x29c),*(undefined4 *)(param_1 + 0x1e));
  if (*(int *)(param_1 + 0x18) == 0) {
    uVar1 = .glue::OTCreateConfiguration((ulonglong)local_4c - 0x2495);
    uVar2 = .glue::OTOpenEndpointInContext(uVar1,0,0,local_20,0);
    *(undefined4 *)(param_1 + 0x18) = uVar2;
    uStack_1e = .glue::OTGetEndpointInfo(*(undefined4 *)(param_1 + 0x18),param_1 + 0x246);
  }
  if (DAT_100b7a38 == 0) {
    DAT_100b7a38 = *(int *)(param_1 + 0x1e);
    lVar7 = 0x20;
    puVar5 = (undefined4 *)0x100b7a5c;
    puVar3 = (undefined4 *)(param_1 + 0x42);
    uRam100b7a3c = *(undefined4 *)(param_1 + 0x22);
    uRam100b7a40 = *(undefined4 *)(param_1 + 0x26);
    uRam100b7a44 = *(undefined4 *)(param_1 + 0x2a);
    uRam100b7a48 = *(undefined4 *)(param_1 + 0x2e);
    uRam100b7a4c = *(undefined2 *)(param_1 + 0x32);
    uRam100b7a4e = *(undefined2 *)(param_1 + 0x34);
    uRam100b7a50 = *(undefined4 *)(param_1 + 0x36);
    uRam100b7a54 = *(undefined4 *)(param_1 + 0x3a);
    uRam100b7a58 = *(undefined8 *)(param_1 + 0x3e);
    do {
      puVar4 = puVar3 + 1;
      puVar3 = puVar3 + 2;
      uVar2 = *puVar3;
      puVar5[1] = *puVar4;
      puVar5 = puVar5 + 2;
      *puVar5 = uVar2;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    uRam100b7b60 = *(undefined4 *)(param_1 + 0x146);
    lVar7 = 0x1f;
    puVar3 = (undefined4 *)0x100b7b60;
    puVar5 = (undefined4 *)(param_1 + 0x146);
    do {
      puVar4 = puVar5;
      puVar6 = puVar3;
      uVar2 = puVar4[2];
      puVar6[1] = puVar4[1];
      puVar6[2] = uVar2;
      lVar7 = lVar7 + -1;
      puVar3 = puVar6 + 2;
      puVar5 = puVar4 + 2;
    } while (lVar7 != 0);
    puVar6[3] = puVar4[3];
  }
  return uStack_1e;
}


// ==== .ConnectToGameLister__20OTInternetConnectionFv @ 100252d0 ====

ulonglong .debug::_ConnectToGameLister__20OTInternetConnectionFv(void)

{
  short sVar1;
  ulonglong uVar2;
  char local_240 [256];
  undefined1 auStack_140 [256];
  undefined4 local_40;
  
  uVar2 = 0;
  sVar1 = 0;
  .glue::GetIndString(local_240,4000,1);
  if (local_240[0] != '\0') {
    _p2cstr(local_240);
    .glue::OTSetSynchronous(DAT_100b77c8);
    .glue::OTInetStringToAddress(DAT_100b77c8,local_240,auStack_140);
    .glue::OTSetAsynchronous(DAT_100b77c8);
    uVar2 = FUN_1009c350(0x14d2);
    if (uVar2 != 0) {
      ___ct__20OTInternetConnectionFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
      _SetSocket__20OTInternetConnectionFUs(uVar2,0xcac2);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      sVar1 = FUN_100a3200(uVar2);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      if ((sVar1 == 0) && (sVar1 = FUN_100a3200(uVar2), sVar1 == 0)) {
        .glue::OTInitInetAddress(uVar2 + 0x26c,0xcac2,local_40);
      }
    }
  }
  if ((sVar1 != 0) && ((uVar2 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(uVar2,1);
    uVar2 = 0;
  }
  return uVar2;
}


// ==== .UnAdvertiseService__20OTInternetConnectionFv @ 10025470 ====

undefined8 .debug::_UnAdvertiseService__20OTInternetConnectionFv(int param_1)

{
  ulonglong uVar1;
  ulonglong uVar2;
  
  if ((*(char *)(param_1 + 0xe) != '\0') &&
     (uVar1 = _DirectConnectToGameLister__20OTInternetConnectionFv(), uVar1 != 0)) {
    _SendData__7NetGameFP13NetConnectionUcPc(DAT_100b77c4,uVar1,0xe,param_1 + 0x1448);
    *(undefined1 *)(param_1 + 0xe) = 0;
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    FUN_100a3200(uVar1);
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(uVar1,0);
    uVar2 = _GetDirectConnection__7NetGameFv(DAT_100b77c4);
    if (((uVar1 & 0xffffffff) != (uVar2 & 0xffffffff)) && ((uVar1 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(uVar1,1);
    }
  }
  return 0;
}


// ==== .DirectConnectToGameLister__20OTInternetConnectionFv @ 10025590 ====

longlong .debug::_DirectConnectToGameLister__20OTInternetConnectionFv(void)

{
  longlong lVar1;
  int local_26c;
  char local_240 [256];
  undefined1 auStack_140 [256];
  undefined4 local_40;
  
  lVar1 = 0;
  .glue::GetIndString(local_240,4000,1);
  if (local_240[0] != '\0') {
    _p2cstr(local_240);
    .glue::OTSetSynchronous(DAT_100b77c8);
    .glue::OTInetStringToAddress(DAT_100b77c8,local_240,auStack_140);
    .glue::OTSetAsynchronous(DAT_100b77c8);
    lVar1 = _GetDirectConnection__7NetGameFv(*(undefined4 *)(local_26c + 0x53f4));
    if (lVar1 != 0) {
      .glue::OTInitInetAddress(lVar1 + 0x26c,0xcac2,local_40);
    }
  }
  return lVar1;
}
