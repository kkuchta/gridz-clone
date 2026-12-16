// ==== .__ct__10ControllerFv @ 1005d520 ====

int * .debug::___ct__10ControllerFv(int *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__9GDCObjectFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c5c];
  *param_1 = (int)(ppuVar3 + 0xe4);
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 1) = 6;
  *(undefined2 *)(param_1 + 4) = 0xffff;
  *(undefined2 *)(param_1 + 8) = 0;
  *(undefined2 *)((int)param_1 + 0x26) = 0;
  param_1[6] = 0;
  param_1[5] = 0;
  *(undefined4 *)((int)param_1 + 0x22) = 0;
  *(undefined2 *)((int)param_1 + 0x2a) = 0;
  param_1[0xe] = 0;
  param_1[0xd] = 0;
  *(undefined2 *)((int)param_1 + 0x1e) = 0xffff;
  *(undefined2 *)(param_1 + 7) = 0xffff;
  *(undefined2 *)(param_1 + 0x1a) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x6a) = 0xffff;
  *(undefined2 *)(param_1 + 0x1b) = 0xffff;
  *(undefined4 *)((int)param_1 + 0x6e) = uVar1;
  *(undefined1 *)((int)param_1 + 0x12) = 0;
  *(undefined1 *)((int)param_1 + 0x13) = 0;
  return param_1;
}


// ==== .__dt__10ControllerFv @ 1005d5e0 ====

undefined4 * .debug::___dt__10ControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2760;
    _DisposeAnimLists__10ControllerFv();
    _DisposeStates__10ControllerFv(param_1);
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Change__10ControllerFP5Thing @ 1005d690 ====

undefined8 .debug::_Change__10ControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  short sVar2;
  undefined8 uVar3;
  
  ppuVar1 = &_toc;
  uVar3 = 0;
  sVar2 = _GetObjectID__9GDCObjectFv(param_2);
  if (sVar2 != -1) {
    if (*(char *)(ppuVar1 + -0x1b99) == '\0') {
      *(undefined2 *)((int)ppuVar1 + -0x6e62) = *(undefined2 *)(param_1 + 4);
      *(undefined1 *)(ppuVar1 + -0x1b99) = 1;
    }
    _SetPriorPosition__5ThingFv(param_2);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    uVar3 = FUN_100a3200(param_1,param_2);
    sVar2 = _GetObjectID__9GDCObjectFv(param_2);
    if (sVar2 != -1) {
      _CheckNextStep__10ControllerFv(param_1);
      if (*(char *)(param_1 + 0x12) != '\0') {
        _MoveBy__5ThingFUl(param_2,DAT_100b8a5c);
      }
      if (*(char *)(param_1 + 0x13) != '\0') {
        _RotateBy__5ThingFUl(param_2,DAT_100b8a5c);
      }
    }
  }
  return uVar3;
}


// ==== .ChangeTime__10ControllerFUl @ 1005d7d0 ====

void .debug::_ChangeTime__10ControllerFUl(int param_1)

{
  if (DAT_100b8a60 != 0) {
    DAT_100b8a5c = param_1 - DAT_100b8a60;
    if ((DAT_100b77c4 != 0) && (600 < DAT_100b8a5c)) {
      DAT_100b8a5c = 0;
    }
  }
  DAT_100b8a60 = param_1;
  return;
}


// ==== .PrivateChange__10ControllerFP5Thing @ 1005d850 ====

undefined8 .debug::_PrivateChange__10ControllerFP5Thing(void)

{
  return 0;
}


// ==== .DrawDebugInfo__10ControllerFP6Window @ 1005d890 ====

void .debug::_DrawDebugInfo__10ControllerFP6Window(void)

{
  return;
}


// ==== .SetPath__10ControllerFPc @ 1005d8d0 ====

undefined8 .debug::_SetPath__10ControllerFPc(undefined8 param_1)

{
  ulonglong uVar1;
  undefined8 uVar2;
  longlong lVar3;
  ulonglong uVar4;
  uint local_18c;
  undefined1 uStack_160;
  undefined1 uStack_15f;
  undefined2 local_15e;
  undefined4 local_15c;
  undefined2 local_158;
  undefined4 local_156;
  undefined1 auStack_152 [66];
  undefined1 auStack_110 [272];
  
  if (DAT_100b8a64 != 0) {
    .glue::DisposePtr();
    DAT_100b8a64 = 0;
  }
  uVar2 = .glue::HGetVol(auStack_110,&local_15e,&local_15c);
  if ((short)uVar2 == 0) {
    FUN_100a0700(auStack_110,param_1);
    _c2pstr(auStack_110);
    uVar2 = .glue::FSMakeFSSpec(local_15e,local_15c,auStack_110,&local_158);
    if ((short)uVar2 == 0) {
      uVar2 = .glue::ResolveAliasFile(&local_158,1,&uStack_160,&uStack_15f);
      uVar1 = (ulonglong)local_18c;
      if ((short)uVar2 == 0) {
        _absolutepathfromfilespec(&local_158,auStack_110);
        FUN_100a0770(auStack_110,uVar1 - 0x303c);
      }
      else {
        _ErrorTerminate((short)uVar2,&DAT_100b27a0);
      }
    }
    else {
      _ErrorTerminate((short)uVar2,&DAT_100b27b5);
    }
  }
  else {
    _ErrorTerminate((short)uVar2,&DAT_100b27c8);
  }
  if ((short)uVar2 == 0) {
    lVar3 = FUN_100a06e0(auStack_110);
    uVar4 = .glue::NewPtr(lVar3 + 1);
    uVar1 = (ulonglong)local_18c;
    DAT_100b8a64 = (int)uVar4;
    if ((uVar4 & 0xffffffff) == 0) {
      .glue::MemError();
      uVar1 = (ulonglong)local_18c;
    }
    else {
      FUN_100a0700(uVar4,auStack_110);
    }
    _PL_strcpy(auStack_110,&DAT_100b27dc);
    _PL_strcat(auStack_110,auStack_152);
    _PL_strcat(auStack_110,&DAT_100b27de);
    uVar2 = .glue::FSMakeFSSpec(local_158,local_156,auStack_110,uVar1 + 0x6698);
  }
  return uVar2;
}


