// ==== .__ct__14ListControllerFv @ 10091110 ====

int * .debug::___ct__14ListControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = (int)(ppuVar1 + 0xcaa);
  *(undefined2 *)(param_1 + 1) = 0x23;
  *(undefined4 *)((int)param_1 + 0x76) = 0;
  *(undefined4 *)((int)param_1 + 0x7a) = 0;
  *(undefined4 *)((int)param_1 + 0x7e) = 0;
  *(undefined4 *)((int)param_1 + 0x9a) = 0;
  *(undefined4 *)((int)param_1 + 0x9e) = 0;
  *(undefined2 *)(param_1 + 0x23) = 0;
  *(undefined2 *)((int)param_1 + 0x8e) = 0;
  *(undefined2 *)(param_1 + 0x24) = 1;
  .glue::SetRect((int)param_1 + 0x82,0,0,0,0);
  *(undefined2 *)((int)param_1 + 0x8a) = 10;
  *(undefined2 *)((int)param_1 + 0x92) = 0;
  *(undefined2 *)(param_1 + 0x25) = 0;
  *(undefined4 *)((int)param_1 + 0x96) = 0;
  return param_1;
}


// ==== .__dt__14ListControllerFv @ 100911e0 ====

undefined4 * .debug::___dt__14ListControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5678;
    _DisposeDataCollection__14ListControllerFv();
    _DisposeLineObjects__14ListControllerFv(param_1);
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .SetBounds__14ListControllerFP4Rect @ 10091290 ====

void .debug::_SetBounds__14ListControllerFP4Rect(int param_1,undefined2 *param_2)

{
  *(undefined2 *)(param_1 + 0x82) = *param_2;
  *(undefined2 *)(param_1 + 0x84) = param_2[1];
  *(undefined2 *)(param_1 + 0x86) = param_2[2];
  *(undefined2 *)(param_1 + 0x88) = param_2[3];
  _ComputeLinePositions__14ListControllerFv();
  return;
}


// ==== .ComputeLinePositions__14ListControllerFv @ 10091310 ====

void .debug::_ComputeLinePositions__14ListControllerFv(int param_1)

{
  short sVar1;
  
  sVar1 = (short)(((int)*(short *)(param_1 + 0x86) - (int)*(short *)(param_1 + 0x82)) /
                 (int)*(short *)(param_1 + 0x8a));
  if (sVar1 != 0) {
    _MakeLineObjects__14ListControllerFs(param_1,sVar1);
  }
  *(short *)(param_1 + 0x8c) = sVar1;
  return;
}


// ==== .SetLineSpacing__14ListControllerFs @ 100913b0 ====

void .debug::_SetLineSpacing__14ListControllerFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0x8a) = param_2;
  _ComputeLinePositions__14ListControllerFv();
  return;
}


// ==== .SetDataCollection__14ListControllerFP14Collection_gdc @ 10091410 ====

void .debug::_SetDataCollection__14ListControllerFP14Collection_gdc(int param_1,ulonglong param_2)

{
  undefined2 uVar1;
  
  _DisposeDataCollection__14ListControllerFv();
  *(int *)(param_1 + 0x7a) = (int)param_2;
  if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    uVar1 = FUN_100a3200(param_2);
    *(undefined2 *)(param_1 + 0x8e) = uVar1;
    *(undefined2 *)(param_1 + 0x92) = 0;
    *(undefined2 *)(param_1 + 0x94) = 0;
    _FillLineObjects__14ListControllerFv(param_1);
  }
  return;
}


// ==== .DisposeDataCollection__14ListControllerFv @ 100914d0 ====

void .debug::_DisposeDataCollection__14ListControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x7a) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x7a),PTR_PTR_100aa8e0,0);
    if (*(int *)(param_1 + 0x7a) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0x7a),1);
    }
    *(undefined4 *)(param_1 + 0x7a) = 0;
  }
  return;
}


// ==== .DisposeLineObjects__14ListControllerFv @ 10091580 ====

void .debug::_DisposeLineObjects__14ListControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0x76) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0x76),PTR_PTR_100aafa0,0);
    if (*(int *)(param_1 + 0x76) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0x76),1);
    }
    *(undefined4 *)(param_1 + 0x76) = 0;
  }
  return;
}


