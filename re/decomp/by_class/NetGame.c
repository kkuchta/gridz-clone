// ==== .__ct__7NetGameFv @ 10015510 ====

int * .debug::___ct__7NetGameFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = (int)(ppuVar1 + -0xbf5);
  *(undefined2 *)(param_1 + 1) = 0x79;
  *(undefined1 *)(param_1 + 3) = 0;
  *(undefined1 *)((int)param_1 + 0xd) = 1;
  *(undefined1 *)((int)param_1 + 0xe) = 1;
  *(undefined1 *)((int)param_1 + 0xf) = 0;
  *(undefined2 *)(param_1 + 0xd5) = 0xffff;
  param_1[0xc4] = 0;
  param_1[0xc5] = 0;
  param_1[0xc6] = 0;
  param_1[200] = 0;
  param_1[199] = 0;
  param_1[0xc9] = 0;
  param_1[0xcb] = 0;
  *(undefined4 *)((int)param_1 + 0x39e) = 0;
  *(undefined4 *)((int)param_1 + 0x3a2) = 0;
  *(undefined4 *)((int)param_1 + 0x3a6) = 0;
  *(undefined4 *)((int)param_1 + 0x3aa) = 0;
  param_1[0xf0] = 0;
  param_1[0xf1] = 0;
  *(undefined4 *)((int)param_1 + 0x3b2) = 0;
  *(undefined4 *)((int)param_1 + 0x3b6) = 0;
  *(undefined4 *)((int)param_1 + 0x3ae) = 0;
  *(undefined1 *)((int)param_1 + 0x3ba) = 0;
  *(undefined1 *)((int)param_1 + 0x3bb) = 0;
  *(undefined1 *)(param_1 + 0xef) = 0;
  *(undefined1 *)((int)param_1 + 0x3bd) = 0;
  param_1[0xca] = 0;
  _PL_strcpy(param_1 + 4,&DAT_100af420);
  _PL_strcpy(param_1 + 0x44,&DAT_100af434);
  param_1[0xcf] = 0;
  param_1[0xd0] = 0;
  param_1[0xd1] = 0;
  *(undefined2 *)(param_1 + 0xd2) = 0;
  *(undefined2 *)((int)param_1 + 0x34a) = 0;
  *(undefined1 *)((int)param_1 + 0x33a) = 0;
  *(undefined1 *)((int)param_1 + 0x339) = 0;
  param_1[0xd3] = 0;
  *(undefined2 *)(param_1 + 0xd4) = 0;
  *(undefined1 *)((int)param_1 + 0x352) = 0;
  *(undefined4 *)((int)param_1 + 0x356) = 0;
  *(undefined4 *)((int)param_1 + 0x35a) = 0;
  *(undefined4 *)((int)param_1 + 0x35e) = 0;
  *(undefined4 *)((int)param_1 + 0x362) = 0;
  *(undefined4 *)((int)param_1 + 0x366) = 0;
  param_1[0xe5] = 0;
  param_1[0xe6] = 0;
  *(undefined4 *)((int)param_1 + 0x36a) = 0;
  *(undefined4 *)((int)param_1 + 0x36e) = 0;
  *(undefined2 *)((int)param_1 + 0x392) = 0;
  *(undefined4 *)((int)param_1 + 0x372) = 0;
  *(undefined4 *)((int)param_1 + 0x376) = 0;
  *(undefined4 *)((int)param_1 + 0x37a) = 0;
  *(undefined4 *)((int)param_1 + 0x37e) = 0;
  *(undefined4 *)((int)param_1 + 0x382) = 0;
  *(undefined4 *)((int)param_1 + 0x386) = 0;
  *(undefined4 *)((int)param_1 + 0x38a) = 0;
  *(undefined4 *)((int)param_1 + 0x38e) = 0;
  *(undefined2 *)(param_1 + 0xe7) = 0;
  *(undefined2 *)((int)param_1 + 0x3be) = 0;
  ppuVar1[0x14fd] = (undefined *)param_1;
  return param_1;
}


// ==== .__dt__7NetGameFv @ 100156a0 ====

undefined4 * .debug::___dt__7NetGameFv(undefined4 *param_1,short param_2)

{
  undefined *puVar1;
  int iVar2;
  short sVar5;
  uint uVar3;
  int iVar4;
  int local_5c;
  undefined1 auStack_30 [48];
  
  puVar1 = PTR_PTR_100aa8e0;
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100af3fc;
    _RemoveSelfFromNetGame__7NetGameFv();
    _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 200);
    _SendBuffer__7NetGameFP6BufferUc(param_1,*(undefined4 *)((int)param_1 + 0x39e),1);
    iVar2 = .glue::TickCount();
    do {
      *(undefined2 *)(param_1 + 0xd5) = 0xffff;
      sVar5 = _ProcessMessages__7NetGameFP13NetConnectionP13NetConnection(param_1,param_1[199],0);
      if (sVar5 != 0) {
        _ErrorCodeAlert(sVar5,&DAT_100af44b);
      }
      _CheckForMissedAcks__7NetGameFv(param_1);
      uVar3 = .glue::TickCount();
    } while (((sVar5 == 0) &&
             (iVar4 = FUN_100a3200(), 0 < iVar4
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */)) && (uVar3 <= iVar2 + 300U));
    for (sVar5 = 0; sVar5 < 10; sVar5 = sVar5 + 1) {
      .glue::WaitNextEvent(0,auStack_30,0x1e,0);
    }
    if (param_1[0xc6] != 0) {
      _SetListenConnection__18IPDirectConnectionFP20OTInternetConnection(param_1[0xc6],0);
    }
    _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 0xc5);
    _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 0xc6);
    _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 199);
    _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 0xc4);
    _EndNetGame__7NetGameFv(param_1);
    *(undefined4 *)(local_5c + 0x53f4) = 0;
    if (param_1[0xcb] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0xcb],1);
      param_1[0xcb] = 0;
    }
    if (param_1[0xcc] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0xcc],1);
      param_1[0xcc] = 0;
    }
    if (*(int *)((int)param_1 + 0x3a2) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(int *)((int)param_1 + 0x3a2),puVar1,0);
      if (*(int *)((int)param_1 + 0x3a2) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)((int)param_1 + 0x3a2),1);
      }
      *(undefined4 *)((int)param_1 + 0x3a2) = 0;
    }
    if (*(int *)((int)param_1 + 0x3a6) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(int *)((int)param_1 + 0x3a6),puVar1,0);
      if (*(int *)((int)param_1 + 0x3a6) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)((int)param_1 + 0x3a6),1);
      }
      *(undefined4 *)((int)param_1 + 0x3a6) = 0;
    }
    if (*(int *)((int)param_1 + 0x3aa) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(int *)((int)param_1 + 0x3aa),puVar1,0);
      if (*(int *)((int)param_1 + 0x3aa) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)((int)param_1 + 0x3aa),1);
      }
      *(undefined4 *)((int)param_1 + 0x3aa) = 0;
    }
    _DisposeGameList__7NetGameFv(param_1);
    if (param_1[0xca] != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(param_1[0xca],puVar1,0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
      FUN_100a3200();
      if (param_1[0xca] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_1[0xca],1);
      }
      param_1[0xca] = 0;
    }
    if (param_1[0xf0] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0xf0],1);
      param_1[0xf0] = 0;
    }
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Init__7NetGameFPUc @ 10015a60 ====

undefined8 .debug::_Init__7NetGameFPUc(int param_1)

{
  short sVar1;
  undefined **ppuVar2;
  char cVar6;
  undefined8 uVar3;
  int iVar5;
  undefined8 uVar4;
  undefined **local_5c;
  undefined1 local_30 [48];
  
  ppuVar2 = &_toc;
  _PL_strcpy(param_1 + 0x110);
  cVar6 = FUN_100a0c38();
  if (cVar6 == '\0') {
    *(undefined1 *)(param_1 + 0x338) = 0;
  }
  else {
    *(undefined1 *)(param_1 + 0x338) = 1;
  }
  uVar3 = _InitNodeCollection__7NetGameFv(param_1);
  if ((short)uVar3 == 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    uVar3 = FUN_100a3200(param_1);
    ppuVar2 = local_5c;
  }
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x3a2,10);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x3a6,10);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x3aa,10);
  if ((short)uVar3 == 0) {
    if (ppuVar2[0x14ba] != (undefined *)0x0) {
      _GetHandle__8GDCPrefsFPUc(ppuVar2[0x14ba],param_1 + 0x10);
    }
    if (*(char *)(param_1 + 0x338) == '\0') {
      cVar6 = _DoNetGameSetupDialog(param_1 + 0x10,param_1 + 0x336,param_1 + 0x334,local_30);
      iVar5 = _GetScene__4GameFv(DAT_100b7720);
      if (iVar5 != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
        FUN_100a3200();
      }
    }
    else {
      *(undefined2 *)(param_1 + 0x336) = 3;
      uVar4 = FUN_100a0c7c();
      FUN_100a0720(param_1 + 0x10,uVar4,0x100);
      _c2pstr(param_1 + 0x10);
      cVar6 = FUN_100a0c58();
      if (cVar6 == '\0') {
        *(undefined2 *)(param_1 + 0x334) = 1;
      }
      else {
        *(undefined2 *)(param_1 + 0x334) = 2;
      }
      cVar6 = '\x01';
    }
    if (cVar6 == '\0') {
      uVar3 = 0xffffffffffffffff;
    }
    else {
      sVar1 = *(short *)(param_1 + 0x334);
      if (sVar1 == 2) {
        cVar6 = _GetInitialCD(0,&DAT_100af469,s_ToolBot_Power_Supply_100af473);
        iVar5 = _GetScene__4GameFv(DAT_100b7720);
        if (iVar5 != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          FUN_100a3200();
        }
        if (cVar6 == '\0') {
          uVar3 = 0xfffffffffffffffe;
        }
        else {
          uVar3 = _StartNetGame__7NetGameFUc(param_1,0);
        }
        if (((short)uVar3 == 0) && (*(char *)(param_1 + 0x338) != '\0')) {
          FUN_100a0cac();
        }
      }
      else if ((sVar1 < 2) && (0 < sVar1)) {
        uVar3 = _JoinNetGame__7NetGameFUc(param_1,0);
      }
    }
  }
  return uVar3;
}


// ==== .JoinNetGame__7NetGameFUc @ 10015cf0 ====

undefined8 .debug::_JoinNetGame__7NetGameFUc(int param_1,undefined8 param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  int iVar4;
  short sVar7;
  undefined4 uVar5;
  int iVar6;
  int local_3c;
  
  uVar3 = ZEXT48(&_toc);
  if (*(short *)(param_1 + 0x336) == 3) {
    lVar1 = FUN_1009c350(0x14d6);
    if (lVar1 != 0) {
      ___ct__18IPDirectConnectionFv();
    }
    *(int *)(param_1 + 0x318) = (int)lVar1;
    lVar1 = FUN_1009c350(0x14d2);
    if (lVar1 != 0) {
      ___ct__18IPRingInConnectionFv();
    }
    *(int *)(param_1 + 800) = (int)lVar1;
    lVar1 = FUN_1009c350(0x14d2);
    if (lVar1 != 0) {
      ___ct__19IPRingOutConnectionFv();
    }
    *(int *)(param_1 + 0x31c) = (int)lVar1;
    sVar7 = _InitializeOpenTransport__7NetGameFv(param_1);
    if (sVar7 != 0) {
      _ErrorCodeAlert(sVar7,uVar3 - 0x2f48);
    }
  }
  if (((*(int *)(param_1 + 0x318) == 0) || (*(int *)(param_1 + 800) == 0)) ||
     (*(int *)(param_1 + 0x31c) == 0)) {
    uVar2 = .glue::MemError();
  }
  else {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    uVar2 = FUN_100a3200();
    if ((short)uVar2 == 0) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
      uVar3 = FUN_100a3200();
      *(int *)(param_1 + 0x324) = (int)uVar3;
      if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(uVar3,param_1 + 0x10,*(undefined1 *)(param_1 + 0xc));
        if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(int *)(param_1 + 0x328),*(undefined4 *)(param_1 + 0x324));
        }
        *(undefined1 *)(param_1 + 0x33a) = 0;
        *(undefined1 *)(param_1 + 0x339) = 0;
      }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      uVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0x318),param_1 + 0x10,param_1 + 0x110,param_2);
      iVar6 = local_3c;
      iVar4 = _GetScene__4GameFv(*(undefined4 *)(local_3c + 0x5350));
      if (iVar4 != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
        FUN_100a3200();
        iVar6 = local_3c;
      }
      if ((short)uVar2 == 0) {
        sVar7 = _InitInConnection__7NetGameFv(param_1);
        if ((sVar7 == 0) && (sVar7 = _InitOutConnection__7NetGameFv(param_1), sVar7 == 0)) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x324),param_1,*(undefined4 *)(param_1 + 0x318));
          *(undefined2 *)(param_1 + 0x39c) = 1;
        }
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
        uVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0x318),0);
        if ((short)uVar2 != 0) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x318),1);
        }
        uVar5 = .glue::TickCount();
        *(undefined4 *)(param_1 + 0x398) = uVar5;
      }
      else {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
        if ((*(int *)(param_1 + 0x328) != 0) &&
           (iVar6 = FUN_100a3200(*(int *)(param_1 + 0x328),*(undefined4 *)(iVar6 + -0x7924),
                                 *(undefined4 *)(param_1 + 0x324)), iVar6 != -1)) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
          FUN_100a3200();
        }
        if (*(int *)(param_1 + 0x324) != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(*(int *)(param_1 + 0x324),1);
        }
        *(undefined4 *)(param_1 + 0x324) = 0;
        _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 0x318);
      }
    }
    else {
      _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 0x318);
    }
  }
  return uVar2;
}


