// ==== .__ct__12GridzNetGameFv @ 1001b2d0 ====

undefined4 * .debug::___ct__12GridzNetGameFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__7NetGameFv();
  *param_1 = ppuVar1 + -0xa8b;
  param_1[0xf2] = 0;
  param_1[0xf3] = 0;
  *(undefined2 *)(param_1 + 0xf4) = 1;
  return param_1;
}


// ==== .__dt__12GridzNetGameFv @ 1001b350 ====

undefined4 * .debug::___dt__12GridzNetGameFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100af9a4;
    if (param_1[0xf2] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0xf2],1);
      param_1[0xf2] = 0;
    }
    if (param_1[0xf3] != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(param_1[0xf3],1);
      param_1[0xf3] = 0;
    }
    ___dt__7NetGameFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .InitMessageHandlers__12GridzNetGameFv @ 1001b440 ====

undefined8 .debug::_InitMessageHandlers__12GridzNetGameFv(undefined8 param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  undefined8 uVar4;
  
  puVar2 = PTR_PTR_100aab50;
  puVar1 = PTR_PTR_100aaae8;
  ppuVar3 = &_toc;
  uVar4 = _InitMessageHandlers__7NetGameFv();
  if ((short)uVar4 == 0) {
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,1,puVar2,0x48);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,2,puVar2,0x6a);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,3,puVar2,0x4c);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x21,ppuVar3[-0x1e21],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,5,ppuVar3[-0x1e22],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,7,ppuVar3[-0x1e23],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x15,ppuVar3[-0x1e24],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x5b,ppuVar3[-0x1e25],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x5c,ppuVar3[-0x1e26],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x40,ppuVar3[-0x1e27],0x42);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x41,ppuVar3[-0x1e28],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x42,ppuVar3[-0x1e29],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x43,ppuVar3[-0x1e2a],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x5d,ppuVar3[-0x1e2b],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x45,ppuVar3[-0x1e2c],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x44,ppuVar3[-0x1e2d],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x58,ppuVar3[-0x1e2e],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x59,ppuVar3[-0x1e2f],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x5a,ppuVar3[-0x1e30],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x46,ppuVar3[-0x1e31],0xc);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x47,ppuVar3[-0x1e32],8);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x48,ppuVar3[-0x1e33],8);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x49,ppuVar3[-0x1e34],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x4a,ppuVar3[-0x1e35],8);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x4b,ppuVar3[-0x1e36],0x12);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x4c,ppuVar3[-0x1e37],0xc);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x4d,ppuVar3[-0x1e38],6);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x4e,ppuVar3[-0x1e39],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x4f,puVar1,4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x5f,puVar1,4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x50,ppuVar3[-0x1e3b],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x53,ppuVar3[-0x1e3c],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x54,ppuVar3[-0x1e3d],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x51,ppuVar3[-0x1e3e],6);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x52,ppuVar3[-0x1e3f],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x55,ppuVar3[-0x1e40],2);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x56,ppuVar3[-0x1e41],4);
    _AddMessageHandler__7NetGameFsPFUcPv_sl(param_1,0x57,ppuVar3[-0x1e42],2);
  }
  return uVar4;
}


// ==== .SendChatMessage__12GridzNetGameFPUc @ 1001b870 ====

void .debug::_SendChatMessage__12GridzNetGameFPUc(int param_1,undefined8 param_2)

{
  undefined1 local_60 [2];
  undefined1 auStack_5e [94];
  
  _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  _CopyPascalString(auStack_5e,param_2);
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x40,local_60);
  return;
}


// ==== .ProcessChatMessage__12GridzNetGameFUcPv @ 1001b920 ====

undefined8 .debug::_ProcessChatMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  uint local_13c;
  byte local_110 [272];
  
  uVar1 = DAT_100b7720;
  if (*(int *)(DAT_100b77c4 + 0x328) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    uVar3 = FUN_100a3200(*(int *)(DAT_100b77c4 + 0x328),PTR_PTR_100aaa50,*param_2);
    uVar2 = (ulonglong)local_13c;
    if ((uVar3 & 0xffffffff) != 0) {
      _GetHandle__7NetNodeFPUc(uVar3,local_110);
      _PL_strcat(local_110,uVar2 - 0x2a08);
      _PL_strcat(local_110,param_2 + 1);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
      FUN_100a3200(uVar1,local_110);
    }
  }
  return 0;
}


// ==== .GetHandle__12GridzNetGameFPUc @ 1001ba30 ====

void .debug::_GetHandle__12GridzNetGameFPUc(int param_1)

{
  _GetHandle__7NetNodeFPUc(*(undefined4 *)(param_1 + 0x324));
  return;
}


// ==== .DisplayPlayerHandles__12GridzNetGameFv @ 1001ba90 ====

/* WARNING: Removing unreachable block (ram,0x1001bc90) */

void .debug::_DisplayPlayerHandles__12GridzNetGameFv(int param_1)

{
  undefined *puVar1;
  undefined4 uVar2;
  longlong lVar3;
  char cVar8;
  int iVar5;
  short sVar6;
  longlong lVar4;
  undefined2 uVar7;
  short sVar9;
  int local_150;
  int local_14c;
  undefined1 local_148 [4];
  undefined1 auStack_144 [4];
  undefined1 local_140 [2];
  ushort uStack_13e;
  undefined1 local_13c [4];
  float local_138;
  float local_134;
  undefined1 auStack_128 [296];
  
  uVar2 = DAT_100b7720;
  puVar1 = PTR_DAT_100ab124;
  lVar3 = _GetPlayerHandlesCollection__13PowerGridGameFv(DAT_100b7720);
  if ((lVar3 == 0) || (*(int *)(param_1 + 0x328) == 0)) {
    _DisplayColorBalls__12GridzNetGameFv(param_1);
  }
  else {
    for (sVar9 = 0; sVar9 < 10; sVar9 = sVar9 + 1) {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x328),sVar9,&local_150);
      _Get__14Collection_gdcFlPl(lVar3,sVar9,&local_14c);
      if (local_14c != 0) {
        if (local_150 == 0) {
          _SetText__14TextBackgroundFPUc(local_14c,&DAT_100af9cd);
        }
        else {
          cVar8 = _IsSkipped__7NetNodeFv();
          if (cVar8 == '\0') {
            _GetHandle__7NetNodeFPUc(local_150,auStack_128);
            _SetText__14TextBackgroundFPUc(local_14c,auStack_128);
            _SetForeColor__14TextBackgroundFsss(local_14c,0xffffffffffffffff,0xffffffffffffffff,0);
            iVar5 = _GetNodeThing__7NetNodeFv(local_150);
            if ((iVar5 == 0) && (lVar4 = _GetMaker__4GameFv(uVar2), lVar4 != 0)) {
              _GetPosition__5ThingFP5RwV3d(local_14c,&local_138);
              local_138 = local_138 - *(float *)puVar1;
              local_134 = local_134 + *(float *)(puVar1 + 4);
              _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
                        ((double)local_138,(double)local_134,(double)*(float *)(puVar1 + 8),lVar4,
                         local_148,auStack_144,0x89,6);
              _SetNodeThing__7NetNodeFP5Thing(local_150,0);
              if (local_150 == *(int *)(param_1 + 0x324)) {
                uVar7 = _GetPlayerOrder__7NetNodeFv();
                _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x3c8),uVar7,local_140);
                _SetTransferMode__10BackgroundFs(0,uStack_13e | 0x24);
              }
              else {
                _GetPlayerOrder__7NetNodeFv(local_150);
                _ProcessRequestColor__12GridzNetGameFUcPv(0x5d,local_13c);
              }
            }
          }
          else {
            _SetText__14TextBackgroundFPUc(local_14c,&DAT_100af9cd);
            iVar5 = _GetNodeThing__7NetNodeFv(local_150);
            if ((iVar5 != 0) && (sVar6 = _GetClassType__9GDCObjectFv(), sVar6 == 0x89)) {
              _UseThing__5ThingFUc(iVar5,0);
              _SetNodeThing__7NetNodeFP5Thing(local_150,0);
              if (iVar5 != 0) {
                    /* VCALL slot 0x8: __dt */
                FUN_100a3200(iVar5,1);
              }
            }
          }
        }
      }
    }
  }
  return;
}