// ==== .DisposeLine__14ListControllerFll @ 10091630 ====

undefined8 .debug::_DisposeLine__14ListControllerFll(ulonglong param_1)

{
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
  if ((param_1 != 0) && (FUN_100a3200(param_1,PTR_PTR_100aaeb4,0), (param_1 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(param_1,1);
  }
  return 0;
}


// ==== .MakeLineObjects__14ListControllerFs @ 100916d0 ====

void .debug::_MakeLineObjects__14ListControllerFs(int param_1,short param_2)

{
  undefined *puVar1;
  int iVar2;
  short sVar3;
  undefined8 uVar4;
  int iVar5;
  short sVar6;
  short sVar7;
  int local_8c;
  undefined1 local_60 [4];
  undefined1 local_5c [4];
  undefined1 auStack_58 [4];
  float local_54;
  float local_50;
  undefined8 local_48;
  undefined8 local_40;
  
  iVar2 = DAT_100b7720;
  puVar1 = PTR_DAT_100ab444;
  if (((param_2 != *(short *)(param_1 + 0x8c)) && (DAT_100b7720 != 0)) &&
     (*(int *)(param_1 + 0xc) != 0)) {
    uVar4 = _GetMaker__4GameFv(DAT_100b7720);
    _DisposeLineObjects__14ListControllerFv(param_1);
    _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x76,param_2);
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),&local_54);
    sVar6 = (short)(int)local_54;
    _MakeColumnHeadings__14ListControllerFss(param_1,sVar6,(short)(int)local_50);
    for (sVar7 = 1; sVar7 < param_2; sVar7 = sVar7 + 1) {
      sVar3 = sVar7 * *(short *)(param_1 + 0x8a) + (short)(int)local_50 + *(short *)(param_1 + 0x82)
      ;
      _CreateCollection__14Collection_gdcFPP14Collection_gdcl
                (local_60,*(undefined2 *)(param_1 + 0x90));
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x76),0);
      iVar5 = _MakeTextLine__13PowerGridGameFssPUcss
                        (iVar2,sVar6 + *(short *)(param_1 + 0x84) + 0x32,sVar3 + -0xd,&DAT_100b56b8,
                         0x10,0xb4);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
      local_40 = (double)CONCAT44(0x43300000,
                                  (int)(short)(sVar6 + *(short *)(param_1 + 0x84)) ^ 0x80000000);
      local_48 = (double)CONCAT44(0x43300000,(int)sVar3 ^ 0x80000000);
      _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
                ((double)(float)(local_40 - **(double **)(local_8c + -0x6f90)),
                 (double)(float)(local_48 - **(double **)(local_8c + -0x6f90)),
                 (double)*(float *)puVar1,uVar4,local_5c,auStack_58,0x89,6);
      if (iVar5 != 0) {
        _SetPositioningMode__10BackgroundFs(iVar5,0x11);
      }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(0,iVar5);
      _MakeTextLine__13PowerGridGameFssPUcss
                (iVar2,sVar6 + *(short *)(param_1 + 0x84) + 0x96,sVar3,&DAT_100b56cf,0x10,0xb4);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
      _MakeTextLine__13PowerGridGameFssPUcss
                (iVar2,sVar6 + *(short *)(param_1 + 0x84) + 200,sVar3,&DAT_100b56d5,0x10,0xb4);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
      _MakeTextLine__13PowerGridGameFssPUcss
                (iVar2,sVar6 + *(short *)(param_1 + 0x84) + 0xfa,sVar3,&DAT_100b56db,0x10,0xb4);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
      _MakeTextLine__13PowerGridGameFssPUcss
                (iVar2,sVar6 + *(short *)(param_1 + 0x84) + 0x177,sVar3,&DAT_100b56e6,0x10,0xb4);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200();
    }
  }
  return;
}


// ==== .MakeObject__14ListControllerFP9WorldItem @ 10091a50 ====

longlong .debug::_MakeObject__14ListControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa2);
  if (lVar1 != 0) {
    ___ct__14ListControllerFv();
  }
  return lVar1;
}