// ==== .StartNetGame__7NetGameFUc @ 10016030 ====

undefined8 .debug::_StartNetGame__7NetGameFUc(int param_1,char param_2)

{
  longlong lVar1;
  short sVar4;
  undefined8 uVar2;
  ulonglong uVar3;
  
  *(undefined1 *)(param_1 + 0xc) = 1;
  if (*(short *)(param_1 + 0x336) == 3) {
    lVar1 = FUN_1009c350(0x14d2);
    if (lVar1 != 0) {
      ___ct__18IPListenConnectionFv();
    }
    *(int *)(param_1 + 0x314) = (int)lVar1;
    uVar3 = FUN_1009c350(0x14d6);
    if (uVar3 != 0) {
      ___ct__18IPDirectConnectionFv();
    }
    *(int *)(param_1 + 0x318) = (int)uVar3;
    if ((uVar3 & 0xffffffff) != 0) {
      _SetListenConnection__18IPDirectConnectionFP20OTInternetConnection
                (uVar3,*(undefined4 *)(param_1 + 0x314));
    }
    lVar1 = FUN_1009c350(0x14d2);
    if (lVar1 != 0) {
      ___ct__18IPRingInConnectionFv();
    }
    *(int *)(param_1 + 800) = (int)lVar1;
    lVar1 = FUN_1009c350(0x14d2);
    if (lVar1 != 0) {
      ___ct__19IPRingOutConnectionFv();
    }
    *(int *)(param_1 + 0x31c) = (int)lVar1;
    sVar4 = _InitializeOpenTransport__7NetGameFv(param_1);
    if (sVar4 != 0) {
      _ErrorCodeAlert(sVar4,&DAT_100af4a7);
    }
  }
  if ((((*(int *)(param_1 + 0x318) == 0) || (*(int *)(param_1 + 0x314) == 0)) ||
      (*(int *)(param_1 + 800) == 0)) || (*(int *)(param_1 + 0x31c) == 0)) {
    uVar2 = .glue::MemError();
  }
  else {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    uVar2 = FUN_100a3200();
    if ((short)uVar2 == 0) {
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
      uVar3 = FUN_100a3200();
      *(int *)(param_1 + 0x324) = (int)uVar3;
      if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(uVar3,param_1 + 0x10,*(undefined1 *)(param_1 + 0xc));
        if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(int *)(param_1 + 0x328),*(undefined4 *)(param_1 + 0x324));
        }
        *(undefined1 *)(param_1 + 0x33a) = 1;
        *(undefined1 *)(param_1 + 0x339) = 1;
      }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      uVar2 = FUN_100a3200();
      if ((short)uVar2 == 0) {
        if (param_2 == '\0') {
          uVar2 = 0;
        }
        else {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0x314),param_1 + 0x10,param_1 + 0x110,1);
        }
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        if ((((short)uVar2 == 0) && (uVar2 = FUN_100a3200(), (short)uVar2 == 0)) &&
           ((uVar2 = FUN_100a3200(), (short)uVar2 == 0 &&
            ((uVar2 = _InitInConnection__7NetGameFv(param_1), (short)uVar2 == 0 &&
             (uVar2 = _InitOutConnection__7NetGameFv(param_1), (short)uVar2 == 0)))))) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          uVar2 = FUN_100a3200();
          if ((short)uVar2 != 0) {
            _ErrorCodeAlert((short)uVar2,&DAT_100af4c7);
          }
        }
      }
    }
  }
  return uVar2;
}


// ==== .DisposeConnection__7NetGameFPP13NetConnection @ 10016340 ====

void .debug::_DisposeConnection__7NetGameFPP13NetConnection(undefined8 param_1,int *param_2)

{
  if (*param_2 != 0) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    FUN_100a3200();
    if (*param_2 != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*param_2,1);
    }
    *param_2 = 0;
  }
  return;
}


// ==== .InitNodeCollection__7NetGameFv @ 100163f0 ====

void .debug::_InitNodeCollection__7NetGameFv(int param_1)

{
  ulonglong uVar1;
  
  uVar1 = FUN_1009c350(0x1c);
  if (uVar1 != 0) {
    ___ct__14Collection_gdcFv();
  }
  *(int *)(param_1 + 0x328) = (int)uVar1;
  if ((uVar1 & 0xffffffff) == 0) {
    .glue::MemError();
  }
  else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1,8);
  }
  return;
}


// ==== .CheckNetGame__7NetGameFv @ 100164a0 ====

undefined8 .debug::_CheckNetGame__7NetGameFv(int param_1)

{
  int iVar2;
  short sVar3;
  undefined8 uVar1;
  char cVar4;
  
  if ((*(char *)(param_1 + 0xc) == '\0') && (*(int *)(param_1 + 0x34c) != 0)) {
    iVar2 = .glue::TickCount();
    iVar2 = iVar2 - *(int *)(param_1 + 0x34c);
    *(int *)(param_1 + 0x356) = *(int *)(param_1 + 0x356) + iVar2;
    *(int *)(param_1 + 0x34c) = *(int *)(param_1 + 0x34c) + iVar2;
  }
  _CheckNetworkTimer__7NetGameFv(param_1);
  if ((*(char *)(param_1 + 0x352) != '\0') &&
     (sVar3 = _SendBuffer__7NetGameFP6BufferUc(param_1,*(undefined4 *)(param_1 + 0x39e),1),
     sVar3 == 0)) {
    *(undefined4 *)(param_1 + 0x39e) = 0;
  }
  _CheckPulseTimer__7NetGameFv(param_1);
  if (*(char *)(param_1 + 0xe) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = _ProcessMessages__7NetGameFP13NetConnectionP13NetConnection
                      (param_1,*(undefined4 *)(param_1 + 0x318),0);
  }
  if ((short)uVar1 == 0) {
    _ReadBuffers__7NetGameFv(param_1);
    _ProcessBuffers__7NetGameFv(param_1);
    *(undefined2 *)(param_1 + 0x354) = 0xffff;
    sVar3 = _ProcessMessages__7NetGameFP13NetConnectionP13NetConnection
                      (param_1,*(undefined4 *)(param_1 + 0x31c),0);
    if (sVar3 != 0) {
      _ErrorCodeAlert(sVar3,&DAT_100af4e4);
    }
    _CheckForMissedAcks__7NetGameFv(param_1);
    uVar1 = _ProcessMessages__7NetGameFP13NetConnectionP13NetConnection
                      (param_1,*(undefined4 *)(param_1 + 0x310),0);
    if ((short)uVar1 != 0) {
      _ErrorCodeAlert((short)uVar1,&DAT_100af50e);
    }
  }
  else {
    _ErrorCodeAlert((short)uVar1,&DAT_100af540);
  }
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
  if ((*(int *)(param_1 + 0x318) != 0) && (cVar4 = FUN_100a3200(), cVar4 != '\0')) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x318),1);
  }
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
  if ((*(int *)(param_1 + 800) != 0) && (cVar4 = FUN_100a3200(), cVar4 != '\0')) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(*(undefined4 *)(param_1 + 800),1);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200();
  }
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
  if ((*(int *)(param_1 + 0x31c) != 0) && (cVar4 = FUN_100a3200(), cVar4 != '\0')) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x31c),1);
    _ConnectToNextNode__7NetGameFv(param_1);
  }
  return uVar1;
}


// ==== .InitMessageHandlers__7NetGameFv @ 10016740 ====

undefined8 .debug::_InitMessageHandlers__7NetGameFv(undefined8 param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  undefined8 uVar4;
  
  puVar2 = PTR_PTR_100aaaa8;
  puVar1 = PTR_PTR_100aaa80;
  ppuVar3 = &_toc;
  uVar4 = _CreateMessageCollections__7NetGameFv();
  if ((short)uVar4 == 0) {
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,1,puVar2,0x48);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,2,puVar2,0x6a);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,3,puVar2,0x4c);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,4,ppuVar3[-0x1e4b],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,8,ppuVar3[-0x1e4c],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,5,ppuVar3[-0x1e4d],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,6,ppuVar3[-0x1e4e],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x15,ppuVar3[-0x1e4f],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x16,ppuVar3[-0x1e50],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,10,ppuVar3[-0x1e51],6);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0xb,ppuVar3[-0x1e52],6);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0xc,ppuVar3[-0x1e53],6);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0xd,puVar1,0x8a);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0xe,puVar1,0x8a);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0xf,puVar1,6);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x10,ppuVar3[-0x1e55],0x8a);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x11,ppuVar3[-0x1e56],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x21,ppuVar3[-0x1e57],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x17,ppuVar3[-0x1e58],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x22,ppuVar3[-0x1e59],2);
  }
  return uVar4;
}


// ==== .AddMessageHandler__7NetGameFsPFUcPv_sl @ 100169c0 ====

void .debug::_AddMessageHandler__7NetGameFsPFUcPv_sl
               (int param_1,undefined2 param_2,undefined8 param_3,undefined8 param_4)

{
  if (0xff < (int)param_4) {
    _ErrorTerminate(param_4,&DAT_100af56d);
  }
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x32c),param_3,param_2);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x330),param_4,param_2);
  return;
}


// ==== .ProcessAddPlayer__7NetGameFUcPv @ 10016aa0 ====

undefined8 .debug::_ProcessAddPlayer__7NetGameFUcPv(char param_1,undefined8 param_2)