// ==== .OpenResourceFile__10ControllerFPc @ 1005dae0 ====

undefined8 .debug::_OpenResourceFile__10ControllerFPc(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  short sVar2;
  undefined2 uVar3;
  undefined8 uVar4;
  undefined1 auStack_120 [288];
  
  ppuVar1 = &_toc;
  uVar4 = 0;
  _BumpCursor();
  if (ppuVar1[0x19a5] == (undefined *)0x0) {
    .glue::DebugStr(&DAT_100b27e1);
  }
  FUN_100a0700(&DAT_100b8a6e,param_2);
  _c2pstr(&DAT_100b8a6e);
  sVar2 = .glue::FSpOpenResFile(&DAT_100b8a68,1);
  *(short *)(param_1 + 0x10) = sVar2;
  if (sVar2 == -1) {
    FUN_100a0700(auStack_120,s_Need_More_Work_HereCould_Not_Ope_100b27e2 + 0x13);
    FUN_100a0770(auStack_120,param_2);
    _c2pstr(auStack_120);
    uVar3 = .glue::ResError();
    _ErrorTerminate(uVar3,auStack_120);
    uVar4 = 0xffffffffffffffff;
  }
  return uVar4;
}


// ==== .CloseResourceFile__10ControllerFv @ 1005dc00 ====

undefined8 .debug::_CloseResourceFile__10ControllerFv(int param_1)

{
  .glue::CloseResFile(*(undefined2 *)(param_1 + 0x10));
  return 0;
}


// ==== .AddAnimationResources__10ControllerFPc @ 1005dc60 ====

undefined8 .debug::_AddAnimationResources__10ControllerFPc(int param_1,undefined8 param_2)

{
  char cVar5;
  short sVar4;
  int *piVar2;
  undefined4 uVar3;
  undefined8 uVar1;
  longlong lVar6;
  undefined8 unaff_r29;
  int *piVar7;
  short local_230 [2];
  undefined1 auStack_22c [4];
  undefined1 auStack_228 [256];
  undefined1 auStack_128 [296];
  
  piVar7 = (int *)0x0;
  FUN_100a0700(param_1 + 0x40);
  FUN_100a0700(auStack_128,param_2);
  _c2pstr(auStack_128);
  cVar5 = _AddAnimationResourcesFromQuilt__10ControllerFPUc(param_1,auStack_128);
  if (cVar5 == '\0') {
    unaff_r29 = _OpenResourceFile__10ControllerFPc(param_1,param_2);
    if ((short)unaff_r29 == 0) {
      sVar4 = .glue::Count1Resources(0x416c7374);
      if ((0 < sVar4) &&
         (_CreateAnimListCollection__10ControllerFv(param_1), *(int *)(param_1 + 0x14) != 0)) {
        lVar6 = 1;
        while( true ) {
          if (sVar4 < (short)lVar6) break;
          piVar2 = (int *).glue::Get1IndResource(0x416c7374,lVar6);
          if (piVar2 != (int *)0x0) {
            .glue::GetResInfo(piVar2,local_230,auStack_22c,auStack_228);
            _p2cstr(auStack_228);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
            uVar3 = FUN_100a3200(*(undefined4 *)(param_1 + 0xc),auStack_228);
            *(undefined4 *)*piVar2 = uVar3;
            *(short *)(*piVar2 + 4) = local_230[0];
            .glue::DetachResource(piVar2);
            .glue::HNoPurge(piVar2);
            if (DAT_100b7c60 != 0) {
              .glue::HLock(piVar2);
              uVar1 = .glue::GetHandleSize(piVar2);
              _AddPatch__5QuiltFUlUlPUcPvUl
                        (DAT_100b7c60,0x416c7374,local_230[0],auStack_128,*piVar2,uVar1);
              _AddPatch__5QuiltFUlUlPUcPvUl
                        (DAT_100b7c60,0x414e414d,local_230[0],auStack_128,auStack_228,0x100);
              .glue::HUnlock(piVar2);
            }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
            FUN_100a3200(*(undefined4 *)(param_1 + 0x14),piVar2);
            if (local_230[0] == 1000) {
              *(undefined2 *)(param_1 + 0x1c) = 1000;
              piVar7 = piVar2;
            }
          }
          lVar6 = lVar6 + 1;
        }
        if (piVar7 != (int *)0x0) {
          *(int **)(param_1 + 0x18) = piVar7;
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
          FUN_100a3200(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)*piVar7);
        }
      }
      *(undefined2 *)(param_1 + 0x1e) = *(undefined2 *)(param_1 + 0x1c);
      _CloseResourceFile__10ControllerFv(param_1);
    }
  }
  return unaff_r29;
}


// ==== .CheckNextStep__10ControllerFv @ 1005dee0 ====