// ==== .MakeColumnHeadings__14ListControllerFss @ 10091ad0 ====

void .debug::_MakeColumnHeadings__14ListControllerFss(int param_1,short param_2,short param_3)

{
  undefined4 uVar1;
  undefined8 uVar2;
  undefined1 local_30 [48];
  
  uVar1 = DAT_100b7720;
  _GetMaker__4GameFv(DAT_100b7720);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(local_30,*(undefined2 *)(param_1 + 0x90));
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(*(undefined4 *)(param_1 + 0x76),0);
  param_3 = param_3 + *(short *)(param_1 + 0x82);
  uVar2 = _MakeTextLine__13PowerGridGameFssPUcss
                    (uVar1,param_2 + *(short *)(param_1 + 0x84) + 0x32,param_3,&DAT_100b56f0,0x10,
                     0xb4);
  _SetTextTraits__14TextBackgroundFsss(uVar2,3,9,5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(0,uVar2);
  uVar2 = _MakeTextLine__13PowerGridGameFssPUcss
                    (uVar1,param_2 + *(short *)(param_1 + 0x84),param_3,&DAT_100b56fc,0x11,0xb4);
  _SetTextTraits__14TextBackgroundFsss(uVar2,3,9,5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(0,uVar2);
  uVar2 = _MakeTextLine__13PowerGridGameFssPUcss
                    (uVar1,param_2 + *(short *)(param_1 + 0x84) + 0x96,param_3,&DAT_100b56cf,0x10,
                     0xb4);
  _SetTextTraits__14TextBackgroundFsss(uVar2,3,9,5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(0,uVar2);
  uVar2 = _MakeTextLine__13PowerGridGameFssPUcss
                    (uVar1,param_2 + *(short *)(param_1 + 0x84) + 200,param_3,&DAT_100b5702,0x10,
                     0xb4);
  _SetTextTraits__14TextBackgroundFsss(uVar2,3,9,5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(0,uVar2);
  uVar2 = _MakeTextLine__13PowerGridGameFssPUcss
                    (uVar1,param_2 + *(short *)(param_1 + 0x84) + 0xfa,param_3,&DAT_100b5709,0x10,
                     0xb4);
  _SetTextTraits__14TextBackgroundFsss(uVar2,3,9,5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(0,uVar2);
  uVar2 = _MakeTextLine__13PowerGridGameFssPUcss
                    (uVar1,param_2 + *(short *)(param_1 + 0x84) + 0x177,param_3,&DAT_100b5719,0x10,
                     0xb4);
  _SetTextTraits__14TextBackgroundFsss(uVar2,3,9,5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
  FUN_100a3200(0,uVar2);
  return;
}


// ==== .FillLineObjects__14ListControllerFv @ 10091dc0 ====

void .debug::_FillLineObjects__14ListControllerFv(int param_1)

{
  undefined4 uVar1;
  undefined8 uVar2;
  ushort uVar3;
  short sVar4;
  undefined2 uVar5;
  short sVar6;
  int local_150;
  undefined4 local_14c;
  int local_148;
  int local_144;
  undefined1 local_140 [4];
  undefined1 local_13c [4];
  undefined2 local_138;
  undefined2 local_136;
  undefined2 local_134;
  short local_132;
  undefined2 local_130;
  undefined1 auStack_128 [296];
  
  uVar1 = DAT_100b7720;
  if ((*(int *)(param_1 + 0x7a) != 0) && (*(int *)(param_1 + 0x76) != 0)) {
    for (sVar6 = 1; sVar6 < *(short *)(param_1 + 0x8c); sVar6 = sVar6 + 1) {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x76),sVar6,&local_14c);
      _Get__14Collection_gdcFlPl
                (*(undefined4 *)(param_1 + 0x7a),
                 (longlong)sVar6 + (longlong)*(short *)(param_1 + 0x94) + -1,&local_150);
      if (local_150 == 0) {
        _Get__14Collection_gdcFlPl(local_14c,0,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,0);
        }
        _Get__14Collection_gdcFlPl(local_14c,1,&local_144);
        if (local_144 != 0) {
          _SetVisible__5ThingFUc(local_144,0);
        }
        _Get__14Collection_gdcFlPl(local_14c,2,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,0);
        }
        _Get__14Collection_gdcFlPl(local_14c,3,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,0);
        }
        _Get__14Collection_gdcFlPl(local_14c,4,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,0);
        }
        _Get__14Collection_gdcFlPl(local_14c,5,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,0);
        }
      }
      else {
        _GetPlayerName__13SavedGameFileFPUc(local_150,auStack_128);
        _Get__14Collection_gdcFlPl(local_14c,0,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,1);
          _SetText__14TextBackgroundFPUc(local_148,auStack_128);
        }
        uVar2 = _GetPlayerColor__13SavedGameFileFv(local_150);
        uVar3 = _GetColorFromLook__13PowerGridGameFs(uVar1,uVar2);
        _Get__14Collection_gdcFlPl(local_14c,1,&local_144);
        if (local_144 != 0) {
          _SetVisible__5ThingFUc(local_144,1);
          _SetTransferMode__10BackgroundFs(local_144,uVar3 | 0x24);
        }
        sVar4 = _GetLastLevel__13SavedGameFileFv(local_150);
        _Get__14Collection_gdcFlPl(local_14c,2,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,1);
          _SetText__14TextBackgroundFl(local_148,(longlong)sVar4 + 1);
        }
        uVar5 = _GetTokens__15PGSavedGameFileFv(local_150);
        _Get__14Collection_gdcFlPl(local_14c,3,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,1);
          _SetText__14TextBackgroundFl(local_148,uVar5);
        }
        _GetStartTime__13SavedGameFileFP11DateTimeRec(local_150,&local_138);
        _Get__14Collection_gdcFlPl(local_14c,4,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,1);
          if (local_132 == 0) {
            local_132 = 0xc;
          }
          else if ((0xb < local_132) && (local_132 != 0xc)) {
            local_132 = local_132 + -0xc;
          }
          FUN_100a05e0(auStack_128,s_Last_Game_Time_d__d__d__d__02d___100b571a + 0xe,local_136,
                       local_134,local_138,local_132,local_130,local_140);
          _c2pstr(auStack_128);
          _SetText__14TextBackgroundFPUc(local_148,auStack_128);
        }
        _GetLastTime__13SavedGameFileFP11DateTimeRec(local_150,&local_138);
        _Get__14Collection_gdcFlPl(local_14c,5,&local_148);
        if (local_148 != 0) {
          _SetVisible__5ThingFUc(local_148,1);
          if (local_132 == 0) {
            local_132 = 0xc;
          }
          else if ((0xb < local_132) && (local_132 != 0xc)) {
            local_132 = local_132 + -0xc;
          }
          FUN_100a05e0(auStack_128,s__d__d__d__d__02d__s_100b573d,local_136,local_134,local_138,
                       local_132,local_130,local_13c);
          _c2pstr(auStack_128);
          _SetText__14TextBackgroundFPUc(local_148,auStack_128);
        }
      }
    }
    _PositionIndicator__14ListControllerFv(param_1);
  }
  return;
}