{
  int iVar1;
  bool bVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  int iVar6;
  short sVar8;
  short sVar9;
  short sVar10;
  ulonglong uVar7;
  char cVar11;
  undefined8 uVar12;
  ulonglong unaff_r24;
  int local_6c;
  undefined1 local_40 [64];
  
  iVar5 = DAT_100b77c4;
  puVar4 = PTR_PTR_100aaa60;
  puVar3 = PTR_PTR_100aaa5c;
  uVar12 = 0;
  bVar2 = false;
  iVar1 = *(int *)(DAT_100b77c4 + 0x328);
  if (iVar1 != 0) {
    if ((param_1 == '\x03') && (unaff_r24 = FUN_1009c350(0x286), unaff_r24 != 0)) {
      ___ct__6IPNodeFv();
    }
    if ((unaff_r24 & 0xffffffff) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      sVar8 = FUN_100a3200(iVar1);
      sVar9 = _NodesInGame__7NetGameFv(iVar5);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(unaff_r24,param_2);
      iVar6 = local_6c;
      sVar10 = _GetPlayerOrder__7NetNodeFv(unaff_r24);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
      uVar7 = FUN_100a3200(iVar1,*(undefined4 *)(iVar6 + -0x7968),unaff_r24);
      if (((uVar7 == 0) && (*(char *)(iVar5 + 0xd) != '\0')) && (sVar9 < sVar8)) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
        uVar7 = FUN_100a3200(iVar1,*(undefined4 *)(local_6c + -0x796c),0);
        bVar2 = true;
      }
      if ((uVar7 & 0xffffffff) == 0) {
        if ((sVar9 < 9) && (*(char *)(iVar5 + 0xd) != '\0')) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(iVar1,unaff_r24);
          if (*(char *)(iVar5 + 0xc) != '\0') {
            _SortNodes__7NetGameFv(iVar5);
            sVar8 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar5 + 0x324));
            *(char *)(iVar5 + 0x339) = (char)(1 << ((int)sVar8 - 1U & 0x3f));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
            FUN_100a3200(iVar1,puVar4,iVar5 + 0x339);
          }
          *(undefined1 *)(iVar5 + 0x33a) = 0;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200(iVar1,puVar3,iVar5 + 0x33a);
        }
        else if ((unaff_r24 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(unaff_r24,1);
        }
      }
      else if (bVar2) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
        sVar8 = FUN_100a3200(iVar1,*(undefined4 *)(local_6c + -0x7924),uVar7);
        if (sVar8 == -1) {
          _ErrorTerminate(0xffffffffffffffff,&DAT_100af583);
        }
        else {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
          FUN_100a3200(iVar1,unaff_r24);
          uVar12 = _GetNodeThing__7NetNodeFv(uVar7);
          _SetNodeThing__7NetNodeFP5Thing(unaff_r24,uVar12);
          if (*(char *)(iVar5 + 0xc) != '\0') {
            _SortNodes__7NetGameFv(iVar5);
          }
          sVar8 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar5 + 0x324));
          *(char *)(iVar5 + 0x339) = (char)(1 << ((int)sVar8 - 1U & 0x3f));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200(iVar1,puVar4,iVar5 + 0x339);
          *(undefined1 *)(iVar5 + 0x33a) = 0;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200(iVar1,puVar3,iVar5 + 0x33a);
        }
      }
      else {
        cVar11 = _IsSameNode__7NetNodeFP7NetNode(unaff_r24,uVar7);
        if (cVar11 == '\0') {
          uVar12 = _GetPlayerNumber__7NetNodeFv(unaff_r24);
          _ErrorCodeAlert(uVar12,&DAT_100af5a7);
          if ((unaff_r24 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
            FUN_100a3200(unaff_r24,1);
          }
        }
        else {
          if (*(char *)(iVar5 + 0xc) == '\0') {
            _CopyPlayerOrder__7NetNodeFP7NetNode(uVar7,unaff_r24);
          }
          _SetSkipped__7NetNodeFUc(uVar7,0);
          uVar12 = _IsMaster__7NetNodeFv(unaff_r24);
          _SetMasterState__7NetNodeFUc(uVar7,uVar12);
          sVar8 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar5 + 0x324));
          *(char *)(iVar5 + 0x339) = (char)(1 << ((int)sVar8 - 1U & 0x3f));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200(iVar1,puVar4,iVar5 + 0x339);
          *(undefined1 *)(iVar5 + 0x33a) = 0;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200(iVar1,puVar3,iVar5 + 0x33a);
          if ((unaff_r24 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
            FUN_100a3200(unaff_r24,1);
          }
        }
      }
      uVar12 = 0;
      if ((*(char *)(iVar5 + 0xc) != '\0') && (sVar10 == -1)) {
        uVar12 = _ProcessDisconnect__7NetGameFUcPv(8,local_40);
      }
    }
  }
  return uVar12;
}


// ==== .ProcessMessages__7NetGameFP13NetConnectionP13NetConnection @ 10016f40 ====

undefined8
.debug::_ProcessMessages__7NetGameFP13NetConnectionP13NetConnection
          (int param_1,longlong param_2,ulonglong param_3)

{
  undefined8 uVar1;
  undefined8 uVar2;
  char cVar3;
  undefined1 local_30;
  byte local_2f;
  byte local_2e;
  undefined1 local_2c [44];
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    uVar2 = FUN_100a3200(param_2,&local_30);
    uVar1 = 0;
    while ((short)uVar2 == 0) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
      uVar2 = FUN_100a3200(param_2,&DAT_100b77d0,local_30);
      if (((short)uVar2 == 0) &&
         (cVar3 = _IsNetVersionValid__7NetGameFP16NetMessageHeader(param_1,&local_30), cVar3 != '\0'
         )) {
        cVar3 = _IsValidIndex__17OrderedCollectionFl(*(undefined4 *)(param_1 + 0x330),local_2f);
        if (cVar3 == '\0') {
          _ErrorTerminate(local_2f,&DAT_100af5e5);
          local_2e = local_2e & ~*(byte *)(param_1 + 0x339);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
          if ((((param_3 & 0xffffffff) != 0) && (local_2e != 0)) &&
             (cVar3 = FUN_100a3200(param_3), cVar3 != '\0')) {
            _SendDataOut__7NetGameFP16NetMessageHeaderPc(param_1,&local_30,&DAT_100b77d0);
          }
        }
        else {
          local_2e = local_2e & ~*(byte *)(param_1 + 0x339);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
          if ((((param_3 & 0xffffffff) != 0) && (local_2e != 0)) &&
             (cVar3 = FUN_100a3200(param_3), cVar3 != '\0')) {
            _SendDataOut__7NetGameFP16NetMessageHeaderPc(param_1,&local_30,&DAT_100b77d0);
          }
          _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x32c),local_2f,local_2c);
          uVar2 = FUN_100a3200(local_2f,&DAT_100b77d0);
          *(ushort *)(param_1 + 0x34a) = (ushort)local_2f;
        }
      }
      uVar1 = uVar2;
      if ((short)uVar2 == 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
        uVar2 = FUN_100a3200(param_2,&local_30);
      }
      else if ((short)uVar2 == -1) {
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}


// ==== .InitInConnection__7NetGameFv @ 10017180 ====

void .debug::_InitInConnection__7NetGameFv(int param_1)

{
  short sVar1;
  
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  sVar1 = FUN_100a3200();
  if (sVar1 == 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    sVar1 = FUN_100a3200();
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    if ((sVar1 == 0) && (sVar1 = FUN_100a3200(), sVar1 == 0)) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      FUN_100a3200(*(undefined4 *)(param_1 + 800),param_1 + 0x10,param_1 + 0x110,0);
    }
  }
  return;
}


// ==== .SortNodes__7NetGameFv @ 10017250 ====

void .debug::_SortNodes__7NetGameFv(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x328);
  if (iVar1 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(iVar1,PTR_PTR_100aaa54,iVar1);
  }
  return;
}


// ==== .ConnectToNextNode__7NetGameFv @ 100172c0 ====

undefined8 .debug::_ConnectToNextNode__7NetGameFv(int param_1)

{
  bool bVar1;
  undefined *puVar2;
  short sVar5;
  short sVar6;
  int iVar4;
  longlong lVar3;
  char cVar7;
  undefined8 uVar8;
  longlong lVar9;
  undefined1 auStack_130 [304];
  
  puVar2 = PTR_PTR_100aaa50;
  uVar8 = 0;
  bVar1 = false;
  sVar5 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  lVar9 = (longlong)sVar5 + 1;
  sVar6 = _NodesInGame__7NetGameFv(param_1);
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  iVar4 = FUN_100a3200();
  if (1 < sVar6) {
    while (!bVar1) {
      if (iVar4 < (int)lVar9) {
        lVar9 = 1;
      }
      if ((int)lVar9 == (int)sVar5) {
        _ErrorCodeAlert(lVar9,&DAT_100af641);
        uVar8 = 0xfffffffffffffffe;
        bVar1 = true;
      }
      else {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
        lVar3 = FUN_100a3200(*(undefined4 *)(param_1 + 0x328),puVar2,lVar9);
        if (lVar3 == 0) {
          _ErrorCodeAlert(lVar9,&DAT_100af623);
          uVar8 = 0xffffffffffffffff;
          bVar1 = true;
        }
        else {
          cVar7 = _IsSkipped__7NetNodeFv();
          if (cVar7 == '\0') {
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
            uVar8 = FUN_100a3200(*(undefined4 *)(param_1 + 0x31c),param_1 + 0x10,lVar3);
            if ((short)uVar8 == 0) {
              *(undefined1 *)(param_1 + 0x3ba) = 0;
              bVar1 = true;
            }
            else {
              FUN_100a05e0(auStack_130,s_Invalid_Message_KindCannot_Conne_100af5e6 + 0x14,lVar3);
              _c2pstr(auStack_130);
              _ErrorTerminate((short)uVar8,auStack_130);
            }
          }
          else {
            lVar9 = lVar9 + 1;
          }
        }
      }
    }
  }
  return uVar8;
}


// ==== .InitOutConnection__7NetGameFv @ 10017470 ====

void .debug::_InitOutConnection__7NetGameFv(void)

{
  short sVar1;
  
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  sVar1 = FUN_100a3200();
  if (sVar1 == 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200();
  }
  return;
}


// ==== .ProcessConnectToNext__7NetGameFUcPv @ 10017500 ====

undefined8 .debug::_ProcessConnectToNext__7NetGameFUcPv(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  short sVar4;
  char cVar5;
  undefined8 uVar6;
  int local_3c;
  
  iVar2 = DAT_100b77c4;
  uVar6 = 0;
  uVar1 = *(undefined4 *)(DAT_100b77c4 + 0x31c);
  sVar4 = _NodesInGame__7NetGameFv(DAT_100b77c4);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
  if (((1 < sVar4) && (cVar5 = FUN_100a3200(uVar1), cVar5 == '\0')) &&
     (iVar3 = local_3c, uVar6 = _ConnectToNextNode__7NetGameFv(iVar2), (short)uVar6 == 0)) {
    if (*(int *)(iVar2 + 0x3a2) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(int *)(iVar2 + 0x3a2),*(undefined4 *)(iVar3 + -0x7af0),0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
      FUN_100a3200();
      iVar3 = local_3c;
    }
    if (*(int *)(iVar2 + 0x39e) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(iVar2 + 0x39e),1);
      *(undefined4 *)(iVar2 + 0x39e) = 0;
      iVar3 = local_3c;
    }
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(undefined4 *)(iVar2 + 0x328),*(undefined4 *)(iVar3 + -0x7984),iVar2);
    _SendConnectToNextNode__7NetGameFP13NetConnection(iVar2,*(undefined4 *)(iVar2 + 0x31c));
    _SendCurrentBuffer__7NetGameFv(iVar2);
  }
  return uVar6;
}


// ==== .SendConnectToNextNode__7NetGameFP13NetConnection @ 10017670 ====

void .debug::_SendConnectToNextNode__7NetGameFP13NetConnection
               (undefined8 param_1,undefined8 param_2)

{
  undefined1 auStack_20 [32];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,param_2,7,auStack_20);
  _SendAcceptState__7NetGameFUc(param_1,0);
  return;
}


// ==== .ProcessDisconnect__7NetGameFUcPv @ 10017700 ====

undefined8 .debug::_ProcessDisconnect__7NetGameFUcPv(undefined8 param_1,short *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined **ppuVar3;
  char cVar4;
  undefined8 uVar5;
  undefined **local_3c;
  
  iVar2 = DAT_100b77c4;
  uVar5 = 0;
  if (*(char *)(DAT_100b77c4 + 0xd) != '\0') {
    *(undefined1 *)(DAT_100b77c4 + 0xe) = 0;
    if (*param_2 == 1) {
      uVar1 = *(undefined4 *)(iVar2 + 0x318);
      uVar5 = 0xffffffffffffffff;
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      cVar4 = FUN_100a3200(uVar1);
      if (cVar4 != '\0') {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
        FUN_100a3200(uVar1,1);
      }
    }
    else {
      ppuVar3 = &_toc;
      if ((*(short *)(iVar2 + 0x336) == 3) && (*(int *)(iVar2 + 800) != 0)) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
        FUN_100a3200(*(int *)(iVar2 + 800),1);
        ppuVar3 = local_3c;
      }
      if (*(int *)(iVar2 + 0x3a6) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(*(int *)(iVar2 + 0x3a6),ppuVar3[-0x1ebc],0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
        FUN_100a3200();
      }
    }
    uVar1 = *(undefined4 *)(iVar2 + 0x31c);
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
    cVar4 = FUN_100a3200(uVar1);
    if (cVar4 == '\0') {
      _ProcessConnectToNext__7NetGameFUcPv(7,0);
    }
    else {
      _SendShortMessage__7NetGameFP13NetConnectionss(iVar2,uVar1,8,2);
      _SendCurrentBuffer__7NetGameFv(iVar2);
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
      FUN_100a3200(uVar1,0);
    }
  }
  return uVar5;
}