// ==== .ProcessAddPlayer__12GridzNetGameFUcPv @ 1001bdb0 ====

undefined8 .debug::_ProcessAddPlayer__12GridzNetGameFUcPv(void)

{
  int iVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  
  iVar1 = DAT_100b77c4;
  ppuVar2 = &_toc;
  uVar3 = _ProcessAddPlayer__7NetGameFUcPv();
  _DisplayPlayerHandles__12GridzNetGameFv(iVar1);
  if (*(char *)(iVar1 + 0xc) != '\0') {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(ppuVar2[0x14d5],0x6d82);
  }
  return uVar3;
}


// ==== .ProcessBoardSizeMessage__12GridzNetGameFUcPv @ 1001be60 ====

undefined8
.debug::_ProcessBoardSizeMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  char cVar3;
  
  iVar1 = DAT_100b77c4;
  ppuVar2 = &_toc;
  cVar3 = _HaveAllNodesAccepted__7NetGameFv(DAT_100b77c4);
  if ((cVar3 == '\0') &&
     (_NetSetBoardSize__13PowerGridGameFs(ppuVar2[0x14d4],*param_2), *(char *)(iVar1 + 0xc) != '\0')
     ) {
    _ResetAcceptStates__7NetGameFv(iVar1);
  }
  return 0;
}


// ==== .ProcessEnemyCountMessage__12GridzNetGameFUcPv @ 1001bf20 ====

undefined8
.debug::_ProcessEnemyCountMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  char cVar3;
  
  iVar1 = DAT_100b77c4;
  ppuVar2 = &_toc;
  cVar3 = _HaveAllNodesAccepted__7NetGameFv(DAT_100b77c4);
  if ((cVar3 == '\0') &&
     (_NetSetEnemyCount__13PowerGridGameFs(ppuVar2[0x14d4],*param_2), *(char *)(iVar1 + 0xc) != '\0'
     )) {
    _ResetAcceptStates__7NetGameFv(iVar1);
  }
  return 0;
}


// ==== .ProcessConnectToNext__12GridzNetGameFUcPv @ 1001bfe0 ====

undefined8 .debug::_ProcessConnectToNext__12GridzNetGameFUcPv(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined8 uVar3;
  
  iVar2 = DAT_100b77c4;
  uVar1 = DAT_100b7720;
  uVar3 = _ProcessConnectToNext__7NetGameFUcPv();
  if (*(char *)(iVar2 + 0xc) != '\0') {
    _SendGameState__13PowerGridGameFv(uVar1);
  }
  return uVar3;
}


// ==== .ProcessColorChange__12GridzNetGameFUcPv @ 1001c080 ====

undefined8 .debug::_ProcessColorChange__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  int iVar2;
  undefined **ppuVar3;
  char cVar6;
  ulonglong uVar4;
  ulonglong uVar5;
  
  iVar2 = DAT_100b77c4;
  uVar1 = DAT_100b7720;
  ppuVar3 = &_toc;
  cVar6 = _HaveAllNodesAccepted__7NetGameFv(DAT_100b77c4);
  if (cVar6 == '\0') {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    uVar4 = FUN_100a3200(*(undefined4 *)(iVar2 + 0x328),ppuVar3[-0x1e60],*param_2);
    if (uVar4 != 0) {
      uVar5 = _GetNodeThing__7NetNodeFv();
      if ((uVar5 & 0xffffffff) != 0) {
        _SetTransferMode__10BackgroundFs(uVar5,param_2[1]);
      }
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(*(undefined4 *)(iVar2 + 0x3c8),param_2[1],*param_2);
      if ((uVar4 & 0xffffffff) == (ulonglong)*(uint *)(iVar2 + 0x324)) {
        _SetPlayerColor__13PowerGridGameFs(uVar1,param_2[1]);
      }
    }
    if (*(char *)(iVar2 + 0xc) != '\0') {
      _ResetAcceptStates__7NetGameFv(iVar2);
    }
  }
  return 0;
}


// ==== .SendPlayerColors__12GridzNetGameFv @ 1001c1c0 ====

void .debug::_SendPlayerColors__12GridzNetGameFv(void)

{
  if (*(int *)(DAT_100b77c4 + 0x328) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(DAT_100b77c4 + 0x328),PTR_PTR_100aaac4,0);
  }
  return;
}


// ==== .SendPlayerColor__12GridzNetGameFll @ 1001c240 ====

undefined8 .debug::_SendPlayerColor__12GridzNetGameFll(longlong param_1)

{
  undefined4 uVar1;
  longlong lVar2;
  short sVar4;
  undefined8 uVar3;
  undefined1 local_20 [32];
  
  uVar1 = DAT_100b77c4;
  if (param_1 != 0) {
    lVar2 = _GetNodeThing__7NetNodeFv();
    if ((lVar2 != 0) && (sVar4 = _GetClassType__9GDCObjectFv(), sVar4 == 0x89)) {
      _GetPlayerOrder__7NetNodeFv(param_1);
      _GetTransferMode__10BackgroundFv(lVar2);
      uVar3 = _GetOutConnection__7NetGameFv(uVar1);
      _SendData__7NetGameFP13NetConnectionUcPc(uVar1,uVar3,0x43,local_20);
    }
  }
  return 0;
}


// ==== .ChangeColorBall__12GridzNetGameFs @ 1001c330 ====

void .debug::_ChangeColorBall__12GridzNetGameFs(int param_1,undefined8 param_2)

{
  longlong lVar1;
  short sVar2;
  
  lVar1 = _GetNodeThing__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  if ((lVar1 != 0) && (sVar2 = _GetClassType__9GDCObjectFv(), sVar2 == 0x89)) {
    _SetTransferMode__10BackgroundFs(lVar1,param_2);
  }
  if (*(int *)(param_1 + 0x3c8) != 0) {
    sVar2 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
    if (sVar2 == -1) {
      sVar2 = 1;
    }
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x3c8),(short)param_2,sVar2);
  }
  return;
}


// ==== .ProcessTokenCountMessage__12GridzNetGameFUcPv @ 1001c420 ====

undefined8
.debug::_ProcessTokenCountMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  char cVar3;
  
  iVar1 = DAT_100b77c4;
  ppuVar2 = &_toc;
  cVar3 = _HaveAllNodesAccepted__7NetGameFv(DAT_100b77c4);
  if ((cVar3 == '\0') &&
     (_NetSetTokenCount__13PowerGridGameFs(ppuVar2[0x14d4],*param_2), *(char *)(iVar1 + 0xc) != '\0'
     )) {
    _ResetAcceptStates__7NetGameFv(iVar1);
  }
  return 0;
}


// ==== .HandleAllAccepted__12GridzNetGameFv @ 1001c4e0 ====

void .debug::_HandleAllAccepted__12GridzNetGameFv(int param_1)

{
  _HandleAllAccepted__7NetGameFv();
  *(undefined1 *)(param_1 + 0xd) = 0;
  if (*(char *)(param_1 + 0xc) != '\0') {
    if (*(int *)(param_1 + 0x314) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
      FUN_100a3200();
    }
    _SendShortMessage__7NetGameFss(param_1,0x16,*(undefined2 *)(param_1 + 0x3be));
    *(undefined2 *)(param_1 + 0x3be) = 0;
  }
  return;
}


// ==== .ProcessAcceptState__12GridzNetGameFUcPv @ 1001c5a0 ====