void .debug::_CheckNextStep__10ControllerFv(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  short sVar3;
  int iVar4;
  
  if (*(int **)(param_1 + 0x18) != (int *)0x0) {
    if (DAT_100b8a60 < *(uint *)(param_1 + 0x22)) {
      if ((DAT_100b77c4 != 0) && (600 < *(uint *)(param_1 + 0x22) - DAT_100b8a60)) {
        *(uint *)(param_1 + 0x22) = DAT_100b8a60;
      }
    }
    else {
      iVar4 = **(int **)(param_1 + 0x18) + *(short *)(param_1 + 0x20) * 0x16;
      sVar3 = *(short *)(param_1 + 0x26) + -1;
      iVar1 = *(int *)(iVar4 + 0x16);
      uVar2 = *(undefined4 *)(iVar4 + 0x1a);
      *(short *)(param_1 + 0x26) = sVar3;
      if (sVar3 < 1) {
        iVar4 = **(int **)(param_1 + 0x18) + *(short *)(param_1 + 0x20) * 0x16;
        if (*(short *)(iVar4 + 0x12) == 0) {
          *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) + *(short *)(iVar4 + 0x14);
        }
        else {
          _ChangeAnimList__10ControllerFss
                    (param_1,*(short *)(iVar4 + 0x12),*(undefined2 *)(iVar4 + 0x14));
        }
        _GetStepInfo__10ControllerFv(param_1);
      }
      _ChangeSteps__10ControllerFv(param_1);
      if (iVar1 != 0) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
        FUN_100a3200(param_1,iVar1,uVar2);
      }
    }
  }
  return;
}


// ==== .DoMethod__10ControllerFUlUl @ 1005e030 ====

void .debug::_DoMethod__10ControllerFUlUl(int param_1,int param_2,undefined8 param_3)

{
  undefined **ppuVar1;
  ulonglong uVar2;
  longlong lVar3;
  undefined2 uVar4;
  undefined4 uVar5;
  undefined1 auStack_40 [4];
  float local_3c;
  float local_38;
  float local_34 [2];
  float local_2c;
  float local_28;
  float local_24;
  
  ppuVar1 = &_toc;
  if (param_2 == 0xcf) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    FUN_100a3200();
  }
  else if (param_2 < 0xcf) {
    uVar4 = (undefined2)param_3;
    if (param_2 == 0x70) {
      if (*(int *)(param_1 + 0xc) != 0) {
        _SetType__5ThingFs(*(int *)(param_1 + 0xc),uVar4);
      }
    }
    else if (param_2 < 0x70) {
      if (param_2 == 0x6a) {
        if (DAT_100b7724 != 0) {
          _StartSoundEffectIfInScene__11SoundSystemFsP5Thing
                    (DAT_100b7724,uVar4,*(undefined4 *)(param_1 + 0xc));
        }
      }
      else if (param_2 < 0x6a) {
        if (param_2 == 0x65) {
          _CheckState__10ControllerFs(param_1,uVar4);
        }
      }
      else if (param_2 < 0x6d) {
        _SaveCurrentState__10ControllerFv();
        _SaveCurrentAnim__10ControllerFv(param_1);
      }
    }
    else {
      uVar5 = (undefined4)param_3;
      if (param_2 == 0x7a) {
        if (*(int *)(param_1 + 0xc) != 0) {
          _GetRotation__5ThingFP5RwV3d(*(int *)(param_1 + 0xc),local_34);
          _RotateTo__5ThingFfff
                    ((double)local_34[0],
                     (double)(float)((double)CONCAT44(0x43300000,uVar5) -
                                    *(double *)ppuVar1[-0x1c5e]),(double)local_2c,
                     *(undefined4 *)(param_1 + 0xc));
        }
      }
      else if (param_2 < 0x7a) {
        if ((0x78 < param_2) && (*(int *)(param_1 + 0xc) != 0)) {
          _GetRotation__5ThingFP5RwV3d(*(int *)(param_1 + 0xc),auStack_40);
          _RotateTo__5ThingFfff
                    ((double)(float)((double)CONCAT44(0x43300000,uVar5) -
                                    *(double *)ppuVar1[-0x1c5e]),(double)local_3c,(double)local_38,
                     *(undefined4 *)(param_1 + 0xc));
        }
      }
      else if ((param_2 < 0x7c) && (*(int *)(param_1 + 0xc) != 0)) {
        _GetRotation__5ThingFP5RwV3d(*(int *)(param_1 + 0xc),&local_28);
        _RotateTo__5ThingFfff
                  ((double)local_28,(double)local_24,
                   (double)(float)((double)CONCAT44(0x43300000,uVar5) - *(double *)ppuVar1[-0x1c5e])
                   ,*(undefined4 *)(param_1 + 0xc));
      }
    }
  }
  else if (param_2 == 0x9c7) {
    lVar3 = _GetCurrentPage__4PageFv();
    if (lVar3 != 0) {
      uVar4 = _GetCommand__5ThingFv(*(undefined4 *)(param_1 + 0xc));
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(lVar3,uVar4,0);
    }
  }
  else if (param_2 < 0x9c7) {
    if (param_2 == 0x9c5) {
      if (DAT_100b7720 != 0) {
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
        FUN_100a3200(DAT_100b7720,param_3,0);
      }
    }
    else if (param_2 < 0x9c5) {
      if ((param_2 == 700) && (*(int *)(param_1 + 0xc) != 0)) {
        _UseThing__5ThingFUc(*(int *)(param_1 + 0xc),0);
        if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(*(int *)(param_1 + 0xc),1);
        }
      }
    }
    else {
      uVar2 = _GetCurrentPage__4PageFv();
      if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(uVar2,param_3,0);
      }
    }
  }
  else if (param_2 == 0xafc) {
    if (*(int *)(param_1 + 0xc) != 0) {
      _SetVisible__5ThingFUc(*(int *)(param_1 + 0xc),0);
    }
  }
  else if (((param_2 < 0xafc) && (0xafa < param_2)) && (*(int *)(param_1 + 0xc) != 0)) {
    _SetVisible__5ThingFUc(*(int *)(param_1 + 0xc),1);
  }
  return;
}