// ==== .CreateMessageCollections__7NetGameFv @ 100178b0 ====

void .debug::_CreateMessageCollections__7NetGameFv(int param_1)

{
  ulonglong uVar1;
  short sVar2;
  
  uVar1 = FUN_1009c350(0x28);
  if (uVar1 != 0) {
    ___ct__17OrderedCollectionFv();
  }
  *(int *)(param_1 + 0x32c) = (int)uVar1;
  if ((uVar1 & 0xffffffff) == 0) {
    .glue::MemError();
  }
  else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    sVar2 = FUN_100a3200(uVar1,0x100);
    if (sVar2 == 0) {
      uVar1 = FUN_1009c350(0x28);
      if (uVar1 != 0) {
        ___ct__17OrderedCollectionFv();
      }
      *(int *)(param_1 + 0x330) = (int)uVar1;
      if ((uVar1 & 0xffffffff) == 0) {
        .glue::MemError();
      }
      else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(uVar1,0x100);
      }
    }
  }
  return;
}


// ==== .OpenTransportExists__7NetGameFv @ 100179c0 ====

undefined8 .debug::_OpenTransportExists__7NetGameFv(void)

{
  short sVar1;
  undefined8 uVar2;
  int local_4c;
  uint local_20 [8];
  
  uVar2 = 0;
  sVar1 = .glue::Gestalt(0x6f74616e,local_20);
  if (((sVar1 == 0) && ((local_20[0] & 1) != 0)) && (*(int *)(local_4c + -0x7b1c) != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== .OpenTransportInetExists__7NetGameFv @ 10017a60 ====

undefined8 .debug::_OpenTransportInetExists__7NetGameFv(void)

{
  if (.TVect::OTOpenInternetServicesInContext == (undefined *)0x0) {
    return 0;
  }
  return 1;
}


// ==== .InitializeOpenTransport__7NetGameFv @ 10017ab0 ====

undefined2 .debug::_InitializeOpenTransport__7NetGameFv(longlong param_1)

{
  undefined2 uVar1;
  char cVar4;
  int iVar2;
  undefined4 uVar3;
  int local_26c;
  undefined1 local_240 [8];
  undefined4 local_238 [142];
  
  cVar4 = _OpenTransportExists__7NetGameFv();
  if ((cVar4 == '\0') || (cVar4 = _OpenTransportInetExists__7NetGameFv(param_1), cVar4 == '\0')) {
    uVar1 = 0xf37f;
  }
  else {
    iVar2 = .glue::InitOpenTransportInContext(1,0);
    if (iVar2 == 0) {
      uVar3 = .glue::OTOpenInternetServicesInContext(0xfffffffffffffffd,0,local_240,0);
      *(undefined4 *)(local_26c + 0x53f8) = uVar3;
    }
    *(undefined1 *)((int)param_1 + 0xf) = 1;
    if (param_1 == -0x210) {
      .glue::OTInetGetInterfaceInfo(local_238,0xffffffffffffffff);
      .glue::OTInetHostToString(local_238[0],0);
      _c2pstr(0);
    }
    uVar1 = (undefined2)iVar2;
  }
  return uVar1;
}


// ==== .SetMessageHeader__7NetGameFUcP16NetMessageHeader @ 10017bc0 ====

void .debug::_SetMessageHeader__7NetGameFUcP16NetMessageHeader
               (int param_1,byte param_2,undefined1 *param_3)

{
  undefined1 local_20 [3];
  undefined1 uStack_1d;
  
  _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x330),param_2,local_20);
  param_3[1] = param_2;
  *param_3 = uStack_1d;
  if (param_2 < 0x15) {
    param_3[2] = 0;
  }
  else if (param_2 < 0x20) {
    param_3[2] = *(undefined1 *)(param_1 + 0x33a);
  }
  else {
    param_3[2] = *(byte *)(param_1 + 0x33a) & ~*(byte *)(param_1 + 0x339);
  }
  param_3[3] = 7;
  return;
}


// ==== .SendData__7NetGameFP13NetConnectionUcPc @ 10017cb0 ====

void .debug::_SendData__7NetGameFP13NetConnectionUcPc
               (int param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4)

{
  short sVar1;
  undefined1 auStack_20 [32];
  
  _SetMessageHeader__7NetGameFUcP16NetMessageHeader(param_1,param_3,auStack_20);
  if ((param_2 & 0xffffffff) == (ulonglong)*(uint *)(param_1 + 0x31c)) {
    _SendDataOut__7NetGameFP16NetMessageHeaderPc(param_1,auStack_20,param_4);
    *(int *)(param_1 + 0x340) = *(int *)(param_1 + 0x340) + 1;
  }
  else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    sVar1 = FUN_100a3200(param_2,auStack_20,param_4);
    *(int *)(param_1 + 0x344) = *(int *)(param_1 + 0x344) + 1;
    if (sVar1 < 0) {
      _ErrorTerminate(sVar1,&DAT_100af776);
    }
    else if (sVar1 != 0) {
      _ErrorCodeAlert(sVar1,&DAT_100af776);
    }
  }
  return;
}


// ==== .GetOutConnection__7NetGameFv @ 10017dd0 ====

undefined4 .debug::_GetOutConnection__7NetGameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x31c);
}


// ==== .ProcessAcceptState__7NetGameFUcPv @ 10017e10 ====

undefined8 .debug::_ProcessAcceptState__7NetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  ulonglong uVar2;
  char cVar3;
  
  iVar1 = DAT_100b77c4;
  if (*(int *)(DAT_100b77c4 + 0x328) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    uVar2 = FUN_100a3200(*(int *)(DAT_100b77c4 + 0x328),PTR_PTR_100aaa50,*param_2);
    if ((uVar2 & 0xffffffff) != 0) {
      _SetAccepted__7NetNodeFUc(uVar2,param_2[1] & 0xff);
    }
    if ((param_2[1] != 0) && (cVar3 = _HaveAllNodesAccepted__7NetGameFv(iVar1), cVar3 != '\0')) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(iVar1);
    }
  }
  return 0;
}


// ==== .SendAcceptState__7NetGameFUc @ 10017ef0 ====

void .debug::_SendAcceptState__7NetGameFUc(int param_1,char param_2)

{
  char cVar1;
  undefined1 local_20 [32];
  
  cVar1 = _GetAccepted__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  if (cVar1 != param_2) {
    _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
    _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x15,local_20)
    ;
  }
  return;
}


// ==== .SendShortOrderMessage__7NetGameFss @ 10017fa0 ====

void .debug::_SendShortOrderMessage__7NetGameFss(int param_1,undefined1 param_2)

{
  undefined1 local_20 [32];
  
  _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  _SendData__7NetGameFP13NetConnectionUcPc
            (param_1,*(undefined4 *)(param_1 + 0x31c),param_2,local_20);
  return;
}


// ==== .HandleAllAccepted__7NetGameFv @ 10018040 ====

void .debug::_HandleAllAccepted__7NetGameFv(int param_1)

{
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x328),PTR_PTR_100aaa44,0);
    *(undefined1 *)(param_1 + 0xe) = 1;
  }
  return;
}


// ==== .ProcessGameEvent__7NetGameFUcPv @ 100180d0 ====

undefined8 .debug::_ProcessGameEvent__7NetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined1 uVar1;
  int iVar2;
  undefined **ppuVar3;
  
  iVar2 = DAT_100b77c4;
  ppuVar3 = &_toc;
  _SendCurrentBuffer__7NetGameFv(DAT_100b77c4);
  uVar1 = *(undefined1 *)(iVar2 + 0xe);
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
  FUN_100a3200(ppuVar3[0x14d4],*param_2);
  *(undefined1 *)(iVar2 + 0xe) = uVar1;
  return 0;
}


// ==== .SendShortMessage__7NetGameFss @ 10018180 ====

void .debug::_SendShortMessage__7NetGameFss(int param_1,undefined1 param_2)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc
            (param_1,*(undefined4 *)(param_1 + 0x31c),param_2,local_10);
  return;
}


// ==== .ResetAcceptStates__7NetGameFv @ 100181e0 ====

void .debug::_ResetAcceptStates__7NetGameFv(int param_1)

{
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x328),PTR_PTR_100aaa40,param_1);
  }
  return;
}


// ==== .SendAcceptStateForNode__7NetGameFll @ 10018250 ====

undefined8 .debug::_SendAcceptStateForNode__7NetGameFll(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined1 local_20 [32];
  
  _GetPlayerOrder__7NetNodeFv();
  uVar1 = _GetOutConnection__7NetGameFv(param_2);
  _SendData__7NetGameFP13NetConnectionUcPc(param_2,uVar1,0x15,local_20);
  return 0;
}


// ==== .ClearNodeThings__7NetGameFv @ 100182f0 ====

void .debug::_ClearNodeThings__7NetGameFv(int param_1)

{
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x328),PTR_PTR_100aaa3c,0);
  }
  return;
}


// ==== .GetMyNode__7NetGameFv @ 10018360 ====

undefined4 .debug::_GetMyNode__7NetGameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x324);
}


// ==== .GetFreeNode__7NetGameFv @ 10018390 ====

undefined8 .debug::_GetFreeNode__7NetGameFv(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    uVar1 = FUN_100a3200(*(int *)(param_1 + 0x328),PTR_PTR_100aaa38,0);
  }
  return uVar1;
}


// ==== .GetThingNode__7NetGameFP5Thing @ 10018410 ====

undefined8 .debug::_GetThingNode__7NetGameFP5Thing(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    uVar1 = FUN_100a3200(*(int *)(param_1 + 0x328),PTR_PTR_100aaa34,param_2);
  }
  return uVar1;
}


// ==== .ProcessNetGameTime__7NetGameFUcPv @ 10018490 ====

undefined8 .debug::_ProcessNetGameTime__7NetGameFUcPv(undefined8 param_1,int *param_2)

{
  ulonglong uVar1;
  int iVar2;
  short sVar5;
  int iVar3;
  undefined4 uVar4;
  
  iVar2 = DAT_100b77c4;
  if (*(char *)(DAT_100b77c4 + 0xc) == '\0') {
    *(int *)(DAT_100b77c4 + 0x356) = *param_2;
    uVar4 = .glue::TickCount();
    *(undefined4 *)(iVar2 + 0x34c) = uVar4;
  }
  else {
    *(int *)(DAT_100b77c4 + 0x394) = *param_2;
    if (*(int *)(iVar2 + 0x328) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      sVar5 = FUN_100a3200();
      if (1 < sVar5) {
        iVar3 = .glue::TickCount();
        *(int *)(iVar2 + *(short *)(iVar2 + 0x392) * 4 + 0x372) = iVar3 - *param_2;
        uVar1 = ((ulonglong)*(uint *)(iVar2 + 0x372) + (ulonglong)*(uint *)(iVar2 + 0x376) +
                 (ulonglong)*(uint *)(iVar2 + 0x37a) + (ulonglong)*(uint *)(iVar2 + 0x37e) +
                 (ulonglong)*(uint *)(iVar2 + 0x382) + (ulonglong)*(uint *)(iVar2 + 0x386) +
                 (ulonglong)*(uint *)(iVar2 + 0x38a) + (ulonglong)*(uint *)(iVar2 + 0x38e) &
                0xffffffff) >> 3;
        *(int *)(iVar2 + 0x36a) = (int)uVar1;
        *(int *)(iVar2 + 0x36e) = (int)(uVar1 / (uint)(int)sVar5);
        *(ushort *)(iVar2 + 0x392) = *(short *)(iVar2 + 0x392) + 1U & 7;
      }
    }
  }
  return 0;
}