undefined8 .debug::_ProcessAcceptState__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  undefined *puVar2;
  int iVar3;
  int iVar4;
  ulonglong uVar5;
  longlong lVar6;
  short sVar10;
  undefined8 uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  int local_5c;
  undefined1 local_30 [48];
  
  iVar3 = DAT_100b77c4;
  puVar2 = PTR_PTR_100aaac0;
  iVar1 = *(int *)(DAT_100b77c4 + 0x328);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  if ((iVar1 != 0) && (uVar5 = FUN_100a3200(iVar1,PTR_PTR_100aaa50,*param_2), uVar5 != 0)) {
    iVar4 = local_5c;
    _SetAccepted__7NetNodeFUc(uVar5,param_2[1] & 0xff);
    lVar6 = _GetNodeThing__7NetNodeFv(uVar5);
    if ((lVar6 != 0) && (sVar10 = _GetClassType__9GDCObjectFv(), sVar10 == 0x89)) {
      uVar7 = _GetTransferMode__10BackgroundFv(lVar6);
      if (param_2[1] == 0) {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
        FUN_100a3200(lVar6,0,uVar7);
        iVar4 = local_5c;
      }
      else {
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
        FUN_100a3200(lVar6,1,uVar7);
        iVar4 = local_5c;
      }
    }
    if (param_2[1] != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(iVar1,*(undefined4 *)(iVar4 + -0x79a8),local_30);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(iVar3);
    }
    if (((uVar5 & 0xffffffff) == (ulonglong)*(uint *)(iVar3 + 0x324)) &&
       (lVar6 = _GetInUseThings__5ThingFv(), lVar6 != 0)) {
      uVar5 = FUN_100a3200(lVar6,puVar2,0x4253495a);
      uVar8 = FUN_100a3200(lVar6,puVar2,0x48424c50);
      uVar9 = FUN_100a3200(lVar6,puVar2,0x54494d50);
      if (((uVar5 & 0xffffffff) != 0) &&
         (((uVar8 & 0xffffffff) != 0 && ((uVar9 & 0xffffffff) != 0)))) {
        if (param_2[1] == 0) {
          _SetCommand__5ThingFs(uVar5,0x349);
          _SetCommand__5ThingFs(uVar8,2);
          _SetCommand__5ThingFs(uVar9,2);
        }
        else {
          _SetCommand__5ThingFs(uVar5,0);
          _SetCommand__5ThingFs(uVar8,0);
          _SetCommand__5ThingFs(uVar9,0);
        }
      }
    }
  }
  return 0;
}


// ==== .ProcessTextureChange__12GridzNetGameFUcPv @ 1001c830 ====

undefined8
.debug::_ProcessTextureChange__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
  FUN_100a3200(*(undefined4 *)(DAT_100b77c4 + 0x3cc),param_2[1],*param_2);
  return 0;
}


// ==== .Init__12GridzNetGameFPUc @ 1001c8c0 ====

undefined8 .debug::_Init__12GridzNetGameFPUc(int param_1)

{
  undefined8 uVar1;
  short sVar2;
  
  uVar1 = _Init__7NetGameFPUc();
  if ((short)uVar1 == 0) {
    _CreateCollection__17OrderedCollectionFPP17OrderedCollectionl(param_1 + 0x3c8,9);
    _CreateCollection__17OrderedCollectionFPP17OrderedCollectionl(param_1 + 0x3cc,9);
    for (sVar2 = 0; sVar2 < 9; sVar2 = sVar2 + 1) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x3c8),0);
    }
  }
  return uVar1;
}


// ==== .GetPlayerColor__12GridzNetGameFs @ 1001c990 ====

undefined2 .debug::_GetPlayerColor__12GridzNetGameFs(int param_1,undefined2 param_2)

{
  char cVar1;
  undefined1 local_20 [2];
  undefined2 uStack_1e;
  
  cVar1 = _IsValidIndex__17OrderedCollectionFl(*(undefined4 *)(param_1 + 0x3c8),param_2);
  if (cVar1 == '\0') {
    uStack_1e = 0x24;
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x3c8),param_2,local_20);
  }
  return uStack_1e;
}


// ==== .GetPlayerTexture__12GridzNetGameFs @ 1001ca40 ====

undefined2 .debug::_GetPlayerTexture__12GridzNetGameFs(int param_1,undefined2 param_2)

{
  char cVar1;
  undefined1 local_20 [2];
  undefined2 uStack_1e;
  
  cVar1 = _IsValidIndex__17OrderedCollectionFl(*(undefined4 *)(param_1 + 0x3cc),param_2);
  if (cVar1 == '\0') {
    uStack_1e = 2;
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x3cc),param_2,local_20);
  }
  return uStack_1e;
}


// ==== .ChangeMyTexture__12GridzNetGameFs @ 1001caf0 ====

void .debug::_ChangeMyTexture__12GridzNetGameFs(int param_1,undefined2 param_2)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0x3cc) != 0) {
    sVar1 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
    if (sVar1 != -1) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x3cc),param_2);
    }
  }
  return;
}


// ==== .ProcessMoveXZ__12GridzNetGameFUcPv @ 1001cba0 ====

undefined8 .debug::_ProcessMoveXZ__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar3;
  longlong lVar1;
  short sVar4;
  undefined8 uVar2;
  double dVar5;
  double dVar6;
  undefined1 auStack_30 [4];
  float local_2c;
  
  if (param_2[1] == 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    iVar3 = FUN_100a3200(*(undefined4 *)(DAT_100b77c4 + 0x328),PTR_PTR_100aaa50,*param_2);
    if (((iVar3 != 0) && (lVar1 = _GetNodeThing__7NetNodeFv(), lVar1 != 0)) &&
       (sVar4 = _GetClassType__9GDCObjectFv(), sVar4 == 0xa3)) {
      uVar2 = _GetController__5ThingFv(lVar1);
      _GetPosition__5ThingFP5RwV3d(lVar1,auStack_30);
      dVar5 = (double).glue::Fix2X(*(undefined4 *)(param_2 + 4));
      dVar6 = (double)(float)dVar5;
      dVar5 = (double).glue::Fix2X(*(undefined4 *)(param_2 + 2));
      _SetNextPosition__15NetPGControllerFfff((double)(float)dVar5,(double)local_2c,dVar6,uVar2);
    }
  }
  return 0;
}


// ==== .ProcessSetCurrentEnergy__12GridzNetGameFUcPv @ 1001ccd0 ====

undefined8
.debug::_ProcessSetCurrentEnergy__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  uVar1 = _GetThingFromOrder__7NetGameFs(DAT_100b77c4,*param_2);
  if ((uVar1 & 0xffffffff) != 0) {
    _SetCurrentEnergy__17PlayerPieceSpriteFUl(uVar1,*(undefined4 *)(param_2 + 1));
  }
  return 0;
}


// ==== .SendCurrentEnergy__12GridzNetGameFUl @ 1001cd70 ====

void .debug::_SendCurrentEnergy__12GridzNetGameFUl(int param_1)

{
  undefined1 local_20 [32];
  
  _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x4d,local_20);
  return;
}


// ==== .SendRequestPost__12GridzNetGameFsss @ 1001ce10 ====

void .debug::_SendRequestPost__12GridzNetGameFsss(int param_1)

{
  undefined2 uVar1;
  short sVar2;
  short sVar3;
  undefined1 local_30 [48];
  
  uVar1 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  sVar2 = _OrderToObjectIDBase__12GridzNetGameFs(param_1,uVar1);
  sVar3 = _GetNextObjectID__9GDCObjectFss(sVar2,*(undefined2 *)(param_1 + 0x3d0));
  *(short *)(param_1 + 0x3d0) = sVar3 - sVar2;
  sVar3 = _GetNextObjectID__9GDCObjectFss(sVar2,sVar3 - sVar2);
  *(short *)(param_1 + 0x3d0) = sVar3 - sVar2;
  if (*(char *)(param_1 + 0xc) == '\0') {
    _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x47,local_30)
    ;
  }
  else {
    _ProcessRequestPost__12GridzNetGameFUcPv(0x47,local_30);
  }
  return;
}