// ==== .PositionIndicator__14ListControllerFv @ 100922d0 ====

void .debug::_PositionIndicator__14ListControllerFv(int param_1)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  short sVar4;
  undefined1 auStack_30 [4];
  float local_2c;
  float local_28;
  undefined8 local_20;
  undefined8 local_18;
  
  puVar1 = PTR_DAT_100ab444;
  ppuVar2 = &_toc;
  if (*(int *)(param_1 + 0x7e) == 0) {
    ppuVar2 = &_toc;
    uVar3 = _GetMaker__4GameFv(DAT_100b7720);
    _MakeSprite__5MakerFPP5ThingPP10ControllerssfffPcP9WorldItem
              ((double)*(float *)(puVar1 + 4),(double)*(float *)(puVar1 + 4),
               (double)*(float *)puVar1,uVar3,param_1 + 0x7e,auStack_30,0x89,6);
    if (*(int *)(param_1 + 0x7e) != 0) {
      _SetPositioningMode__10BackgroundFs(*(int *)(param_1 + 0x7e),0x12);
      _SetTransferMode__10BackgroundFs(*(undefined4 *)(param_1 + 0x7e),0x24);
    }
  }
  if ((*(int *)(param_1 + 0x7e) != 0) && (0 < *(short *)(param_1 + 0x8c))) {
    _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),&local_2c);
    sVar4 = (*(short *)(param_1 + 0x92) - *(short *)(param_1 + 0x94)) + 1;
    if (sVar4 < *(short *)(param_1 + 0x8c)) {
      local_18 = (double)CONCAT44(0x43300000,
                                  (int)(short)((short)(int)local_2c +
                                              *(short *)(param_1 + 0x84) + -0x14) ^ 0x80000000);
      local_20 = (double)CONCAT44(0x43300000,
                                  (int)(short)(sVar4 * *(short *)(param_1 + 0x8a) +
                                              (short)(int)local_28 + *(short *)(param_1 + 0x82)) ^
                                  0x80000000);
      _MoveTo__5ThingFfff((double)(float)(local_18 - *(double *)ppuVar2[-0x1be4]),
                          (double)(float)(local_20 - *(double *)ppuVar2[-0x1be4]),
                          (double)*(float *)puVar1,*(undefined4 *)(param_1 + 0x7e));
      _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0x7e),1);
      _BuildCollisionBox__5ThingFv(*(undefined4 *)(param_1 + 0x7e));
    }
    else {
      _SetVisible__5ThingFUc(*(undefined4 *)(param_1 + 0x7e),0);
    }
  }
  return;
}