// ==== .GetNetGameTime__7NetGameFv @ 100185e0 ====

undefined4 .debug::_GetNetGameTime__7NetGameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x356);
}


// ==== .GetThingFromOrder__7NetGameFs @ 10018620 ====

undefined8 .debug::_GetThingFromOrder__7NetGameFs(int param_1,undefined2 param_2)

{
  int iVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  iVar1 = FUN_100a3200(*(undefined4 *)(param_1 + 0x328),PTR_PTR_100aaa50,param_2);
  if (iVar1 != 0) {
    uVar2 = _GetNodeThing__7NetNodeFv();
  }
  return uVar2;
}


// ==== .SendNetTime__7NetGameFv @ 100186b0 ====

void .debug::_SendNetTime__7NetGameFv(int param_1)

{
  undefined4 uVar1;
  char cVar2;
  
  if (*(char *)(param_1 + 0xc) != '\0') {
    uVar1 = .glue::TickCount();
    *(undefined4 *)(param_1 + 0x356) = uVar1;
    if (*(char *)(param_1 + 0x352) != '\0') {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      if ((*(int *)(param_1 + 0x31c) != 0) && (cVar2 = FUN_100a3200(), cVar2 != '\0')) {
        _SendUnsLongMessage__7NetGameFsl(param_1,0x17,*(undefined4 *)(param_1 + 0x356));
      }
    }
  }
  return;
}


// ==== .SendUnsLongMessage__7NetGameFsl @ 10018760 ====

void .debug::_SendUnsLongMessage__7NetGameFsl(int param_1,undefined1 param_2)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc
            (param_1,*(undefined4 *)(param_1 + 0x31c),param_2,local_10);
  return;
}


// ==== .SendBuffer__7NetGameFP6BufferUc @ 100187d0 ====

undefined8 .debug::_SendBuffer__7NetGameFP6BufferUc(int param_1,longlong param_2,char param_3)

{
  char cVar5;
  longlong lVar1;
  int iVar3;
  ulonglong uVar2;
  undefined4 uVar4;
  undefined8 uVar6;
  short sVar7;
  
  uVar6 = 0;
  if (param_2 != 0) {
    uVar6 = 0xffffffffffffffff;
    if (*(int *)(param_1 + 0x31c) != 0) {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
      cVar5 = FUN_100a3200();
      if (cVar5 != '\0') {
        lVar1 = _GetDataSize__6BufferFv(param_2);
        if (lVar1 != 0) {
          iVar3 = _GetDataBuffer__6BufferFv(param_2);
          *(short *)(iVar3 + 4) = (short)lVar1;
                    /* VCALL slot 0x5c: BuildRobot | DoStandStill | ForceTarget | InitFromFile |
                       LoadColorTable | SetViewOffset | StartNetGame | WriteBuffer */
          uVar6 = FUN_100a3200(*(undefined4 *)(param_1 + 0x31c),iVar3,lVar1);
          uVar2 = (ulonglong)*(uint *)(param_1 + 0x3b6) + 1;
          *(int *)(param_1 + 0x3b6) = (int)uVar2;
          *(int *)(param_1 + 0x3ae) = *(int *)(param_1 + 0x3ae) + (int)lVar1;
          if (uVar2 != 0) {
            *(int *)(param_1 + 0x3b2) =
                 (int)((ulonglong)*(uint *)(param_1 + 0x3ae) / (uVar2 & 0xffffffff));
          }
          sVar7 = (short)uVar6;
          if (sVar7 < 0) {
            _ErrorTerminate(sVar7,&DAT_100af776);
          }
          else if (sVar7 != 0) {
            _ErrorCodeAlert(sVar7,&DAT_100af776);
            uVar6 = 0;
          }
          if ((*(int *)(param_1 + 0x3a2) != 0) && (param_3 != '\0')) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
            FUN_100a3200(*(int *)(param_1 + 0x3a2),param_2);
          }
          uVar4 = .glue::TickCount();
          *(undefined4 *)(param_1 + 0x366) = uVar4;
        }
      }
    }
  }
  return uVar6;
}


// ==== .SendDataOut__7NetGameFP16NetMessageHeaderPc @ 10018950 ====

void .debug::_SendDataOut__7NetGameFP16NetMessageHeaderPc
               (int param_1,byte *param_2,undefined8 param_3)

{
  char cVar2;
  short sVar1;
  
  if (*(int *)(param_1 + 0x39e) == 0) {
    _CreateBuffer__7NetGameFv();
  }
  else {
    cVar2 = _IsRoom__6BufferFUl(*(int *)(param_1 + 0x39e),(ulonglong)*param_2 + 4);
    if (cVar2 == '\0') {
      sVar1 = _SendBuffer__7NetGameFP6BufferUc(param_1,*(undefined4 *)(param_1 + 0x39e),1);
      *(short *)(param_1 + 0x348) = *(short *)(param_1 + 0x348) + 1;
      if (sVar1 == 0) {
        _CreateBuffer__7NetGameFv(param_1);
      }
      else {
        sVar1 = _NodesInGame__7NetGameFv(param_1);
        if (sVar1 < 2) {
          if (*(int *)(param_1 + 0x39e) != 0) {
                    /* VCALL slot 0x8: __dt */
            FUN_100a3200(*(int *)(param_1 + 0x39e),1);
          }
          *(undefined4 *)(param_1 + 0x39e) = 0;
        }
        else {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x3a2),*(undefined4 *)(param_1 + 0x39e));
        }
        _CreateBuffer__7NetGameFv(param_1);
      }
    }
  }
  _AddToBuffer__6BufferFPUcUl(*(undefined4 *)(param_1 + 0x39e),param_2,4);
  _AddToBuffer__6BufferFPUcUl(*(undefined4 *)(param_1 + 0x39e),param_3,*param_2);
  return;
}


// ==== .SendCurrentBuffer__7NetGameFv @ 10018ad0 ====

void .debug::_SendCurrentBuffer__7NetGameFv(int param_1)

{
  ulonglong uVar1;
  short sVar2;
  
  uVar1 = ZEXT48(&_toc);
  sVar2 = _SendBuffer__7NetGameFP6BufferUc(param_1,*(undefined4 *)(param_1 + 0x39e),1);
  if (sVar2 == 0) {
    *(undefined4 *)(param_1 + 0x39e) = 0;
  }
  else {
    _ErrorTerminate(sVar2,uVar1 - 0x2c47);
  }
  return;
}


// ==== .CreateBuffer__7NetGameFv @ 10018b60 ====

void .debug::_CreateBuffer__7NetGameFv(int param_1)

{
  ulonglong uVar1;
  undefined2 uVar3;
  undefined8 uVar2;
  char cVar4;
  uint local_4c;
  undefined1 local_20 [32];
  
  uVar1 = FUN_1009c350(0x22);
  if (uVar1 != 0) {
    ___ct__6BufferFv();
  }
  *(int *)(param_1 + 0x39e) = (int)uVar1;
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = .glue::MemError();
    _ErrorTerminate(uVar3,(ulonglong)local_4c - 0x2c29);
  }
  uVar2 = _GetBufferLimit__13NetConnectionFv(*(undefined4 *)(param_1 + 0x31c));
  _InitBuffer__6BufferFUl(*(undefined4 *)(param_1 + 0x39e),uVar2);
  _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  _SetBufferID__6BufferFUc(*(undefined4 *)(param_1 + 0x39e));
  cVar4 = *(char *)(param_1 + 0x3ba) + '\x01';
  *(char *)(param_1 + 0x3ba) = cVar4;
  if (cVar4 == -1) {
    *(undefined1 *)(param_1 + 0x3ba) = 1;
  }
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),10,local_20);
  return;
}


// ==== .ProcessBufferID__7NetGameFUcPv @ 10018c80 ====

undefined8 .debug::_ProcessBufferID__7NetGameFUcPv(undefined8 param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  char cVar3;
  
  iVar1 = DAT_100b77c4;
  _ErrorTerminate(0xffffffffffffff91,0x100af7ca);
  if (*(char *)(param_2 + 3) == '\0') {
    *(undefined1 *)(iVar1 + 0xe) = 1;
    *(undefined1 *)(iVar1 + 0x3bb) = 0;
  }
  cVar3 = *(char *)(iVar1 + 0x3bc);
  if (((cVar3 != '\0') && (*(char *)(param_2 + 3) != *(char *)(iVar1 + 0x3bb))) &&
     (*(char *)(param_2 + 3) == cVar3)) {
    *(char *)(iVar1 + 0x3bb) = cVar3;
    *(undefined1 *)(iVar1 + 0x3bc) = 0;
  }
  if (*(char *)(param_2 + 3) == *(char *)(iVar1 + 0x3bb)) {
    uVar2 = .glue::TickCount();
    *(undefined4 *)(iVar1 + 0x398) = uVar2;
    cVar3 = *(char *)(iVar1 + 0x3bb) + '\x01';
    *(char *)(iVar1 + 0x3bb) = cVar3;
    if (cVar3 == -1) {
      *(undefined1 *)(iVar1 + 0x3bb) = 1;
    }
    _SendData__7NetGameFP13NetConnectionUcPc(iVar1,*(undefined4 *)(iVar1 + 800),0xb,param_2);
  }
  else {
    *(char *)(param_2 + 4) = *(char *)(param_2 + 3);
    *(undefined1 *)(param_2 + 3) = *(undefined1 *)(iVar1 + 0x3bb);
    _SendData__7NetGameFP13NetConnectionUcPc(iVar1,*(undefined4 *)(iVar1 + 800),0xc,param_2);
    _SkipMessages__7NetGameFP13NetConnection(iVar1,*(undefined4 *)(iVar1 + 800));
  }
  return 0;
}


// ==== .ProcessBufferAck__7NetGameFUcPv @ 10018de0 ====

undefined8 .debug::_ProcessBufferAck__7NetGameFUcPv(undefined8 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  ushort uVar6;
  int iVar4;
  undefined8 uVar3;
  undefined4 uVar5;
  int local_4c;
  int local_20 [8];
  
  iVar2 = DAT_100b77c4;
  iVar1 = *(int *)(DAT_100b77c4 + 0x3a2);
  uVar6 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(DAT_100b77c4 + 0x324));
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  if (((*(byte *)(param_2 + 2) == uVar6) && (iVar1 != 0)) &&
     (iVar4 = FUN_100a3200(iVar1), 0 < iVar4)) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    uVar3 = FUN_100a3200(iVar1,*(undefined4 *)(local_4c + -0x79a0),*(undefined1 *)(param_2 + 3));
    if ((int)uVar3 != -1) {
      *(undefined1 *)(local_4c + -0x6e98) = *(undefined1 *)(param_2 + 3);
      _Get__14Collection_gdcFlPl(iVar1,uVar3,local_20);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(iVar1,uVar3);
      if (local_20[0] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(local_20[0],1);
      }
      if ((*(short *)(iVar2 + 0x354) == -1) || ((int)uVar3 < (int)*(short *)(iVar2 + 0x354))) {
        *(short *)(iVar2 + 0x354) = (short)uVar3;
      }
      uVar5 = .glue::TickCount();
      *(undefined4 *)(iVar2 + 0x35a) = uVar5;
    }
  }
  return 0;
}


// ==== .SkipMessages__7NetGameFP13NetConnection @ 10018f50 ====

void .debug::_SkipMessages__7NetGameFP13NetConnection(undefined8 param_1,longlong param_2)

{
  bool bVar1;
  short sVar2;
  short sVar3;
  undefined1 local_120;
  char local_11f;
  undefined1 auStack_118 [280];
  
  bVar1 = false;
  if (param_2 != 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    sVar2 = FUN_100a3200(param_2,&local_120);
    while( true ) {
      if ((sVar2 != 0) || (bVar1)) break;
      if (local_11f == '\n') {
        bVar1 = true;
      }
      else {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        sVar3 = FUN_100a3200(param_2,auStack_118,local_120);
        if (sVar3 == 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
          sVar2 = FUN_100a3200(param_2,&local_120);
        }
        else {
          bVar1 = true;
        }
      }
    }
  }
  return;
}