// ==== .ProcessRequestPost__12GridzNetGameFUcPv @ 1001cf30 ====

undefined8 .debug::_ProcessRequestPost__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  undefined8 uVar2;
  longlong lVar3;
  ulonglong uVar4;
  longlong lVar5;
  short sVar7;
  ulonglong uVar6;
  undefined1 local_30 [48];
  
  iVar1 = DAT_100b77c4;
  if (*(char *)(DAT_100b77c4 + 0xc) != '\0') {
    uVar2 = _ObjectIDToPlayerOrder__12GridzNetGameFs(DAT_100b77c4,*param_2);
    lVar3 = _GetThingFromOrder__7NetGameFs(iVar1,uVar2);
    if (lVar3 != 0) {
      if (*(char *)(iVar1 + 0xc) == '\0') {
        uVar4 = (ulonglong)*(uint *)(iVar1 + 0x394) +
                (longlong)((short)uVar2 + -1) * (longlong)*(int *)(iVar1 + 0x36e);
      }
      else {
        uVar4 = _GetNetGameTime__7NetGameFv(iVar1);
      }
      uVar2 = _GetOwner__11PieceSpriteFv(lVar3);
      lVar5 = _GetPostThing__5BoardFll
                        (DAT_100b8abc,*(undefined1 *)(param_2 + 1),*(undefined1 *)((int)param_2 + 3)
                        );
      if (lVar5 != 0) {
        sVar7 = _GetOwner__11PieceSpriteFv();
        if ((short)uVar2 != sVar7) {
          sVar7 = _GetCurrentArmor__11PieceSpriteFv(lVar5);
          if (sVar7 < 0x15) {
            uVar6 = _GetPlantTime__10PostSpriteFv(lVar5);
            if ((uVar4 & 0xffffffff) < (uVar6 & 0xffffffff)) {
              _GetObjectID__9GDCObjectFv(lVar5);
              _ProcessHitPostMessage__12GridzNetGameFUcPv(0x5e,local_30);
            }
          }
        }
      }
      lVar5 = _PlantPost__5BoardFllss
                        (DAT_100b8abc,*(undefined1 *)(param_2 + 1),*(undefined1 *)((int)param_2 + 3)
                         ,uVar2,*(undefined1 *)(param_2 + 2));
      if (lVar5 != 0) {
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
        FUN_100a3200(lVar5,*param_2);
        _SetPlantTime__10PostSpriteFUl(lVar5,uVar4);
        uVar2 = _GetController__5ThingFv(lVar5);
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
        FUN_100a3200(uVar2,param_2[3]);
        uVar2 = _GetOutConnection__7NetGameFv(iVar1);
        _SendData__7NetGameFP13NetConnectionUcPc(iVar1,uVar2,0x48,param_2);
        _TakeEnergy__17PlayerPieceSpriteFUlUc(lVar3,1,0);
      }
    }
  }
  return 0;
}


// ==== .ProcessPlantPost__12GridzNetGameFUcPv @ 1001d160 ====

undefined8 .debug::_ProcessPlantPost__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  undefined8 uVar2;
  longlong lVar3;
  longlong lVar4;
  undefined2 uVar5;
  short sVar6;
  
  uVar1 = DAT_100b77c4;
  uVar2 = _ObjectIDToPlayerOrder__12GridzNetGameFs(DAT_100b77c4,*param_2);
  lVar3 = _GetThingFromOrder__7NetGameFs(uVar1,uVar2);
  if (lVar3 != 0) {
    _DestroyPost__5BoardFssUc
              (DAT_100b8abc,*(undefined1 *)(param_2 + 1),*(undefined1 *)((int)param_2 + 3),1);
    uVar2 = _GetOwner__11PieceSpriteFv(lVar3);
    lVar4 = _ForcePlantPost__5BoardFllss
                      (DAT_100b8abc,*(undefined1 *)(param_2 + 1),*(undefined1 *)((int)param_2 + 3),
                       uVar2,*(undefined1 *)(param_2 + 2));
    sVar6 = (short)uVar2;
    if (lVar4 == 0) {
      lVar3 = _GetPostThing__5BoardFll
                        (DAT_100b8abc,*(undefined1 *)(param_2 + 1),*(undefined1 *)((int)param_2 + 3)
                        );
      if (lVar3 == 0) {
        _ErrorCodeAlert(sVar6,0x100afa29);
      }
      else {
        _ErrorCodeAlert(sVar6,0x100af9dd);
        uVar5 = _GetOwner__11PieceSpriteFv(lVar3);
        _ErrorTerminate(uVar5,0x100afa0c);
      }
    }
    else {
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
      FUN_100a3200(lVar4,*param_2);
      uVar2 = _GetController__5ThingFv(lVar4);
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
      FUN_100a3200(uVar2,param_2[3]);
      if (sVar6 == 1) {
        _TakeEnergy__17PlayerPieceSpriteFUlUc(lVar3,1,0);
      }
    }
  }
  return 0;
}


// ==== .OrderToObjectIDBase__12GridzNetGameFs @ 1001d300 ====

short .debug::_OrderToObjectIDBase__12GridzNetGameFs(undefined8 param_1,short param_2)

{
  return (0xe - param_2) * 0x1000;
}


// ==== .ObjectIDToPlayerOrder__12GridzNetGameFs @ 1001d350 ====

short .debug::_ObjectIDToPlayerOrder__12GridzNetGameFs(undefined8 param_1,uint param_2)

{
  return 0xe - (short)((int)(param_2 & 0xffff) >> 0xc);
}


// ==== .SendMakeRobotMessage__12GridzNetGameFP5Thing @ 1001d3b0 ====

void .debug::_SendMakeRobotMessage__12GridzNetGameFP5Thing(int param_1,longlong param_2)

{
  undefined8 uVar1;
  float local_30 [2];
  float local_28;
  undefined1 local_24 [36];
  
  if (param_2 != 0) {
    uVar1 = _GetController__5ThingFv(param_2);
    _GetObjectID__9GDCObjectFv(param_2);
    _GetObjectID__9GDCObjectFv(uVar1);
    _GetPosition__5ThingFP5RwV3d(param_2,local_30);
    .glue::X2Fix((double)local_30[0]);
    .glue::X2Fix((double)local_28);
    _GetRotationY__5ThingFv(param_2);
    .glue::X2Fix();
    _GetType__5ThingFv(param_2);
    _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x4b,local_24)
    ;
  }
  return;
}


// ==== .ProcessMakeRobotMessage__12GridzNetGameFUcPv @ 1001d4d0 ====

undefined8
.debug::_ProcessMakeRobotMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined8 uVar3;
  longlong lVar4;
  int local_6c;
  undefined1 local_40 [64];
  
  uVar2 = DAT_100b77c4;
  uVar1 = DAT_100b7720;
  uVar3 = _ObjectIDToPlayerOrder__12GridzNetGameFs(DAT_100b77c4,*param_2);
  lVar4 = _GetThingFromOrder__7NetGameFs(uVar2,uVar3);
  if (lVar4 == 0) {
    _ErrorTerminate((short)uVar3,0x100afa8b);
  }
  else {
    .glue::Fix2X(*(undefined4 *)(param_2 + 5));
    .glue::Fix2X(*(undefined4 *)(param_2 + 7));
    .glue::Fix2X(*(undefined4 *)(param_2 + 3));
    uVar3 = _GetOwner__11PieceSpriteFv(lVar4);
    lVar4 = _MakeRobot__13PowerGridGameFssP5RwV3dss
                      (uVar1,param_2[2],uVar3,local_40,*param_2,param_2[1]);
    if (lVar4 == 0) {
      _ErrorTerminate(param_2[2],0x100afa57);
    }
    else {
      _RotateToY__5ThingFf
                ((double)(float)((double)CONCAT44(0x43300000,*(uint *)(param_2 + 3) ^ 0x80000000) -
                                **(double **)(local_6c + -0x72b0)));
      uVar3 = _GetController__5ThingFv(lVar4);
      _SetNetObjectState__21RobotWorkerControllerFUc(uVar3,1);
    }
  }
  return 0;
}