// ==== .SetControlledThing__10ControllerFP5Thing @ 1005e3a0 ====

void .debug::_SetControlledThing__10ControllerFP5Thing(int param_1,undefined4 param_2)

{
  *(undefined4 *)(param_1 + 0xc) = param_2;
  return;
}


// ==== .DisposeAnimLists__10ControllerFv @ 1005e3f0 ====

void .debug::_DisposeAnimLists__10ControllerFv(int param_1)

{
  undefined **ppuVar1;
  char cVar2;
  
  ppuVar1 = &_toc;
  if (*(int *)(param_1 + 0x14) != 0) {
    cVar2 = _RemoveReference__16SharedCollectionFv();
    if (cVar2 == '\0') {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x14),ppuVar1[-0x1e84],0);
      if (*(int *)(param_1 + 0x14) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)(param_1 + 0x14),1);
      }
    }
    *(undefined4 *)(param_1 + 0x14) = 0;
    *(undefined4 *)(param_1 + 0x18) = 0;
  }
  return;
}


// ==== .CreateAnimListCollection__10ControllerFv @ 1005e4b0 ====

void .debug::_CreateAnimListCollection__10ControllerFv(int param_1)

{
  ulonglong uVar1;
  undefined2 uVar2;
  uint local_3c;
  
  if (*(int *)(param_1 + 0x14) == 0) {
    uVar1 = FUN_1009c350(0x1e);
    if (uVar1 != 0) {
      ___ct__16SharedCollectionFv();
    }
    *(int *)(param_1 + 0x14) = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate(uVar2,(ulonglong)local_3c + 0x445);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,5);
    }
  }
  return;
}


// ==== .CreateStateCollection__10ControllerFv @ 1005e590 ====

void .debug::_CreateStateCollection__10ControllerFv(int param_1)

{
  ulonglong uVar1;
  undefined2 uVar2;
  uint local_3c;
  
  if (*(int *)(param_1 + 0x34) == 0) {
    uVar1 = FUN_1009c350(0x1e);
    if (uVar1 != 0) {
      ___ct__16SharedCollectionFv();
    }
    *(int *)(param_1 + 0x34) = (int)uVar1;
    if ((uVar1 & 0xffffffff) == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate(uVar2,(ulonglong)local_3c + 0x476);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,5);
    }
  }
  return;
}


// ==== .AddStateResources__10ControllerFPc @ 1005e670 ====

undefined8 .debug::_AddStateResources__10ControllerFPc(int param_1,undefined8 param_2)

{
  ulonglong uVar1;
  char cVar6;
  short sVar4;
  undefined2 uVar5;
  int *piVar3;
  undefined8 uVar2;
  longlong lVar7;
  undefined8 unaff_r30;
  uint local_35c;
  undefined2 local_330 [2];
  undefined1 auStack_32c [4];
  undefined1 auStack_328 [256];
  undefined1 auStack_228 [256];
  undefined1 auStack_128 [296];
  
  _CreateStateCollection__10ControllerFv();
  if (*(int *)(param_1 + 0x34) != 0) {
    FUN_100a0700(param_1 + 0x40,param_2);
    FUN_100a0700(auStack_228,param_2);
    _c2pstr(auStack_228);
    cVar6 = _AddStateResourcesFromQuilt__10ControllerFPUc(param_1,auStack_228);
    if (cVar6 == '\0') {
      unaff_r30 = _OpenResourceFile__10ControllerFPc(param_1,param_2);
      if ((short)unaff_r30 == 0) {
        sVar4 = .glue::Count1Resources(0x5374626c);
        uVar1 = (ulonglong)local_35c;
        if (sVar4 < 1) {
          FUN_100a0700(auStack_128,param_2);
          FUN_100a0770(auStack_128,uVar1 + 0x49e);
          _c2pstr(auStack_128);
          uVar5 = .glue::ResError();
          _ErrorTerminate(uVar5,auStack_128);
        }
        lVar7 = 1;
        while( true ) {
          if (sVar4 < (short)lVar7) break;
          piVar3 = (int *).glue::Get1IndResource(0x5374626c,lVar7);
          if (piVar3 != (int *)0x0) {
            .glue::GetResInfo(piVar3,local_330,auStack_32c,auStack_328);
            *(undefined2 *)(*piVar3 + 2) = local_330[0];
            .glue::DetachResource(piVar3);
            .glue::HNoPurge(piVar3);
            if (DAT_100b7c60 != 0) {
              .glue::HLock(piVar3);
              uVar2 = .glue::GetHandleSize(piVar3);
              _AddPatch__5QuiltFUlUlPUcPvUl
                        (DAT_100b7c60,0x5374626c,local_330[0],auStack_228,*piVar3,uVar2);
              .glue::HUnlock(piVar3);
            }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
            FUN_100a3200(*(undefined4 *)(param_1 + 0x34),piVar3);
            if (*(char *)*piVar3 != '\0') {
              *(int **)(param_1 + 0x38) = piVar3;
              *(undefined2 *)(param_1 + 0x3c) = local_330[0];
            }
          }
          lVar7 = lVar7 + 1;
        }
        *(undefined2 *)(param_1 + 0x3e) = *(undefined2 *)(param_1 + 0x3c);
        _CloseResourceFile__10ControllerFv(param_1);
      }
    }
  }
  return unaff_r30;
}