// ==== .ProcessBufferNak__7NetGameFUcPv @ 10019060 ====

undefined8 .debug::_ProcessBufferNak__7NetGameFUcPv(undefined8 param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  ushort uVar5;
  int iVar4;
  short sVar6;
  char cVar7;
  longlong lVar8;
  int local_5c;
  int local_30 [12];
  
  iVar3 = DAT_100b77c4;
  _ErrorTerminate(0xffffffffffffff22,0x100af7fa);
  iVar1 = *(int *)(iVar3 + 0x3a2);
  uVar5 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar3 + 0x324));
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  if (((*(byte *)(param_2 + 2) == uVar5) && (iVar1 != 0)) &&
     (iVar4 = FUN_100a3200(iVar1), 0 < iVar4)) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    sVar6 = FUN_100a3200(iVar1,*(undefined4 *)(local_5c + -0x79a0),*(undefined1 *)(param_2 + 3));
    lVar8 = (longlong)sVar6;
    if (sVar6 == -1) {
      bVar2 = false;
      if ((*(int *)(iVar3 + 0x39e) != 0) &&
         (cVar7 = _GetBufferID__6BufferFv(), *(char *)(param_2 + 3) == cVar7)) {
        bVar2 = true;
      }
      if (!bVar2) {
        _ErrorCodeAlert(*(undefined1 *)(param_2 + 3),0x100af83e);
        _ErrorTerminate(*(undefined1 *)(param_2 + 4),0x100af86c);
      }
    }
    else {
      _Get__14Collection_gdcFlPl(iVar1,lVar8,local_30);
      while (local_30[0] != 0) {
        sVar6 = _SendBuffer__7NetGameFP6BufferUc(iVar3,local_30[0],0);
        if (sVar6 != 0) {
          _ErrorTerminate(sVar6,0x100af821);
        }
        lVar8 = lVar8 + 1;
        _Get__14Collection_gdcFlPl(iVar1,(short)lVar8,local_30);
      }
    }
  }
  return 0;
}


// ==== .SetAcceptEvent__7NetGameFs @ 10019210 ====

void .debug::_SetAcceptEvent__7NetGameFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x3be) = param_2;
  return;
}


// ==== .IsMasterNode__7NetGameFv @ 10019250 ====

undefined1 .debug::_IsMasterNode__7NetGameFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0xc);
}


// ==== .IsGameRanger__7NetGameFv @ 10019290 ====

undefined1 .debug::_IsGameRanger__7NetGameFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x338);
}


// ==== .ProcessNullMessage__7NetGameFUcPv @ 100192d0 ====

undefined8 .debug::_ProcessNullMessage__7NetGameFUcPv(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = DAT_100b77c4;
  uVar2 = .glue::TickCount();
  *(undefined4 *)(iVar1 + 0x362) = uVar2;
  return 0;
}


// ==== .NodesInGame__7NetGameFv @ 10019340 ====

undefined2 .debug::_NodesInGame__7NetGameFv(int param_1)

{
  undefined2 uVar1;
  undefined1 local_20 [32];
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x328),PTR_PTR_100aaa2c,local_20);
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    uVar1 = FUN_100a3200();
  }
  return uVar1;
}


// ==== .GetNextNode__7NetGameFs @ 100193f0 ====

longlong .debug::_GetNextNode__7NetGameFs(int param_1,short param_2)

{
  bool bVar1;
  undefined *puVar2;
  short sVar3;
  short sVar4;
  char cVar5;
  longlong lVar6;
  
  puVar2 = PTR_PTR_100aaa50;
  lVar6 = 0;
  bVar1 = false;
  sVar3 = _NodesInGame__7NetGameFv();
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  sVar4 = FUN_100a3200();
  if (1 < sVar3) {
    while (!bVar1) {
      param_2 = param_2 + 1;
      if (sVar4 < param_2) {
        param_2 = 1;
      }
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
      lVar6 = FUN_100a3200(*(undefined4 *)(param_1 + 0x328),puVar2,param_2);
      if ((lVar6 != 0) && (cVar5 = _IsSkipped__7NetNodeFv(), cVar5 == '\0')) {
        bVar1 = true;
      }
    }
  }
  return lVar6;
}


// ==== .ProcessPlayerSkipped__7NetGameFUcPv @ 100194e0 ====

undefined8 .debug::_ProcessPlayerSkipped__7NetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  short sVar7;
  char cVar8;
  ulonglong uVar6;
  int local_3c;
  
  iVar3 = DAT_100b77c4;
  iVar1 = *(int *)(DAT_100b77c4 + 0x328);
  if (iVar1 != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    lVar5 = FUN_100a3200(iVar1,PTR_PTR_100aaa50,*param_2);
    if (lVar5 != 0) {
      iVar4 = local_3c;
      _SetSkipped__7NetNodeFUc(lVar5,1);
      sVar7 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar3 + 0x324));
      uVar2 = *(undefined4 *)(iVar4 + -0x7970);
      *(char *)(iVar3 + 0x339) = (char)(1 << ((int)sVar7 - 1U & 0x3f));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(iVar1,uVar2,iVar3 + 0x339);
      uVar2 = *(undefined4 *)(local_3c + -0x7974);
      *(undefined1 *)(iVar3 + 0x33a) = 0;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(iVar1,uVar2,iVar3 + 0x33a);
      cVar8 = _IsMaster__7NetNodeFv(lVar5);
      if (cVar8 != '\0') {
        _SetMasterState__7NetNodeFUc(lVar5,0);
        uVar6 = _GetPrevNode__7NetGameFs(iVar3,*param_2);
        if ((uVar6 & 0xffffffff) != 0) {
          _SetMasterState__7NetNodeFUc(uVar6,1);
        }
      }
    }
  }
  return 0;
}


// ==== .SendShortOrderMessage__7NetGameFsss @ 10019650 ====

void .debug::_SendShortOrderMessage__7NetGameFsss(int param_1,undefined8 param_2,undefined1 param_3)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc
            (param_1,*(undefined4 *)(param_1 + 0x31c),param_3,local_10);
  return;
}


// ==== .ProcessRemoveNextPlayer__7NetGameFUcPv @ 100196c0 ====

undefined8 .debug::_ProcessRemoveNextPlayer__7NetGameFUcPv(undefined8 param_1,ushort *param_2)

{
  byte bVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  undefined **ppuVar6;
  undefined8 uVar7;
  longlong lVar8;
  char cVar13;
  short sVar11;
  int iVar9;
  uint uVar10;
  short sVar12;
  ushort uVar14;
  ushort uVar15;
  undefined **local_5c;
  undefined1 auStack_30 [48];
  
  iVar5 = DAT_100b77c4;
  puVar4 = PTR_PTR_100aaa30;
  ppuVar6 = &_toc;
  if (*(int *)(DAT_100b77c4 + 0x31c) != 0) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(*(int *)(DAT_100b77c4 + 0x31c),1);
    ppuVar6 = local_5c;
  }
  uVar7 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar5 + 0x324));
  lVar8 = _GetNextNode__7NetGameFs(iVar5,uVar7);
  if (lVar8 != 0) {
    _SetSkipped__7NetNodeFUc(lVar8,1);
    uVar2 = *(undefined4 *)(iVar5 + 0x328);
    puVar3 = ppuVar6[-0x1e5c];
    *(char *)(iVar5 + 0x339) = (char)(1 << ((int)(short)uVar7 - 1U & 0x3f));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(uVar2,puVar3,iVar5 + 0x339);
    puVar3 = local_5c[-0x1e5d];
    *(undefined1 *)(iVar5 + 0x33a) = 0;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(uVar2,puVar3,iVar5 + 0x33a);
    uVar7 = _GetPlayerOrder__7NetNodeFv(lVar8);
    cVar13 = _IsMaster__7NetNodeFv(lVar8);
    if (cVar13 != '\0') {
      _SetMasterState__7NetNodeFUc(lVar8,0);
      _SetMasterState__7NetNodeFUc(*(undefined4 *)(iVar5 + 0x324),1);
      *(undefined1 *)(iVar5 + 0xc) = 1;
    }
    sVar11 = _NodesInGame__7NetGameFv(iVar5);
    if (sVar11 < 2) {
      if (*(int *)(iVar5 + 800) != 0) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
        FUN_100a3200(*(int *)(iVar5 + 800),1);
      }
    }
    else {
      bVar1 = *(byte *)(iVar5 + 0x3ba);
      uVar14 = (ushort)bVar1;
      sVar11 = 0;
      do {
        iVar9 = .glue::TickCount();
        while( true ) {
          uVar10 = .glue::TickCount();
          if (iVar9 + 0x3cU <= uVar10) break;
          .glue::WaitNextEvent(0,auStack_30,0x1e,0);
        }
        ppuVar6 = local_5c;
        sVar12 = _ConnectToNextNode__7NetGameFv(iVar5);
        sVar11 = sVar11 + 1;
      } while ((sVar12 != 0) && (sVar11 < 0x1e));
      if (sVar12 == 0) {
        *(byte *)(iVar5 + 0x3ba) = bVar1;
        uVar15 = *param_2 & 0xff;
        if (*(int *)(iVar5 + 0x39e) != 0) {
          uVar14 = uVar14 - 1 & 0xff;
        }
        if (uVar14 == 0) {
          uVar14 = 0xff;
        }
        uVar2 = *(undefined4 *)(iVar5 + 0x3a2);
        *(ushort *)((int)ppuVar6 + -0x6e9a) = uVar15;
        *(ushort *)(ppuVar6 + -0x1ba7) = uVar14;
        while( true ) {
          if ((uVar15 & 0xff) == uVar14) break;
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
          lVar8 = FUN_100a3200(uVar2,puVar4,uVar15 & 0xff);
          if (lVar8 == 0) {
            _ErrorTerminate(uVar15 & 0xff,&DAT_100af897);
          }
          else {
            sVar11 = _SendBuffer__7NetGameFP6BufferUc(iVar5,lVar8,0);
            if (sVar11 != 0) {
              _ErrorTerminate(sVar11,&DAT_100af880);
            }
          }
          uVar15 = uVar15 + 1;
          if ((uVar15 & 0xff) == 0) {
            uVar15 = 1;
          }
        }
        _SendShortMessage__7NetGameFss(iVar5,0x21,uVar7);
      }
      else {
        _ErrorTerminate(sVar12,&DAT_100af8ac);
      }
    }
  }
  return 0;
}


// ==== .ProcessRemovePrevPlayer__7NetGameFUcPv @ 100199c0 ====

undefined8 .debug::_ProcessRemovePrevPlayer__7NetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  undefined *puVar2;
  int iVar3;
  undefined **ppuVar4;
  undefined8 uVar5;
  int iVar6;
  undefined **local_3c;
  
  iVar3 = DAT_100b77c4;
  ppuVar4 = &_toc;
  if (*(int *)(DAT_100b77c4 + 800) != 0) {
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(*(int *)(DAT_100b77c4 + 800),1);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200();
    ppuVar4 = local_3c;
  }
  uVar5 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(iVar3 + 0x324));
  iVar6 = _GetPrevNode__7NetGameFs(iVar3,uVar5);
  if (iVar6 != 0) {
    uVar1 = *(undefined4 *)(iVar3 + 0x328);
    puVar2 = ppuVar4[-0x1e5c];
    *(char *)(iVar3 + 0x339) = (char)(1 << ((int)(short)uVar5 - 1U & 0x3f));
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(uVar1,puVar2,iVar3 + 0x339);
    puVar2 = local_3c[-0x1e5d];
    *(undefined1 *)(iVar3 + 0x33a) = 0;
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(uVar1,puVar2,iVar3 + 0x33a);
  }
  *(char *)(iVar3 + 0x3bc) = (char)*param_2;
  return 0;
}


// ==== .GetPrevNode__7NetGameFs @ 10019b00 ====

longlong .debug::_GetPrevNode__7NetGameFs(int param_1,short param_2)