// ==== .EncodeState__12GridzNetGameFP5Thing @ 1001d660 ====

ulonglong .debug::_EncodeState__12GridzNetGameFP5Thing(undefined8 param_1,longlong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  float local_20;
  float local_1c;
  float local_18;
  
  uVar4 = 0;
  if (param_2 != 0) {
    _GetPosition__5ThingFP5RwV3d(param_2,&local_20);
    uVar4 = .glue::X2Fix((double)local_20);
    uVar1 = .glue::X2Fix((double)local_1c);
    uVar2 = .glue::X2Fix((double)local_18);
    _GetRotationY__5ThingFv(param_2);
    uVar3 = .glue::X2Fix();
    uVar4 = (uVar4 & 0xffffffff) >> 0xf & 0x1ff | 0xffffffff80000000 |
            (uVar2 & 0xffffffff) >> 6 & 0x3fe00 | (uVar1 & 0x78000) << 3 | (uVar3 & 0x1f00000) << 2;
  }
  return uVar4;
}


// ==== .DecodeState__12GridzNetGameFP5ThingUl @ 1001d760 ====

void .debug::_DecodeState__12GridzNetGameFP5ThingUl
               (undefined8 param_1,longlong param_2,ulonglong param_3)

{
  double dVar1;
  double dVar2;
  double dVar3;
  
  if ((param_2 != 0) && ((param_3 & 0xffffffff) != 0)) {
    dVar1 = (double).glue::Fix2X((param_3 & 0x3fe00) << 6);
    dVar2 = (double)(float)dVar1;
    dVar1 = (double).glue::Fix2X((param_3 & 0xffffffff) >> 3 & 0x78000);
    dVar3 = (double)(float)dVar1;
    dVar1 = (double).glue::Fix2X((param_3 & 0x1ff) << 0xf);
    _MoveTo__5ThingFfff((double)(float)dVar1,dVar3,dVar2,param_2);
    dVar1 = (double).glue::Fix2X((param_3 & 0xffffffff) >> 2 & 0x1f00000);
    _RotateToY__5ThingFf((double)(float)dVar1,param_2);
    _BuildCollisionBox__5ThingFv(param_2);
  }
  return;
}


// ==== .EncodeAndSendState__12GridzNetGameFP5Things @ 1001d860 ====

void .debug::_EncodeAndSendState__12GridzNetGameFP5Things(int param_1)

{
  undefined1 local_20 [32];
  
  if (*(char *)(param_1 + 0x352) != '\0') {
    _EncodeState__12GridzNetGameFP5Thing();
    _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x51,local_20)
    ;
  }
  return;
}


// ==== .ProcessChangeRobotState__12GridzNetGameFUcPv @ 1001d900 ====

undefined8
.debug::_ProcessChangeRobotState__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  uVar1 = _GetObject__9GDCObjectFs(*param_2);
  if ((uVar1 & 0xffffffff) != 0) {
    _SetEncodedState__21RobotWorkerControllerFUl(uVar1,*(undefined4 *)(param_2 + 1));
  }
  return 0;
}


// ==== .ProcessActivatePost__12GridzNetGameFUcPv @ 1001d990 ====

undefined8 .debug::_ProcessActivatePost__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  longlong lVar1;
  undefined8 uVar2;
  undefined2 local_20;
  undefined2 local_1e;
  undefined1 auStack_1c [28];
  
  lVar1 = _GetObject__9GDCObjectFs(*param_2);
  if (lVar1 != 0) {
    _GetPosition__5ThingFP5RwV3d(lVar1,auStack_1c);
    _World2Tile(auStack_1c,&local_20,&local_1e);
    uVar2 = _GetOwner__11PieceSpriteFv(lVar1);
    _ActivatePost__5BoardFsss(DAT_100b8abc,local_20,local_1e,uVar2);
    _RepairPost__5BoardFss(DAT_100b8abc,local_20,local_1e);
  }
  return 0;
}


// ==== .SendDamagePostMessage__12GridzNetGameFss @ 1001da70 ====

void .debug::_SendDamagePostMessage__12GridzNetGameFss(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x4f,local_10);
  return;
}


// ==== .ProcessDamagePostMessage__12GridzNetGameFUcPv @ 1001daf0 ====

undefined8 .debug::_ProcessDamagePostMessage__12GridzNetGameFUcPv(char param_1,undefined2 *param_2)

{
  longlong lVar1;
  short sVar3;
  char cVar4;
  undefined8 uVar2;
  undefined2 local_30;
  undefined2 local_2e;
  undefined1 auStack_2c [44];
  
  lVar1 = _GetObject__9GDCObjectFs(*param_2);
  if (lVar1 != 0) {
    _GetPosition__5ThingFP5RwV3d(lVar1,auStack_2c);
    _World2Tile(auStack_2c,&local_30,&local_2e);
    if ((short)param_2[1] < 0) {
      _DestroyPost__5BoardFssUc(DAT_100b8abc,local_30,local_2e,1);
      sVar3 = _GetOwner__11PieceSpriteFv(lVar1);
      if (((param_1 != '_') && (sVar3 != 1)) && (param_2[1] == -1)) {
        _StartSoundEffectIfInScene__11SoundSystemFsP5Thing(DAT_100b7724,0x6989,lVar1);
      }
    }
    else {
      _SetCurrentArmor__11PieceSpriteFs(lVar1);
      cVar4 = _IsDamaged__11PieceSpriteFv(lVar1);
      if (cVar4 == '\0') {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(lVar1,0x7d4);
        uVar2 = _GetOwner__11PieceSpriteFv(lVar1);
        _ActivatePost__5BoardFsss(DAT_100b8abc,local_30,local_2e,uVar2);
        _RepairPost__5BoardFss(DAT_100b8abc,local_30,local_2e);
      }
      else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(lVar1,0x7d3);
        sVar3 = _GetOwner__11PieceSpriteFv(lVar1);
        if ((param_1 != '_') && (sVar3 != 1)) {
          _StartSoundEffectIfInScene__11SoundSystemFsP5Thing(DAT_100b7724,0x6989,lVar1);
        }
      }
    }
  }
  return 0;
}


// ==== .ProcessEventMessage__12GridzNetGameFUcPv @ 1001dce0 ====

undefined8 .debug::_ProcessEventMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  ulonglong uVar1;
  
  uVar1 = _GetObject__9GDCObjectFs(*param_2);
  if ((uVar1 & 0xffffffff) != 0) {
    _CheckState__10ControllerFs(uVar1,param_2[1]);
  }
  return 0;
}


// ==== .SendCheckState__12GridzNetGameFss @ 1001dd70 ====

void .debug::_SendCheckState__12GridzNetGameFss(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x52,local_10);
  return;
}


// ==== .ProcessHitPostMessage__12GridzNetGameFUcPv @ 1001dde0 ====

undefined8 .debug::_ProcessHitPostMessage__12GridzNetGameFUcPv(char param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  longlong lVar2;
  short sVar4;
  undefined2 uVar5;
  undefined8 uVar3;
  undefined8 uVar6;
  int local_3c;
  
  uVar1 = DAT_100b77c4;
  uVar6 = 0x4f;
  if (param_1 == '^') {
    uVar6 = 0x5f;
  }
  lVar2 = _GetObject__9GDCObjectFs(*param_2);
  if (lVar2 == 0) {
    param_2[1] = 0xffff;
    uVar3 = _GetOutConnection__7NetGameFv(uVar1);
    _SendData__7NetGameFP13NetConnectionUcPc(uVar1,uVar3,uVar6,param_2);
  }
  else {
    sVar4 = _GetOwner__11PieceSpriteFv();
    if (sVar4 == 1) {
      FUN_100a3200(lVar2,-param_2[1]);
      uVar5 = _GetCurrentArmor__11PieceSpriteFv(lVar2);
      param_2[1] = uVar5;
      _ProcessDamagePostMessage__12GridzNetGameFUcPv(uVar6,param_2);
      uVar3 = _GetOutConnection__7NetGameFv(uVar1);
      _SendData__7NetGameFP13NetConnectionUcPc(uVar1,uVar3,uVar6,param_2);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(*(undefined4 *)(local_3c + 0x5354),0x698d);
    }
  }
  return 0;
}