// ==== .CheckState__10ControllerFs @ 1005e8c0 ====

void .debug::_CheckState__10ControllerFs(int param_1,short param_2)

{
  undefined2 uVar1;
  int *piVar2;
  undefined **ppuVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  undefined4 uVar8;
  int iVar9;
  short sVar10;
  uint local_3c;
  
  ppuVar3 = &_toc;
  bVar7 = false;
  if (param_2 < 0) {
    param_2 = -param_2;
  }
  piVar2 = *(int **)(param_1 + 0x38);
  if (piVar2 != (int *)0x0) {
    iVar5 = *piVar2;
    sVar10 = 0;
    iVar6 = 0;
    while( true ) {
      if (*(short *)(iVar5 + 0xc) <= sVar10) break;
      if (*(short *)(iVar5 + iVar6 + 0xe) == param_2) {
        bVar7 = true;
        break;
      }
      iVar6 = iVar6 + 0x10;
      sVar10 = sVar10 + 1;
    }
    if (bVar7) {
      iVar9 = sVar10 * 0x10;
      iVar4 = *piVar2 + iVar9;
      sVar10 = *(short *)(iVar4 + 0x12);
      iVar6 = *(int *)(iVar4 + 0x16);
      uVar8 = *(undefined4 *)(iVar4 + 0x1a);
      if (sVar10 != 0) {
        if (sVar10 == 999) {
          sVar10 = *(short *)(param_1 + 0x6a);
          uVar1 = *(undefined2 *)(param_1 + 0x6c);
        }
        else {
          uVar1 = *(undefined2 *)(iVar5 + iVar9 + 0x14);
        }
        ppuVar3 = &_toc;
        _ChangeAnimList__10ControllerFss(param_1,sVar10,uVar1);
        _GetStepInfo__10ControllerFv(param_1);
        _ChangeSteps__10ControllerFv(param_1);
      }
      sVar10 = *(short *)(**(int **)(param_1 + 0x38) + iVar9 + 0x10);
      if (sVar10 != 0) {
        if (sVar10 == 999) {
          sVar10 = *(short *)(param_1 + 0x68);
        }
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
        iVar5 = FUN_100a3200(*(undefined4 *)(param_1 + 0x34),ppuVar3[-0x1d7f],sVar10);
        if (iVar5 == 0) {
          _ErrorTerminate(sVar10,(ulonglong)local_3c + 0x4c0);
        }
        else {
          *(int *)(param_1 + 0x38) = iVar5;
          *(short *)(param_1 + 0x3e) = sVar10;
        }
      }
    }
    else {
      iVar6 = *(int *)(*piVar2 + 4);
      uVar8 = *(undefined4 *)(*piVar2 + 8);
    }
    if (iVar6 != 0) {
                    /* VCALL slot 0x1c: AttachColorTable | DoMethod | EraseToColor |
                       GetRelativePoint | HandleAllAccepted | Init | InitFromStream | InitSoundSet |
                       OpenDataFork | PickClump | Populate | ReadSavedGameData | Replace */
      FUN_100a3200(param_1,iVar6,uVar8);
    }
  }
  return;
}


// ==== .DisposeStates__10ControllerFv @ 1005eaa0 ====

void .debug::_DisposeStates__10ControllerFv(int param_1)

{
  undefined **ppuVar1;
  char cVar2;
  
  ppuVar1 = &_toc;
  if (*(int *)(param_1 + 0x34) != 0) {
    cVar2 = _RemoveReference__16SharedCollectionFv();
    if (cVar2 == '\0') {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x34),ppuVar1[-0x1e84],0);
      if (*(int *)(param_1 + 0x34) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)(param_1 + 0x34),1);
      }
    }
    *(undefined4 *)(param_1 + 0x34) = 0;
    *(undefined4 *)(param_1 + 0x38) = 0;
  }
  return;
}


// ==== .ChangeAnimList__10ControllerFss @ 1005eb60 ====

void .debug::_ChangeAnimList__10ControllerFss(int param_1,undefined2 param_2,short param_3)

{
  short sVar1;
  int iVar2;
  uint local_3c;
  
  if (*(int *)(param_1 + 0x14) != 0) {
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    iVar2 = FUN_100a3200(*(int *)(param_1 + 0x14),PTR_PTR_100aadd0,param_2);
    if (iVar2 == 0) {
      _ErrorTerminate(param_2,(ulonglong)local_3c + 0x4ce);
    }
    else {
      *(undefined2 *)(param_1 + 0x1e) = param_2;
      if (param_3 != -9999) {
        *(short *)(param_1 + 0x20) = param_3;
      }
      *(int *)(param_1 + 0x18) = iVar2;
      while( true ) {
        sVar1 = *(short *)(**(int **)(param_1 + 0x18) + 6);
        if (*(short *)(param_1 + 0x20) < sVar1) break;
        *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) - sVar1;
      }
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)**(int **)(param_1 + 0x18));
    }
  }
  return;
}


// ==== .GetStepInfo__10ControllerFv @ 1005ec80 ====

void .debug::_GetStepInfo__10ControllerFv(int param_1)