{
  bool bVar1;
  undefined *puVar2;
  short sVar3;
  short sVar4;
  char cVar5;
  longlong lVar6;
  
  puVar2 = PTR_PTR_100aaa50;
  lVar6 = 0;
  bVar1 = false;
  sVar3 = _NodesInGame__7NetGameFv();
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
  sVar4 = FUN_100a3200();
  if (1 < sVar3) {
    while (!bVar1) {
      param_2 = param_2 + -1;
      if (param_2 < 1) {
        param_2 = sVar4;
      }
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
      lVar6 = FUN_100a3200(*(undefined4 *)(param_1 + 0x328),puVar2,param_2);
      if ((lVar6 != 0) && (cVar5 = _IsSkipped__7NetNodeFv(), cVar5 == '\0')) {
        bVar1 = true;
      }
    }
  }
  return lVar6;
}


// ==== .RemoveSelfFromNetGame__7NetGameFv @ 10019bf0 ====

void .debug::_RemoveSelfFromNetGame__7NetGameFv(int param_1)

{
  short sVar1;
  
  sVar1 = _NodesInGame__7NetGameFv();
  if (sVar1 < 3) {
    if (sVar1 == 2) {
      _SendShortMessage__7NetGameFP13NetConnectionss(param_1,*(undefined4 *)(param_1 + 800),5,0);
    }
  }
  else {
    _SendShortMessage__7NetGameFP13NetConnectionss
              (param_1,*(undefined4 *)(param_1 + 0x31c),6,*(undefined1 *)(param_1 + 0x3bb));
    _SendShortMessage__7NetGameFP13NetConnectionss
              (param_1,*(undefined4 *)(param_1 + 800),5,*(undefined1 *)(param_1 + 0x3bb));
  }
  return;
}


// ==== .SendShortMessage__7NetGameFP13NetConnectionss @ 10019cb0 ====

void .debug::_SendShortMessage__7NetGameFP13NetConnectionss
               (undefined8 param_1,undefined8 param_2,undefined1 param_3)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,param_2,param_3,local_10);
  return;
}


// ==== .HaveAllNodesAccepted__7NetGameFv @ 10019d20 ====

undefined1 .debug::_HaveAllNodesAccepted__7NetGameFv(int param_1)

{
  undefined1 local_10 [16];
  
  if (*(int *)(param_1 + 0x328) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x328),PTR_PTR_100aaa28,local_10);
  }
  return 1;
}


// ==== .ProcessPause__7NetGameFUcPv @ 10019da0 ====

undefined8 .debug::_ProcessPause__7NetGameFUcPv(undefined8 param_1,ushort *param_2)

{
  _SetPaused__4GameFUc(DAT_100b7720,*param_2 & 0xff);
  return 0;
}


// ==== .CheckPulseTimer__7NetGameFv @ 10019e10 ====

void .debug::_CheckPulseTimer__7NetGameFv(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  short sVar4;
  uint uVar3;
  int local_3c;
  
  uVar2 = .glue::TickCount();
  if (*(int *)(local_3c + -0x6ea0) == 0) {
    *(undefined4 *)(local_3c + -0x6ea0) = uVar2;
  }
  uVar1 = *(undefined4 *)(local_3c + -0x6ea0);
  *(undefined4 *)(local_3c + -0x6ea0) = uVar2;
  sVar4 = *(short *)(param_1 + 0x350) - ((short)uVar2 - (short)uVar1);
  *(short *)(param_1 + 0x350) = sVar4;
  if (sVar4 < 1) {
    *(undefined2 *)(param_1 + 0x350) = 0xf;
    if (*(int *)(param_1 + 0x3a2) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      uVar3 = FUN_100a3200();
      if (uVar3 < 5) {
        *(undefined2 *)(param_1 + 0x350) = 0xf;
      }
      else if (uVar3 < 9) {
        *(undefined2 *)(param_1 + 0x350) = 0x1e;
      }
      else if (uVar3 < 0x11) {
        *(undefined2 *)(param_1 + 0x350) = 0x3c;
      }
      else {
        *(undefined2 *)(param_1 + 0x350) = 0x78;
      }
    }
    *(undefined1 *)(param_1 + 0x352) = 1;
  }
  else {
    *(undefined1 *)(param_1 + 0x352) = 0;
  }
  return;
}


// ==== .DisplayStartGameMessage__7NetGameFv @ 10019f20 ====

void .debug::_DisplayStartGameMessage__7NetGameFv(void)

{
  return;
}


// ==== .CheckNetworkTimer__7NetGameFv @ 10019f60 ====

void .debug::_CheckNetworkTimer__7NetGameFv(int param_1)

{
  short sVar3;
  int iVar1;
  undefined4 uVar2;
  int local_3c;
  
  if (*(char *)(param_1 + 0xe) != '\0') {
    sVar3 = 0;
    if (*(int *)(param_1 + 0x3a2) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      sVar3 = FUN_100a3200();
    }
    if ((((*(char *)(param_1 + 0xd) == '\0') || (*(char *)(param_1 + 0xc) == '\0')) ||
        (0x32 < sVar3)) && (*(int *)(param_1 + 0x398) != 0)) {
      iVar1 = .glue::TickCount();
      if ((*(char *)(param_1 + 0xc) == '\0') &&
         (sVar3 = _NodesInGame__7NetGameFv(param_1), sVar3 < 2)) {
        if (600 < (uint)(iVar1 - *(int *)(param_1 + 0x398))) {
          if (*(short *)(param_1 + 0x39c) < 4) {
            _ReSendJoinRequest__7NetGameFv(param_1);
            *(short *)(param_1 + 0x39c) = *(short *)(param_1 + 0x39c) + 1;
            uVar2 = .glue::TickCount();
            *(undefined4 *)(param_1 + 0x398) = uVar2;
          }
          else {
            _ErrorCodeAlert(-(longlong)*(short *)(param_1 + 0x39c),&DAT_100af8ce);
                    /* VCALL slot 0x58: ChangeRadarBackground | CheckState | EndDrag | GuideRobot |
                       InitFromFile | LineTo | RequestConnectionTo | ResetMoveRate */
            FUN_100a3200(*(undefined4 *)(local_3c + 0x5350),0x333);
          }
        }
      }
      else {
        sVar3 = _NodesInGame__7NetGameFv(param_1);
        if ((1 < sVar3) && (0x2a30 < (uint)(iVar1 - *(int *)(param_1 + 0x398)))) {
          sVar3 = _NodesInGame__7NetGameFv(param_1);
          if (1 < sVar3) {
            _ErrorCodeAlert(0,&DAT_100af8f2);
          }
          uVar2 = .glue::TickCount();
          *(undefined4 *)(param_1 + 0x398) = uVar2;
        }
      }
    }
  }
  return;
}


// ==== .ReadBuffers__7NetGameFv @ 1001a120 ====

void .debug::_ReadBuffers__7NetGameFv(int param_1)

{
  bool bVar1;
  undefined *puVar2;
  short sVar7;
  char cVar8;
  ulonglong uVar3;
  longlong lVar4;
  int iVar5;
  undefined4 uVar6;
  ulonglong uVar9;
  undefined1 local_30;
  char local_2f;
  
  puVar2 = PTR_PTR_100aaa30;
  bVar1 = false;
  if ((*(int *)(param_1 + 800) != 0) && (*(int *)(param_1 + 0x3a6) != 0)) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
    sVar7 = FUN_100a3200(*(int *)(param_1 + 800),&local_30);
    while( true ) {
      if (sVar7 != 0) break;
      if (local_2f == '\n') {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
        sVar7 = FUN_100a3200(*(undefined4 *)(param_1 + 800),&DAT_100b77d0,local_30);
        cVar8 = _IsNetVersionValid__7NetGameFP16NetMessageHeader(param_1,&local_30);
        if (cVar8 != '\0') {
          if (sVar7 == 0) {
            uVar9 = (ulonglong)DAT_100b77d0;
            uVar3 = FUN_1009c350(0x22);
            if (uVar3 != 0) {
              ___ct__6BufferFv();
            }
            if ((uVar3 & 0xffffffff) == 0) {
              _ErrorTerminate(0xffffffffffffffff,&DAT_100af92a);
            }
            else {
              _InitBuffer__6BufferFUl(uVar3,uVar9 - 10);
              _SetBufferID__6BufferFUc(uVar3,DAT_100b77d3);
              _SetDataSize__6BufferFUl(uVar3,uVar9 - 10);
              lVar4 = _GetDataBuffer__6BufferFv(uVar3);
              if (lVar4 != 0) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
                sVar7 = FUN_100a3200(*(undefined4 *)(param_1 + 800),lVar4,uVar9 - 10);
              }
              if (DAT_100b77d3 == '\0') {
                _SetConnectionOpen__13NetConnectionFUc(*(undefined4 *)(param_1 + 800),1);
              }
              else if (DAT_100b77d3 == *(char *)(param_1 + 0x3bc)) {
                _SetConnectionOpen__13NetConnectionFUc(*(undefined4 *)(param_1 + 800),1);
              }
            }
            bVar1 = true;
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
            if ((*(int *)(param_1 + 800) != 0) && (cVar8 = FUN_100a3200(), cVar8 != '\0')) {
              DAT_100b77d0 = 0xffff;
              _SendData__7NetGameFP13NetConnectionUcPc
                        (param_1,*(undefined4 *)(param_1 + 800),0xb,&DAT_100b77d0);
            }
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
            iVar5 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3a6),puVar2,DAT_100b77d3);
            if (iVar5 == -1) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
              iVar5 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3aa),puVar2,DAT_100b77d3);
              if (iVar5 == -1) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
                FUN_100a3200(*(undefined4 *)(param_1 + 0x3a6),uVar3);
              }
              else if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
                FUN_100a3200(uVar3,1);
              }
            }
            else if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
              FUN_100a3200(uVar3,1);
            }
            if (sVar7 == 0) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
              sVar7 = FUN_100a3200(*(undefined4 *)(param_1 + 800),&local_30);
            }
          }
        }
      }
      else {
        _ErrorTerminate(local_2f,&DAT_100af95c);
      }
    }
    if (bVar1) {
      *(undefined1 *)(param_1 + 0xe) = 1;
      uVar6 = .glue::TickCount();
      *(undefined4 *)(param_1 + 0x398) = uVar6;
    }
  }
  return;
}


// ==== .FindNextBuffer__7NetGameFv @ 1001a430 ====

ulonglong .debug::_FindNextBuffer__7NetGameFv(int param_1)

{
  undefined *puVar1;
  undefined1 uVar2;
  ulonglong uVar3;
  
  puVar1 = PTR_PTR_100aaa30;
  uVar3 = 0;
  if (*(int *)(param_1 + 0x3a6) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    uVar3 = FUN_100a3200(*(int *)(param_1 + 0x3a6),PTR_PTR_100aaa30,*(undefined1 *)(param_1 + 0x3bb)
                        );
    if (uVar3 == 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
      uVar3 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3a6),puVar1,0);
      if (uVar3 == 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
        if ((*(char *)(param_1 + 0x3bc) != '\0') &&
           (uVar3 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3a6),puVar1), uVar3 != 0)) {
          uVar2 = _NextBufferID__7NetGameFUc(param_1,*(undefined1 *)(param_1 + 0x3bc));
          *(undefined1 *)(param_1 + 0x3bb) = uVar2;
          *(undefined1 *)(param_1 + 0x3bc) = 0;
        }
      }
      else {
        *(undefined1 *)(param_1 + 0x3bb) = 1;
      }
    }
    else {
      uVar2 = _NextBufferID__7NetGameFUc(param_1,*(undefined1 *)(param_1 + 0x3bb));
      *(undefined1 *)(param_1 + 0x3bb) = uVar2;
    }
  }
  if ((uVar3 & 0xffffffff) != 0) {
    *(int *)(param_1 + 0x33c) = *(int *)(param_1 + 0x33c) + 1;
    uVar2 = _GetBufferID__6BufferFv(uVar3);
    *(undefined1 *)(param_1 + 0x3bd) = uVar2;
  }
  return uVar3;
}


// ==== .ProcessBuffers__7NetGameFv @ 1001a590 ====

void .debug::_ProcessBuffers__7NetGameFv(int param_1)