// ==== .SendHitPostMessage__12GridzNetGameFss @ 1001df60 ====

void .debug::_SendHitPostMessage__12GridzNetGameFss(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x53,local_10);
  return;
}


// ==== .ProcessChangePostObjectID__12GridzNetGameFUcPv @ 1001dfd0 ====

undefined8
.debug::_ProcessChangePostObjectID__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  lVar1 = _GetPostThing__5BoardFll
                    (DAT_100b8abc,*(undefined1 *)(param_2 + 1),*(undefined1 *)((int)param_2 + 3));
  if (lVar1 != 0) {
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
    FUN_100a3200(lVar1,*param_2);
    uVar2 = _GetController__5ThingFv(lVar1);
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
      FUN_100a3200(uVar2,param_2[3]);
    }
  }
  return 0;
}


// ==== .ChangePostObjectID__12GridzNetGameFss @ 1001e0b0 ====

void .debug::_ChangePostObjectID__12GridzNetGameFss
               (int param_1,undefined2 param_2,undefined2 param_3)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  short sVar5;
  short sVar6;
  longlong lVar3;
  ulonglong uVar4;
  undefined1 local_20 [32];
  
  ppuVar1 = &_toc;
  uVar2 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  uVar2 = _OrderToObjectIDBase__12GridzNetGameFs(param_1,uVar2);
  sVar5 = _GetNextObjectID__9GDCObjectFss(uVar2,*(undefined2 *)(param_1 + 0x3d0));
  sVar6 = sVar5 - (short)uVar2;
  *(short *)(param_1 + 0x3d0) = sVar6;
  sVar6 = _GetNextObjectID__9GDCObjectFss(uVar2,sVar6);
  *(short *)(param_1 + 0x3d0) = sVar6 - (short)uVar2;
  lVar3 = _GetPostThing__5BoardFll(ppuVar1[0x19bb],param_2,param_3);
  if (lVar3 != 0) {
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
    FUN_100a3200(lVar3,sVar5);
    uVar4 = _GetController__5ThingFv(lVar3);
    if ((uVar4 & 0xffffffff) != 0) {
                    /* VCALL slot 0x10: MakeAlias | SetObjectID */
      FUN_100a3200(uVar4,sVar6);
      _SendData__7NetGameFP13NetConnectionUcPc
                (param_1,*(undefined4 *)(param_1 + 0x31c),0x4a,local_20);
    }
  }
  return;
}


// ==== .ProcessDamageToolBotMessage__12GridzNetGameFUcPv @ 1001e210 ====

undefined8
.debug::_ProcessDamageToolBotMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  int local_3c;
  
  uVar1 = DAT_100b7720;
  uVar2 = _GetObject__9GDCObjectFs(*param_2);
  if (uVar2 != 0) {
    if (param_2[1] == -1) {
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
      FUN_100a3200();
      uVar3 = _GetType__5ThingFv(uVar2);
      uVar3 = _GetRobotDestroySound__13PowerGridGameFs(uVar1,uVar3);
      _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                (*(undefined4 *)(local_3c + 0x5354),uVar3,uVar2);
      _UseThing__5ThingFUc(uVar2,0);
      if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(uVar2,1);
      }
    }
    else {
      _SetCurrentArmor__11PieceSpriteFs();
    }
  }
  return 0;
}


// ==== .SendDamageToolBotMessage__12GridzNetGameFss @ 1001e340 ====

void .debug::_SendDamageToolBotMessage__12GridzNetGameFss(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x50,local_10);
  return;
}


// ==== .SendHitToolBotMessage__12GridzNetGameFss @ 1001e3c0 ====

void .debug::_SendHitToolBotMessage__12GridzNetGameFss(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x54,local_10);
  return;
}


// ==== .ProcessHitToolBotMessage__12GridzNetGameFUcPv @ 1001e440 ====

undefined8
.debug::_ProcessHitToolBotMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  longlong lVar2;
  short sVar4;
  undefined2 uVar5;
  undefined8 uVar3;
  
  uVar1 = DAT_100b77c4;
  lVar2 = _GetObject__9GDCObjectFs(*param_2);
  if ((lVar2 != 0) && (sVar4 = _GetOwner__11PieceSpriteFv(), sVar4 == 1)) {
    FUN_100a3200(lVar2,-param_2[1]);
    uVar5 = _GetCurrentArmor__11PieceSpriteFv(lVar2);
    param_2[1] = uVar5;
    _ProcessDamageToolBotMessage__12GridzNetGameFUcPv(0x50,param_2);
    uVar3 = _GetOutConnection__7NetGameFv(uVar1);
    _SendData__7NetGameFP13NetConnectionUcPc(uVar1,uVar3,0x50,param_2);
  }
  return 0;
}


// ==== .GetObjectIDPair__12GridzNetGameFPsPs @ 1001e550 ====

void .debug::_GetObjectIDPair__12GridzNetGameFPsPs(int param_1,short *param_2,short *param_3)

{
  undefined8 uVar1;
  short sVar2;
  
  uVar1 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(param_1 + 0x324));
  uVar1 = _OrderToObjectIDBase__12GridzNetGameFs(param_1,uVar1);
  sVar2 = _GetNextObjectID__9GDCObjectFss(uVar1,*(undefined2 *)(param_1 + 0x3d0));
  *param_2 = sVar2;
  sVar2 = sVar2 - (short)uVar1;
  *(short *)(param_1 + 0x3d0) = sVar2;
  sVar2 = _GetNextObjectID__9GDCObjectFss(uVar1,sVar2);
  *param_3 = sVar2;
  *(short *)(param_1 + 0x3d0) = sVar2 - (short)uVar1;
  return;
}


// ==== .ProcessAddCurrentEnergy__12GridzNetGameFUcPv @ 1001e630 ====

undefined8
.debug::_ProcessAddCurrentEnergy__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  longlong lVar1;
  short sVar3;
  undefined8 uVar2;
  
  lVar1 = _GetThingFromOrder__7NetGameFs(DAT_100b77c4,*param_2);
  if ((lVar1 != 0) && (sVar3 = _GetOwner__11PieceSpriteFv(), sVar3 == 1)) {
    uVar2 = _GetController__5ThingFv(lVar1);
    _AddNewEnergy__14UIPGControllerFUl(uVar2,param_2[1]);
  }
  return 0;
}


// ==== .ProcessFireCannonMessage__12GridzNetGameFUcPv @ 1001e6f0 ====

undefined8
.debug::_ProcessFireCannonMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  
  iVar1 = _GetObject__9GDCObjectFs(*param_2);
  if (iVar1 != 0) {
    _FireCannon__18Striker4ControllerFv();
  }
  return 0;
}


// ==== .SendFireCannon__12GridzNetGameFs @ 1001e770 ====

void .debug::_SendFireCannon__12GridzNetGameFs(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x55,local_10);
  return;
}


// ==== .SendShootAt__12GridzNetGameFss @ 1001e7e0 ====

void .debug::_SendShootAt__12GridzNetGameFss(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x56,local_10);
  return;
}


// ==== .ProcessShootAtMessage__12GridzNetGameFUcPv @ 1001e850 ====