{
  short sVar1;
  
  while( true ) {
    sVar1 = *(short *)(**(int **)(param_1 + 0x18) + 6);
    if (*(short *)(param_1 + 0x20) < sVar1) break;
    *(short *)(param_1 + 0x20) = *(short *)(param_1 + 0x20) - sVar1;
  }
  *(undefined2 *)(param_1 + 0x28) =
       *(undefined2 *)(**(int **)(param_1 + 0x18) + *(short *)(param_1 + 0x20) * 0x16 + 0xe);
  *(undefined2 *)(param_1 + 0x26) =
       *(undefined2 *)(**(int **)(param_1 + 0x18) + *(short *)(param_1 + 0x20) * 0x16 + 0xc);
  *(undefined2 *)(param_1 + 0x2a) =
       *(undefined2 *)(**(int **)(param_1 + 0x18) + *(short *)(param_1 + 0x20) * 0x16 + 0x10);
                    /* VCALL slot 0x6c: DoStopAndSetTimer | GetOptionValue | PaintWindow | Render |
                       SetFrame | StartNewBox */
  FUN_100a3200();
  return;
}


// ==== .ChangeSteps__10ControllerFv @ 1005ed50 ====

void .debug::_ChangeSteps__10ControllerFv(int param_1)

{
  *(int *)(param_1 + 0x22) =
       DAT_100b8a60 + *(int *)(**(int **)(param_1 + 0x18) + *(short *)(param_1 + 0x20) * 0x16 + 8);
  return;
}


// ==== .MakeObject__10ControllerFP9WorldItem @ 1005edb0 ====

longlong .debug::_MakeObject__10ControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x76);
  if (lVar1 != 0) {
    ___ct__10ControllerFv();
  }
  return lVar1;
}


// ==== .ApplyGravity__10ControllerFv @ 1005ee30 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void .debug::_ApplyGravity__10ControllerFv(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
    _ImpetusBy__5ThingFfffUc
              ((double)*(float *)PTR_DAT_100ab260,
               -(double)(_DAT_100b275c *
                        (float)((double)CONCAT44(0x43300000,DAT_100b8a5c) -
                               *(double *)PTR_DAT_100ab258)),(double)*(float *)PTR_DAT_100ab260);
  }
  return;
}


// ==== .PossibleTarget__10ControllerFP5Thing @ 1005eee0 ====

void .debug::_PossibleTarget__10ControllerFP5Thing(void)

{
  return;
}


// ==== .ApplyDamage__10ControllerFs @ 1005ef20 ====

undefined8 .debug::_ApplyDamage__10ControllerFs(void)

{
  return 0;
}


// ==== .ResetStateAndAnim__10ControllerFv @ 1005ef60 ====

void .debug::_ResetStateAndAnim__10ControllerFv(int param_1)

{
  int iVar1;
  uint local_3c;
  
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  iVar1 = FUN_100a3200(*(undefined4 *)(param_1 + 0x34),PTR_PTR_100aadd4,
                       *(undefined2 *)(param_1 + 0x3c));
  if (iVar1 == 0) {
    _ErrorTerminate(*(undefined2 *)(param_1 + 0x3c),(ulonglong)local_3c + 0x4e5);
  }
  else {
    *(int *)(param_1 + 0x38) = iVar1;
  }
  _ChangeAnimList__10ControllerFss(param_1,1000,0);
  _SaveCurrentState__10ControllerFv(param_1);
  _SaveCurrentAnim__10ControllerFv(param_1);
  return;
}


// ==== .WriteController__10ControllerFP13WorldItemLists @ 1005f030 ====

void .debug::_WriteController__10ControllerFP13WorldItemLists(int param_1,int param_2,short param_3)

{
  int iVar1;
  
  iVar1 = param_2 + param_3 * 0x54;
  *(undefined2 *)(iVar1 + 0x1e) = *(undefined2 *)(param_1 + 4);
  if (*(int *)(param_1 + 0x34) == 0) {
    *(undefined1 *)(iVar1 + 0x20) = 0;
  }
  else {
    *(undefined1 *)(iVar1 + 0x20) = 1;
    FUN_100a0700(param_2 + param_3 * 0x54 + 0x21,param_1 + 0x40);
  }
  return;
}


// ==== .SoundDistance__10ControllerFv @ 1005f0e0 ====

void .debug::_SoundDistance__10ControllerFv(int param_1)

{
  undefined **ppuVar1;
  undefined8 uVar2;
  undefined1 auStack_50 [12];
  undefined1 auStack_44 [12];
  undefined1 auStack_38 [56];
  
  ppuVar1 = &_toc;
  _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0xc),auStack_50);
  _GetPosition__5ThingFP5RwV3d(ppuVar1[0x19a2],auStack_44);
  _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_50,auStack_44,auStack_38);
  uVar2 = _VectorMagnitude__FP5RwV3d(auStack_38);
  _GetType__5ThingFv(*(undefined4 *)(param_1 + 0xc));
  _PossibleClosestThing__11SoundSystemFds(uVar2,ppuVar1[0x14d5]);
  return;
}


// ==== .AddAnimationResources__10ControllerFP10Controller @ 1005f1b0 ====

undefined8 .debug::_AddAnimationResources__10ControllerFP10Controller(int param_1,int param_2)