{
  undefined *puVar1;
  int iVar2;
  char cVar3;
  int local_4c;
  int local_20 [8];
  
  puVar1 = PTR_PTR_100aaaac;
  if (((*(int *)(param_1 + 0x3a6) != 0) && (*(int *)(param_1 + 0x3aa) != 0)) &&
     (*(int *)(param_1 + 800) != 0)) {
    local_20[0] = _FindNextBuffer__7NetGameFv();
    while (local_20[0] != 0) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
      iVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0x3a6),puVar1);
      if (iVar2 != -1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200();
        _ProcessMessagesInBuffer__7NetGameFP6Buffer(param_1,local_20[0]);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x3aa),local_20[0]);
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
        iVar2 = FUN_100a3200();
        if (0x10 < iVar2) {
          _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x3aa),0,local_20);
          if (local_20[0] != 0) {
                    /* VCALL slot 0x8: __dt */
            FUN_100a3200(local_20[0],1);
          }
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x3aa),0);
        }
      }
      local_20[0] = _FindNextBuffer__7NetGameFv(param_1);
    }
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
    cVar3 = FUN_100a3200();
    if ((cVar3 == '\0') && (*(int *)(param_1 + 0x3aa) != 0)) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(int *)(param_1 + 0x3aa),*(undefined4 *)(local_4c + -0x7af0),0);
                    /* VCALL slot 0x38: AcceptConnection | BuildCourse2 | Clear | DrawDebugInfo |
                       EraseWindow | GetBounds | MakeOffScreen | RotateYTowards */
      FUN_100a3200();
    }
  }
  return;
}


// ==== .ProcessMessagesInBuffer__7NetGameFP6Buffer @ 1001a770 ====

undefined8 .debug::_ProcessMessagesInBuffer__7NetGameFP6Buffer(int param_1,undefined8 param_2)

{
  undefined8 uVar1;
  char cVar2;
  undefined8 uVar3;
  undefined1 local_30;
  byte local_2f;
  byte local_2e;
  undefined1 local_2c [44];
  
  uVar1 = _ReadFromBuffer__6BufferFPUcUl(param_2,&local_30,4);
  uVar3 = 0;
  while( true ) {
    if ((short)uVar1 != 0) break;
    uVar1 = _ReadFromBuffer__6BufferFPUcUl(param_2,&DAT_100b77d0,local_30);
    if ((short)uVar1 == 0) {
      cVar2 = _IsNetVersionValid__7NetGameFP16NetMessageHeader(param_1,&local_30);
      if (cVar2 != '\0') {
        cVar2 = _IsValidIndex__17OrderedCollectionFl(*(undefined4 *)(param_1 + 0x330),local_2f);
        if (cVar2 == '\0') {
          _ErrorTerminate(local_2f,&DAT_100af5e5);
          local_2e = local_2e & ~*(byte *)(param_1 + 0x339);
          if (local_2e != 0) {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
            cVar2 = FUN_100a3200();
            if (cVar2 != '\0') {
              _SendDataOut__7NetGameFP16NetMessageHeaderPc(param_1,&local_30,&DAT_100b77d0);
            }
          }
        }
        else {
          local_2e = local_2e & ~*(byte *)(param_1 + 0x339);
          if (local_2e != 0) {
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
            cVar2 = FUN_100a3200();
            if (cVar2 != '\0') {
              _SendDataOut__7NetGameFP16NetMessageHeaderPc(param_1,&local_30,&DAT_100b77d0);
            }
          }
          _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x32c),local_2f,local_2c);
          uVar1 = FUN_100a3200(local_2f,&DAT_100b77d0);
          *(int *)(param_1 + 0x33c) = *(int *)(param_1 + 0x33c) + 1;
          *(ushort *)(param_1 + 0x34a) = (ushort)local_2f;
        }
      }
    }
    uVar3 = uVar1;
    if ((short)uVar1 == 0) {
      uVar1 = _ReadFromBuffer__6BufferFPUcUl(param_2,&local_30,4);
    }
    else if ((short)uVar1 == -1) {
      uVar3 = 0;
    }
  }
  return uVar3;
}


// ==== .CheckForMissedAcks__7NetGameFv @ 1001a970 ====

void .debug::_CheckForMissedAcks__7NetGameFv(int param_1)

{
  short sVar1;
  char cVar2;
  undefined4 local_20 [8];
  
                    /* VCALL slot 0x4c: ChangeBackground | DrawFrame | ExpandLimits |
                       IsConnectionOpen | LocalToGlobal | MatchTargetRotation | SetupCollider |
                       WriteTheThing */
  if (((*(char *)(param_1 + 0xe) != '\0') && (*(int *)(param_1 + 0x31c) != 0)) &&
     (cVar2 = FUN_100a3200(), cVar2 != '\0')) {
    while (0 < *(short *)(param_1 + 0x354)) {
      sVar1 = *(short *)(param_1 + 0x354) + -1;
      *(short *)(param_1 + 0x354) = sVar1;
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x3a2),sVar1,local_20);
      sVar1 = _SendBuffer__7NetGameFP6BufferUc(param_1,local_20[0],0);
      if (sVar1 != 0) {
        _ErrorTerminate(sVar1,&DAT_100af98a);
      }
    }
  }
  return;
}


// ==== .NextBufferID__7NetGameFUc @ 1001aa60 ====

char .debug::_NextBufferID__7NetGameFUc(undefined8 param_1,char param_2)

{
  if ((char)(param_2 + '\x01') == -1) {
    return '\x01';
  }
  return param_2 + '\x01';
}


// ==== .ReSendJoinRequest__7NetGameFv @ 1001aab0 ====

undefined8 .debug::_ReSendJoinRequest__7NetGameFv(void)

{
  return 0;
}


// ==== .RemoveSkippedFromOrder__7NetGameFs @ 1001aaf0 ====

longlong .debug::_RemoveSkippedFromOrder__7NetGameFs(int param_1,longlong param_2)

{
  short sVar1;
  char cVar2;
  longlong lVar3;
  short sVar4;
  int local_20 [8];
  
  if (*(int *)(param_1 + 0x328) != 0) {
    lVar3 = 0;
    _Get__14Collection_gdcFlPl(*(int *)(param_1 + 0x328),0,local_20);
    sVar4 = (short)param_2;
    while (local_20[0] != 0) {
      if (local_20[0] != 0) {
        sVar1 = _GetPlayerOrder__7NetNodeFv();
        if ((sVar1 < sVar4) && (cVar2 = _IsSkipped__7NetNodeFv(local_20[0]), cVar2 != '\0')) {
          param_2 = param_2 + -1;
        }
      }
      lVar3 = lVar3 + 1;
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x328),lVar3,local_20);
    }
  }
  return param_2;
}


// ==== .GetDirectConnection__7NetGameFv @ 1001ac00 ====

undefined4 .debug::_GetDirectConnection__7NetGameFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x318);
}


// ==== .DisposeGameList__7NetGameFv @ 1001ac40 ====

void .debug::_DisposeGameList__7NetGameFv(int param_1)

{
  if (*(int *)(param_1 + 0x3c4) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x3c4),PTR_PTR_100aa8e0,0);
    if (*(int *)(param_1 + 0x3c4) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0x3c4),1);
    }
    *(undefined4 *)(param_1 + 0x3c4) = 0;
  }
  return;
}


// ==== .RequestGameDescriptions__7NetGameFss @ 1001acf0 ====

void .debug::_RequestGameDescriptions__7NetGameFss(int param_1)

{
  undefined **ppuVar1;
  int iVar2;
  undefined **local_4c;
  undefined1 local_20 [32];
  
  ppuVar1 = &_toc;
  if (*(int *)(param_1 + 0x310) != 0) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    FUN_100a3200();
                    /* VCALL slot 0x50: CheckMove | CloseConnection | CreateRadar | DoNormalMove |
                       GetHeightAtPosition | InitMaker | Invalidate | PrivateIOffScreen |
                       RecycleMissile | zPossibleTarget */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x310),0);
    if (*(int *)(param_1 + 0x310) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0x310),1);
    }
    *(undefined4 *)(param_1 + 0x310) = 0;
    ppuVar1 = local_4c;
  }
  iVar2 = _ConnectToGameLister__20OTInternetConnectionFv();
  *(int *)(param_1 + 0x310) = iVar2;
  if (iVar2 != 0) {
    _SendData__7NetGameFP13NetConnectionUcPc
              (ppuVar1[0x14fd],*(undefined4 *)(param_1 + 0x310),0xf,local_20);
  }
  return;
}


// ==== .StopListeningToGameServer__7NetGameFv @ 1001ae00 ====

void .debug::_StopListeningToGameServer__7NetGameFv(longlong param_1)

{
  _DisposeConnection__7NetGameFPP13NetConnection(param_1,param_1 + 0x310);
  return;
}


// ==== .ProcessAddGameDesc__7NetGameFUcPv @ 1001ae60 ====

undefined8 .debug::_ProcessAddGameDesc__7NetGameFUcPv(undefined8 param_1,undefined4 *param_2)

{
  _AddNewGameDesc(*param_2,(int)param_2 + 0x4a);
  return 0;
}


// ==== .ProcessChangeGameDescIndex__7NetGameFUcPv @ 1001aed0 ====

undefined8 .debug::_ProcessChangeGameDescIndex__7NetGameFUcPv(undefined8 param_1,short *param_2)

{
  short sVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  
  uVar3 = 1;
  uVar2 = 1;
  sVar1 = *param_2;
  if (sVar1 == 0) {
    uVar3 = 0;
  }
  else if ((int)sVar1 == param_2[1] + -1) {
    uVar2 = 0;
  }
  _CheckPrevNextHilites(sVar1,uVar3,uVar2);
  return 0;
}


// ==== .IsNetVersionValid__7NetGameFP16NetMessageHeader @ 1001af70 ====

undefined8 .debug::_IsNetVersionValid__7NetGameFP16NetMessageHeader(undefined8 param_1,int param_2)

{
  if (*(char *)(param_2 + 3) == '\a') {
    return 1;
  }
  return 0;
}


// ==== .ProcessIgnoredMessage__7NetGameFUcPv @ 1001afd0 ====

undefined8 .debug::_ProcessIgnoredMessage__7NetGameFUcPv(void)

{
  return 0;
}


// ==== .HasOurNodeAccepted__7NetGameFv @ 1001b010 ====

undefined8 .debug::_HasOurNodeAccepted__7NetGameFv(int param_1)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x324) != 0) {
    uVar1 = _GetAccepted__7NetNodeFv();
  }
  return uVar1;
}


// ==== .IsAboutToPulse__7NetGameFv @ 1001b080 ====

undefined1 .debug::_IsAboutToPulse__7NetGameFv(int param_1)

{
  return *(undefined1 *)(param_1 + 0x352);
}


// ==== .CloseoutGameRanger__7NetGameFl @ 1001b0c0 ====

void .debug::_CloseoutGameRanger__7NetGameFl(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  
  ppuVar1 = &_toc;
  if (*(char *)(param_1 + 0x338) != '\0') {
    uVar2 = _GetPlayerNumber__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
    FUN_100a0ea4((int)param_2 == (int)uVar2,uVar2);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x328),ppuVar1[-0x1e6b],param_2);
    FUN_100a0f74();
    if (*(char *)(param_1 + 0xc) != '\0') {
      FUN_100a10e8();
    }
  }
  return;
}


// ==== .DealWithScores__7NetGameFll @ 1001b190 ====

undefined8 .debug::_DealWithScores__7NetGameFll(undefined8 param_1,int param_2)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  char cVar4;
  
  ppuVar1 = &_toc;
  uVar2 = _GetPlayerNumber__7NetNodeFv();
  _GetNetGame__4GameFv(ppuVar1[0x14d4]);
  uVar3 = _GetMyNode__7NetGameFv();
  cVar4 = _IsSameNode__7NetNodeFP7NetNode(param_1,uVar3);
  if (cVar4 == '\0') {
    FUN_100a0ef8(param_2 == (int)uVar2,uVar2);
  }
  return 0;
}


// ==== .EndNetGame__7NetGameFv @ 1001b250 ====

void .debug::_EndNetGame__7NetGameFv(int param_1)

{
  if (*(char *)(param_1 + 0xf) != '\0') {
    .glue::CloseOpenTransportInContext(0);
    *(undefined1 *)(param_1 + 0xf) = 0;
  }
  return;
}