undefined8
.debug::_ProcessShootAtMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined **ppuVar1;
  ulonglong uVar2;
  int iVar3;
  undefined8 uVar4;
  
  ppuVar1 = &_toc;
  uVar2 = _GetObject__9GDCObjectFs(*param_2);
  iVar3 = _GetObject__9GDCObjectFs(param_2[1]);
  if (((uVar2 & 0xffffffff) != 0) && (iVar3 != 0)) {
    uVar4 = _AngleToTarget__5ThingFP5Thing(uVar2);
    _FirePartInDirection__12BulletSpriteFP5Thingff
              ((double)*(float *)(ppuVar1[-0x1cab] + 0x10),uVar4,uVar2);
  }
  return 0;
}


// ==== .ProcessCreateRobotMessage__12GridzNetGameFUcPv @ 1001e920 ====

undefined8
.debug::_ProcessCreateRobotMessage__12GridzNetGameFUcPv(undefined8 param_1,short *param_2)

{
  undefined4 uVar1;
  int iVar2;
  ulonglong uVar3;
  short sVar5;
  longlong lVar4;
  uint local_4c;
  undefined1 local_20 [2];
  undefined1 local_1e [2];
  undefined1 local_1c [28];
  
  iVar2 = DAT_100b77c4;
  uVar1 = DAT_100b7720;
  sVar5 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(DAT_100b77c4 + 0x324));
  if (*param_2 == sVar5) {
    .glue::Fix2X(*(undefined4 *)(param_2 + 2));
    .glue::Fix2X(*(undefined4 *)(param_2 + 4));
    uVar3 = (ulonglong)local_4c;
    _GetObjectIDPair__12GridzNetGameFPsPs(iVar2,local_20,local_1e);
    lVar4 = _MakeRobot__13PowerGridGameFssP5RwV3dss(uVar1,param_2[1],1,local_1c,0,0);
    if (lVar4 == 0) {
      _ErrorTerminate(param_2[1],uVar3 - 0x2918);
    }
    else {
      _SendMakeRobotMessage__12GridzNetGameFP5Thing(iVar2);
    }
  }
  return 0;
}


// ==== .SendCreateRobotMessage__12GridzNetGameFssP5RwV3d @ 1001ea70 ====

void .debug::_SendCreateRobotMessage__12GridzNetGameFssP5RwV3d
               (int param_1,undefined8 param_2,undefined8 param_3,float *param_4)

{
  undefined1 local_20 [32];
  
  .glue::X2Fix((double)*param_4);
  .glue::X2Fix((double)param_4[2]);
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x4c,local_20);
  return;
}


// ==== .SendStartWhip__12GridzNetGameFs @ 1001eb30 ====

void .debug::_SendStartWhip__12GridzNetGameFs(int param_1)

{
  undefined1 local_10 [16];
  
  _SendData__7NetGameFP13NetConnectionUcPc(param_1,*(undefined4 *)(param_1 + 0x31c),0x57,local_10);
  return;
}


// ==== .ProcessStartWhipMessage__12GridzNetGameFUcPv @ 1001eba0 ====

undefined8
.debug::_ProcessStartWhipMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  
  iVar1 = _GetObject__9GDCObjectFs(*param_2);
  if (iVar1 != 0) {
    _StartWhip__23EnslaverRobotControllerFv();
  }
  return 0;
}


// ==== .ProcessRemoveNextPlayer__12GridzNetGameFUcPv @ 1001ec20 ====

undefined8
.debug::_ProcessRemoveNextPlayer__12GridzNetGameFUcPv(undefined8 param_1,undefined8 param_2)

{
  int iVar1;
  undefined8 uVar2;
  int iVar4;
  longlong lVar3;
  short sVar5;
  
  iVar1 = DAT_100b77c4;
  uVar2 = _GetPlayerOrder__7NetNodeFv(*(undefined4 *)(DAT_100b77c4 + 0x324));
  iVar4 = _GetNextNode__7NetGameFs(iVar1,uVar2);
  if (((iVar4 != 0) && (lVar3 = _GetNodeThing__7NetNodeFv(), lVar3 != 0)) &&
     (sVar5 = _GetClassType__9GDCObjectFv(), sVar5 == 0xa3)) {
    _PlayerHasLost__17PlayerPieceSpriteFv(lVar3);
    _SetInGame__17PlayerPieceSpriteFUc(lVar3,0);
  }
  uVar2 = _ProcessRemoveNextPlayer__7NetGameFUcPv(param_1,param_2);
  _DisplayPlayerHandles__12GridzNetGameFv(iVar1);
  return uVar2;
}


// ==== .ProcessPlayerSkipped__12GridzNetGameFUcPv @ 1001ed30 ====

undefined8
.debug::_ProcessPlayerSkipped__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  int iVar1;
  int iVar4;
  longlong lVar2;
  short sVar5;
  undefined8 uVar3;
  
  iVar1 = DAT_100b77c4;
  if (*(int *)(DAT_100b77c4 + 0x328) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    iVar4 = FUN_100a3200(*(int *)(DAT_100b77c4 + 0x328),PTR_PTR_100aaa50,*param_2);
    if (((iVar4 != 0) && (lVar2 = _GetNodeThing__7NetNodeFv(), lVar2 != 0)) &&
       (sVar5 = _GetClassType__9GDCObjectFv(), sVar5 == 0xa3)) {
      _PlayerHasLost__17PlayerPieceSpriteFv(lVar2);
      _SetInGame__17PlayerPieceSpriteFUc(lVar2,0);
    }
  }
  uVar3 = _ProcessPlayerSkipped__7NetGameFUcPv(param_1,param_2);
  _DisplayPlayerHandles__12GridzNetGameFv(iVar1);
  return uVar3;
}


// ==== .MakeColorBalls__12GridzNetGameFP5Makerss @ 1001ee50 ====

void .debug::_MakeColorBalls__12GridzNetGameFP5Makerss
               (int param_1,undefined8 param_2,short param_3,short param_4)

{
  undefined *puVar1;
  ulonglong uVar2;
  short sVar4;
  undefined8 uVar3;
  ulonglong uVar5;
  short sVar6;
  double dVar7;
  undefined1 local_50 [2];
  ushort uStack_4e;
  int local_4c;
  undefined1 auStack_48 [72];
  
  puVar1 = PTR_DAT_100ab124;
  uVar2 = ZEXT48(&_toc);
  if ((*(int *)(param_1 + 0x328) != 0) && (*(int *)(param_1 + 0x3c8) != 0)) {
    sVar4 = _NodesInGame__7NetGameFv();
    uVar5 = (ulonglong)*(uint *)(param_1 + 0x324);
    for (sVar6 = 0; sVar6 < sVar4; sVar6 = sVar6 + 1) {
      uVar3 = _GetPlayerOrder__7NetNodeFv(uVar5);
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x3c8),(short)uVar3,local_50);
      dVar7 = **(double **)((int)uVar2 + -0x72b0);
      _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
                ((double)(float)((double)CONCAT44(0x43300000,(int)param_3 ^ 0x80000000) - dVar7),
                 (double)(float)((double)CONCAT44(0x43300000,(int)param_4 ^ 0x80000000) - dVar7),
                 (double)*(float *)(puVar1 + 8),param_2,&local_4c,auStack_48,0x89,6);
      if (local_4c != 0) {
        _SetTransferMode__10BackgroundFs(local_4c,uStack_4e | 0x24);
        _SetPositioningMode__10BackgroundFs(local_4c,0);
      }
      _SetNodeThing__7NetNodeFP5Thing(uVar5,local_4c);
      param_4 = param_4 + -0xe;
      uVar5 = _GetNextNode__7NetGameFs(param_1,uVar3);
    }
  }
  return;
}


// ==== .DisplayColorBalls__12GridzNetGameFv @ 1001f000 ====

void .debug::_DisplayColorBalls__12GridzNetGameFv(int param_1)