{
  undefined *puVar1;
  undefined **ppuVar2;
  undefined8 uVar3;
  undefined4 *puVar4;
  
  ppuVar2 = &_toc;
  if (*(int *)(param_2 + 0x14) != 0) {
    FUN_100a0700(param_1 + 0x40,param_2 + 0x40);
    uVar3 = _GetReference__16SharedCollectionFv(*(undefined4 *)(param_2 + 0x14));
    *(int *)(param_1 + 0x14) = (int)uVar3;
    puVar1 = ppuVar2[-0x1d80];
    *(undefined2 *)(param_1 + 0x1c) = *(undefined2 *)(param_2 + 0x1c);
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
    puVar4 = (undefined4 *)FUN_100a3200(uVar3,puVar1);
    *(undefined4 **)(param_1 + 0x18) = puVar4;
    *(undefined2 *)(param_1 + 0x1e) = *(undefined2 *)(param_1 + 0x1c);
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
    FUN_100a3200(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)*puVar4);
    _SaveCurrentAnim__10ControllerFv(param_1);
  }
  return 0;
}


// ==== .AddStateResources__10ControllerFP10Controller @ 1005f2b0 ====

undefined8 .debug::_AddStateResources__10ControllerFP10Controller(int param_1,int param_2)

{
  undefined2 uVar1;
  undefined4 uVar2;
  
  if (*(int *)(param_2 + 0x34) != 0) {
    FUN_100a0700(param_1 + 0x40,param_2 + 0x40);
    uVar2 = _GetReference__16SharedCollectionFv(*(undefined4 *)(param_2 + 0x34));
    *(undefined4 *)(param_1 + 0x34) = uVar2;
    *(undefined4 *)(param_1 + 0x38) = *(undefined4 *)(param_2 + 0x38);
    uVar1 = *(undefined2 *)(param_2 + 0x3c);
    *(undefined2 *)(param_1 + 0x3c) = uVar1;
    *(undefined2 *)(param_1 + 0x3e) = uVar1;
    _SaveCurrentState__10ControllerFv(param_1);
  }
  return 0;
}


// ==== .AddAnimationResources__10ControllerFs @ 1005f380 ====

void .debug::_AddAnimationResources__10ControllerFs(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined1 auStack_110 [272];
  
  uVar1 = _GetControlFiles__4GameFv(DAT_100b7720);
  .glue::GetIndString(auStack_110,uVar1,param_2);
  _p2cstr(auStack_110);
  _AddAnimationResources__10ControllerFPc(param_1,auStack_110);
  return;
}


// ==== .AddStateResources__10ControllerFs @ 1005f430 ====

void .debug::_AddStateResources__10ControllerFs(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  undefined1 auStack_110 [272];
  
  uVar1 = _GetControlFiles__4GameFv(DAT_100b7720);
  .glue::GetIndString(auStack_110,uVar1,param_2);
  _p2cstr(auStack_110);
  _AddStateResources__10ControllerFPc(param_1,auStack_110);
  return;
}


// ==== .GetCurrentStateID__10ControllerFv @ 1005f4e0 ====

undefined2 .debug::_GetCurrentStateID__10ControllerFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x3e);
}


// ==== .RotateYTowards__10ControllerFff @ 1005f520 ====

void .debug::_RotateYTowards__10ControllerFff(undefined8 param_1,double param_2)

{
  float *pfVar1;
  undefined **ppuVar2;
  int iVar3;
  undefined8 extraout_f1;
  undefined8 uVar4;
  double dVar5;
  double dVar6;
  double in_f31;
  undefined1 auStack_50 [4];
  float local_4c;
  
  ppuVar2 = &_toc;
  iVar3 = FUN_1009c618();
  pfVar1 = (float *)ppuVar2[-0x1c5c];
  dVar5 = (double)*pfVar1;
  dVar6 = (double)(float)(param_2 *
                         (double)(float)((double)CONCAT44(0x43300000,ppuVar2[0x19a3]) -
                                        *(double *)ppuVar2[-0x1c5e]));
  uVar4 = extraout_f1;
  _GetRotation__5ThingFP5RwV3d(*(undefined4 *)(iVar3 + 0xc),auStack_50);
  if (dVar5 != (double)local_4c) {
    dVar5 = (double)(float)((double)pfVar1[2] - (double)local_4c);
  }
  dVar5 = (double)_AddAngle(uVar4,dVar5);
  if (dVar6 < dVar5) {
    if (dVar5 < (double)(float)((double)pfVar1[2] - dVar6)) {
      if ((dVar5 <= dVar6) || ((double)pfVar1[3] <= dVar5)) {
        if ((dVar6 < (double)(float)((double)pfVar1[2] - dVar5)) && ((double)pfVar1[3] <= dVar5)) {
          in_f31 = -dVar6;
        }
      }
      else {
        in_f31 = dVar6;
      }
    }
    else {
      in_f31 = -(double)(float)((double)pfVar1[2] - dVar5);
    }
  }
  else {
    in_f31 = dVar5;
  }
  _RotateBy__5ThingFfff((double)*pfVar1,in_f31,(double)*pfVar1,*(undefined4 *)(iVar3 + 0xc));
  FUN_1009c668();
  return;
}


// ==== .AddAnimationResourcesFromQuilt__10ControllerFPUc @ 1005f690 ====

undefined8 .debug::_AddAnimationResourcesFromQuilt__10ControllerFPUc(int param_1,undefined8 param_2)