// ==== .PrivateChange__14ListControllerFP5Thing @ 100924d0 ====

undefined8 .debug::_PrivateChange__14ListControllerFP5Thing(int param_1)

{
  char cVar2;
  int iVar1;
  longlong lVar3;
  
  lVar3 = (longlong)*(short *)(param_1 + 0x92);
  cVar2 = _CheckScrollTime__14ListControllerFv();
  if (cVar2 != '\0') {
    iVar1 = _GetCurrentKeyboardSnapShot();
    if ((*(byte *)(iVar1 + 0xf) >> 6 & 1) != 0) {
      lVar3 = lVar3 + -1;
      if ((short)lVar3 < 0) {
        lVar3 = 0;
      }
    }
    if ((*(byte *)(iVar1 + 0xf) >> 5 & 1) != 0) {
      lVar3 = lVar3 + 1;
      if (*(short *)(param_1 + 0x8e) <= (short)lVar3) {
        lVar3 = (longlong)(short)(*(short *)(param_1 + 0x8e) + -1);
      }
    }
    _CheckScrolling__14ListControllerFs(param_1,lVar3);
    _CheckMouseClick__14ListControllerFv(param_1);
  }
  return 0;
}


// ==== .GetSelectedGame__14ListControllerFv @ 100925c0 ====

/* WARNING: Removing unreachable block (ram,0x10092604) */
/* WARNING: Removing unreachable block (ram,0x10092628) */

undefined4 .debug::_GetSelectedGame__14ListControllerFv(int param_1)

{
  undefined1 local_20 [32];
  
  if (*(int *)(param_1 + 0x7a) != 0) {
    _Get__14Collection_gdcFlPl(*(int *)(param_1 + 0x7a),*(undefined2 *)(param_1 + 0x92),local_20);
  }
  return 0;
}


// ==== .MakeScrollButtons__14ListControllerFv @ 10092690 ====

void .debug::_MakeScrollButtons__14ListControllerFv(int param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 auStack_20 [32];
  
  uVar2 = DAT_100b7720;
  _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_20);
  if (*(int *)(param_1 + 0x9a) == 0) {
    uVar1 = _MakeButton__13PowerGridGameFssPcss
                      (uVar2,0x254,0x96,s_Scroll_Up_Button_Control_100b5764,0x34f,3);
    *(undefined4 *)(param_1 + 0x9a) = uVar1;
  }
  if (*(int *)(param_1 + 0x9e) == 0) {
    uVar2 = _MakeButton__13PowerGridGameFssPcss
                      (uVar2,0x254,0xee,s_Scroll_Down_Button_Control_100b577d,0x350,4);
    *(undefined4 *)(param_1 + 0x9e) = uVar2;
  }
  return;
}