{
  char cVar3;
  ulonglong uVar1;
  short sVar2;
  short sVar4;
  int local_20 [8];
  
  if (*(int *)(param_1 + 0x328) != 0) {
    for (sVar4 = 0; sVar4 < 10; sVar4 = sVar4 + 1) {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x328),sVar4,local_20);
      if (local_20[0] != 0) {
        cVar3 = _IsSkipped__7NetNodeFv();
        if (((cVar3 != '\0') && (uVar1 = _GetNodeThing__7NetNodeFv(local_20[0]), uVar1 != 0)) &&
           (sVar2 = _GetClassType__9GDCObjectFv(), sVar2 == 0x89)) {
          _UseThing__5ThingFUc(uVar1,0);
          _SetNodeThing__7NetNodeFP5Thing(local_20[0],0);
          if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
            FUN_100a3200(uVar1,1);
          }
        }
      }
    }
  }
  return;
}


// ==== .ProcessTimedPostsOptionMessage__12GridzNetGameFUcPv @ 1001f130 ====

undefined8
.debug::_ProcessTimedPostsOptionMessage__12GridzNetGameFUcPv(undefined8 param_1,short *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  char cVar4;
  ulonglong uVar3;
  
  iVar1 = DAT_100b77c4;
  ppuVar2 = &_toc;
  cVar4 = _HaveAllNodesAccepted__7NetGameFv(DAT_100b77c4);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  if (((cVar4 == '\0') && (uVar3 = _GetInUseThings__5ThingFv(), (uVar3 & 0xffffffff) != 0)) &&
     (uVar3 = FUN_100a3200(uVar3,ppuVar2[-0x1e44],0x54494d50), (uVar3 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    FUN_100a3200(uVar3,*param_2);
    if (*param_2 == 0x7d1) {
      _SetTimedPosts__5BoardFUc(1);
    }
    else {
      _SetTimedPosts__5BoardFUc(0);
    }
    if (*(char *)(iVar1 + 0xc) != '\0') {
      _ResetAcceptStates__7NetGameFv(iVar1);
    }
  }
  return 0;
}


// ==== .ProcessHackerBlipsOptionMessage__12GridzNetGameFUcPv @ 1001f250 ====

undefined8
.debug::_ProcessHackerBlipsOptionMessage__12GridzNetGameFUcPv(undefined8 param_1,short *param_2)

{
  int iVar1;
  undefined **ppuVar2;
  char cVar4;
  ulonglong uVar3;
  
  iVar1 = DAT_100b77c4;
  ppuVar2 = &_toc;
  cVar4 = _HaveAllNodesAccepted__7NetGameFv(DAT_100b77c4);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  if (((cVar4 == '\0') && (uVar3 = _GetInUseThings__5ThingFv(), (uVar3 & 0xffffffff) != 0)) &&
     (uVar3 = FUN_100a3200(uVar3,ppuVar2[-0x1e44],0x48424c50), (uVar3 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
    FUN_100a3200(uVar3,*param_2);
    if (*param_2 == 0x7d1) {
      _SetPostBlipState__10PostSpriteFUc(1);
    }
    else {
      _SetPostBlipState__10PostSpriteFUc(0);
    }
    if (*(char *)(iVar1 + 0xc) != '\0') {
      _ResetAcceptStates__7NetGameFv(iVar1);
    }
  }
  return 0;
}


// ==== .ProcessNetGameTypeMessage__12GridzNetGameFUcPv @ 1001f370 ====

undefined8
.debug::_ProcessNetGameTypeMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  _SetGameType__13PowerGridGameFs(DAT_100b7720,*param_2);
  return 0;
}


// ==== .ProcessGameTimer__12GridzNetGameFUcPv @ 1001f3f0 ====

undefined8 .debug::_ProcessGameTimer__12GridzNetGameFUcPv(undefined8 param_1,undefined4 *param_2)

{
  undefined8 uVar1;
  
  uVar1 = _GetController__4GameFv(DAT_100b7720);
  _StartTimer__14GameControllerFl(uVar1,*param_2);
  return 0;
}


// ==== .ProcessGameOverMessage__12GridzNetGameFUcPv @ 1001f470 ====

undefined8
.debug::_ProcessGameOverMessage__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  undefined4 uVar1;
  int iVar3;
  longlong lVar2;
  
  uVar1 = DAT_100b7720;
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  iVar3 = FUN_100a3200(*(undefined4 *)(DAT_100b77c4 + 0x328),PTR_PTR_100aaa50,*param_2);
  if ((iVar3 != 0) && (lVar2 = _GetNodeThing__7NetNodeFv(), lVar2 != 0)) {
    _ForceGameOver__13PowerGridGameFP17PlayerPieceSprite(uVar1);
  }
  return 0;
}


// ==== .ProcessRequestColor__12GridzNetGameFUcPv @ 1001f530 ====

undefined8 .debug::_ProcessRequestColor__12GridzNetGameFUcPv(undefined8 param_1,undefined2 *param_2)

{
  bool bVar1;
  undefined *puVar2;
  undefined4 uVar3;
  int iVar4;
  undefined **ppuVar5;
  char cVar11;
  int iVar10;
  longlong lVar6;
  ulonglong uVar7;
  longlong lVar8;
  undefined8 uVar9;
  
  iVar4 = DAT_100b77c4;
  uVar3 = DAT_100b7720;
  puVar2 = PTR_PTR_100aaaac;
  ppuVar5 = &_toc;
  bVar1 = false;
  cVar11 = _IsMasterNode__7NetGameFv(DAT_100b77c4);
  if (cVar11 != '\0') {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    iVar10 = FUN_100a3200(*(undefined4 *)(iVar4 + 0x328),ppuVar5[-0x1e60],*param_2);
    if (iVar10 != 0) {
      lVar6 = _GetNodeThing__7NetNodeFv();
      if (lVar6 != 0) {
        uVar7 = _GetTransferMode__10BackgroundFv();
        lVar8 = _GetLookFromColor__13PowerGridGameFs(uVar3,uVar7);
        while (!bVar1) {
          lVar8 = lVar8 + 1;
          uVar7 = _GetColorFromLook__13PowerGridGameFs(uVar3,lVar8);
          if ((short)uVar7 == -0x100) {
            lVar8 = 0;
            uVar7 = _GetColorFromLook__13PowerGridGameFs(uVar3,0);
          }
          uVar7 = uVar7 | 0x24;
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
          iVar10 = FUN_100a3200(*(undefined4 *)(iVar4 + 0x3c8),puVar2,(short)uVar7);
          if (iVar10 == -1) {
            bVar1 = true;
          }
        }
        _SetTransferMode__10BackgroundFs(lVar6,uVar7);
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
        FUN_100a3200(*(undefined4 *)(iVar4 + 0x3c8),(short)uVar7,*param_2);
        param_2[1] = (short)uVar7;
        uVar9 = _GetOutConnection__7NetGameFv(iVar4);
        _SendData__7NetGameFP13NetConnectionUcPc(iVar4,uVar9,0x43,param_2);
      }
    }
  }
  return 0;
}


// ==== .DisplayStartGameMessage__12GridzNetGameFv @ 1001f6e0 ====

void .debug::_DisplayStartGameMessage__12GridzNetGameFv(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  uint local_43c;
  undefined1 auStack_410 [1040];
  
  uVar1 = DAT_100b7720;
  if (*(short *)(param_1 + 0x336) == 3) {
    .glue::OTInetHostToString(DAT_100b7a38,auStack_410);
    _c2pstr(auStack_410);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200(uVar1,auStack_410);
    .glue::OTSetSynchronous(DAT_100b77c8);
    iVar2 = .glue::OTInetAddressToName(DAT_100b77c8,DAT_100b7a38,auStack_410);
    .glue::OTSetAsynchronous(DAT_100b77c8);
    if (iVar2 == 0) {
      _c2pstr(auStack_410);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
      FUN_100a3200(uVar1,auStack_410);
    }
    else {
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
      FUN_100a3200(uVar1,(ulonglong)local_43c - 0x28e2);
    }
  }
  return;
}