{
  short sVar3;
  longlong lVar1;
  short sVar4;
  undefined2 uVar5;
  undefined4 uVar2;
  undefined8 uVar6;
  undefined4 *puVar7;
  ulonglong uVar8;
  short sVar9;
  undefined4 *local_40 [16];
  
  uVar6 = 0;
  puVar7 = (undefined4 *)0x0;
  if (DAT_100b7c60 != 0) {
    sVar3 = _CountPatches__5QuiltFUlPUc(DAT_100b7c60,0x416c7374,param_2);
    if ((0 < sVar3) &&
       (_CreateAnimListCollection__10ControllerFv(param_1), *(int *)(param_1 + 0x14) != 0)) {
      uVar8 = 1000;
      for (sVar9 = 0; sVar9 < sVar3; sVar9 = sVar9 + 1) {
        lVar1 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x416c7374,uVar8,param_2,0,0);
        if (lVar1 == 0) {
          sVar9 = sVar9 + -1;
        }
        else {
          uVar6 = .glue::GetPtrSize();
          sVar4 = .glue::PtrToHand(lVar1,local_40,uVar6);
          if (sVar4 != 0) {
            uVar5 = .glue::MemError();
            _ErrorTerminate(uVar5,s_Start_State_Missing_Not_Enough_M_100b28b6 + 0x13);
          }
          _ReleasePatch__5QuiltFPv(DAT_100b7c60,lVar1);
          uVar6 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x414e414d,uVar8,param_2,1,0);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
          uVar2 = FUN_100a3200(*(undefined4 *)(param_1 + 0xc),uVar6);
          *(undefined4 *)*local_40[0] = uVar2;
          _ReleasePatch__5QuiltFPv(DAT_100b7c60,uVar6);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x14),local_40[0]);
          if ((uVar8 & 0xffffffff) == 1000) {
            *(undefined2 *)(param_1 + 0x1c) = 1000;
            puVar7 = local_40[0];
          }
        }
        uVar8 = uVar8 + 1;
      }
      if (puVar7 != (undefined4 *)0x0) {
        *(undefined4 **)(param_1 + 0x18) = puVar7;
                    /* VCALL slot 0x74: CheckNeeds | EndUpdate | PickClump | SetAnimation |
                       ShowPausedMessage | TurnToBestDirection */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xc),*(undefined4 *)*puVar7);
      }
      uVar6 = 1;
    }
  }
  return uVar6;
}


// ==== .AddStateResourcesFromQuilt__10ControllerFPUc @ 1005f8b0 ====

undefined8 .debug::_AddStateResourcesFromQuilt__10ControllerFPUc(int param_1,undefined8 param_2)

{
  short sVar2;
  longlong lVar1;
  short sVar3;
  undefined2 uVar4;
  undefined8 uVar5;
  longlong lVar6;
  short sVar7;
  undefined4 *local_40 [16];
  
  uVar5 = 0;
  if (DAT_100b7c60 != 0) {
    sVar2 = _CountPatches__5QuiltFUlPUc(DAT_100b7c60,0x5374626c,param_2);
    if (0 < sVar2) {
      lVar6 = 1000;
      for (sVar7 = 0; sVar7 < sVar2; sVar7 = sVar7 + 1) {
        lVar1 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x5374626c,lVar6,param_2,0,0);
        if (lVar1 == 0) {
          sVar7 = sVar7 + -1;
        }
        else {
          uVar5 = .glue::GetPtrSize();
          sVar3 = .glue::PtrToHand(lVar1,local_40,uVar5);
          if (sVar3 != 0) {
            uVar4 = .glue::MemError();
            _ErrorTerminate(uVar4,s_Start_State_Missing_Not_Enough_M_100b28b6 + 0x3c);
          }
          _ReleasePatch__5QuiltFPv(DAT_100b7c60,lVar1);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x34),local_40[0]);
          if (*(char *)*local_40[0] != '\0') {
            if (*(int *)(param_1 + 0x38) == 0) {
              *(undefined4 **)(param_1 + 0x38) = local_40[0];
              *(short *)(param_1 + 0x3c) = (short)lVar6;
            }
            else {
              _ErrorTerminate(lVar6,s_Start_State_Missing_Not_Enough_M_100b28b6 + 0x61);
            }
          }
        }
        lVar6 = lVar6 + 1;
      }
      uVar5 = 1;
      *(undefined2 *)(param_1 + 0x3e) = *(undefined2 *)(param_1 + 0x3c);
    }
  }
  return uVar5;
}


// ==== .SaveCurrentState__10ControllerFv @ 1005fa60 ====

void .debug::_SaveCurrentState__10ControllerFv(int param_1)

{
  *(undefined2 *)(param_1 + 0x68) = *(undefined2 *)(param_1 + 0x3e);
  return;
}


// ==== .SaveCurrentAnim__10ControllerFv @ 1005faa0 ====

void .debug::_SaveCurrentAnim__10ControllerFv(int param_1)

{
  *(undefined2 *)(param_1 + 0x6a) = *(undefined2 *)(param_1 + 0x1e);
  *(undefined2 *)(param_1 + 0x6c) = *(undefined2 *)(param_1 + 0x20);
  return;
}


// ==== .GetTimePassed__10ControllerFv @ 1005faf0 ====

undefined4 .debug::_GetTimePassed__10ControllerFv(void)

{
  return DAT_100b8a5c;
}


// ==== .SetObjectID__10ControllerFs @ 1005fb30 ====

void .debug::_SetObjectID__10ControllerFs(int param_1)

{
  _SetObjectID__9GDCObjectFs();
  *(int *)(param_1 + 0x72) = (int)*(short *)(param_1 + 6);
  return;
}


// ==== .GetControlledThing__10ControllerFv @ 1005fba0 ====

undefined4 .debug::_GetControlledThing__10ControllerFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0xc);
}


// ==== .GetTarget__10ControllerFv @ 1005fbe0 ====

undefined8 .debug::_GetTarget__10ControllerFv(void)

{
  return 0;
}