// ==== .CheckScrollTime__14ListControllerFv @ 10092780 ====

bool .debug::_CheckScrollTime__14ListControllerFv(int param_1)

{
  longlong lVar1;
  
  lVar1 = (ulonglong)*(uint *)(param_1 + 0x96) - (ulonglong)DAT_100b8a5c;
  *(int *)(param_1 + 0x96) = (int)lVar1;
  if (lVar1 < 1) {
    *(undefined4 *)(param_1 + 0x96) = 7;
  }
  return lVar1 < 1;
}


// ==== .CheckScrolling__14ListControllerFs @ 100927f0 ====

void .debug::_CheckScrolling__14ListControllerFs(int param_1,short param_2)

{
  short sVar1;
  short sVar2;
  short sVar3;
  
  sVar1 = *(short *)(param_1 + 0x94);
  sVar2 = (param_2 - sVar1) + 1;
  if (sVar2 < 1) {
    sVar3 = param_2;
  }
  else {
    sVar3 = sVar1;
    if (*(short *)(param_1 + 0x8c) <= sVar2) {
      sVar3 = (param_2 - *(short *)(param_1 + 0x8c)) + 2;
    }
  }
  if (sVar1 == sVar3) {
    *(short *)(param_1 + 0x94) = sVar3;
    *(short *)(param_1 + 0x92) = param_2;
    _PositionIndicator__14ListControllerFv(param_1);
  }
  else {
    *(short *)(param_1 + 0x94) = sVar3;
    *(short *)(param_1 + 0x92) = param_2;
    _FillLineObjects__14ListControllerFv(param_1);
    _PositionIndicator__14ListControllerFv(param_1);
  }
  _CheckScrollButtons__14ListControllerFv(param_1);
  return;
}


// ==== .ScrollUp__14ListControllerFv @ 100928d0 ====

void .debug::_ScrollUp__14ListControllerFv(int param_1)

{
  longlong lVar1;
  
  lVar1 = (longlong)*(short *)(param_1 + 0x92) + -1;
  if ((short)lVar1 < 0) {
    lVar1 = 0;
  }
  _CheckScrolling__14ListControllerFs(param_1,lVar1);
  return;
}


// ==== .ScrollDown__14ListControllerFv @ 10092940 ====

void .debug::_ScrollDown__14ListControllerFv(int param_1)

{
  longlong lVar1;
  
  lVar1 = (longlong)*(short *)(param_1 + 0x92) + 1;
  if (*(short *)(param_1 + 0x8e) <= (short)lVar1) {
    lVar1 = (longlong)(short)(*(short *)(param_1 + 0x8e) + -1);
  }
  _CheckScrolling__14ListControllerFs(param_1,lVar1);
  return;
}


// ==== .CheckScrollButtons__14ListControllerFv @ 100929c0 ====

void .debug::_CheckScrollButtons__14ListControllerFv(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x9a);
  if (iVar1 != 0) {
    if (*(short *)(param_1 + 0x92) < 1) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(iVar1,0x57c);
      _SetHelpStringID__5ThingFs(*(undefined4 *)(param_1 + 0x9a),0);
    }
    else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(iVar1,0x57d);
      _SetHelpStringID__5ThingFs(*(undefined4 *)(param_1 + 0x9a),3);
    }
  }
  iVar1 = *(int *)(param_1 + 0x9e);
  if (iVar1 != 0) {
    if ((int)*(short *)(param_1 + 0x92) < *(short *)(param_1 + 0x8e) + -1) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(iVar1,0x57d);
      _SetHelpStringID__5ThingFs(*(undefined4 *)(param_1 + 0x9e),4);
    }
    else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200(iVar1,0x57c);
      _SetHelpStringID__5ThingFs(*(undefined4 *)(param_1 + 0x9e),0);
    }
  }
  return;
}


// ==== .CheckMouseClick__14ListControllerFv @ 10092b00 ====

void .debug::_CheckMouseClick__14ListControllerFv(void)

{
  return;
}
