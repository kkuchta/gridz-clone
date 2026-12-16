// ==== .__ct__10MultiWorldFv @ 10058c20 ====

undefined4 * .debug::___ct__10MultiWorldFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9AnimWorldFv();
  *param_1 = ppuVar1 + 0x6e;
  *(undefined2 *)(param_1 + 1) = 0x80;
  param_1[0x2c] = 0;
  param_1[0x2b] = 0;
  param_1[0x2d] = 0;
  return param_1;
}


// ==== .__dt__10MultiWorldFv @ 10058ca0 ====

undefined4 * .debug::___dt__10MultiWorldFv(undefined4 *param_1,short param_2)

{
  undefined **ppuVar1;
  undefined **local_3c;
  
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s_Offsets_AnimWorld_Could_Not_Be_A_100b2560 + 0x28;
    if (param_1[0x2c] == 0) {
      ppuVar1 = &_toc;
      if (param_1[0x2b] != 0) {
        .glue::DisposePtr();
        param_1[0x2b] = 0;
        ppuVar1 = local_3c;
      }
    }
    else {
      .glue::HUnlock();
      .glue::DisposeHandle(param_1[0x2c]);
      param_1[0x2c] = 0;
      param_1[0x2b] = 0;
      ppuVar1 = local_3c;
    }
    if (param_1[0x2d] != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
      FUN_100a3200(param_1[0x2d],ppuVar1[-0x1ebc],0);
      if (param_1[0x2d] != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(param_1[0x2d],1);
      }
      param_1[0x2d] = 0;
    }
    ___dt__9AnimWorldFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateIOffScreen__10MultiWorldFPcssUc @ 10058dd0 ====

undefined8
.debug::_PrivateIOffScreen__10MultiWorldFPcssUc
          (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5)

{
  char cVar5;
  undefined2 uVar4;
  int iVar3;
  ulonglong uVar1;
  longlong lVar2;
  short sVar6;
  undefined8 uVar7;
  short sVar8;
  uint local_14c;
  undefined1 auStack_120 [288];
  
  uVar7 = 0;
  cVar5 = _InitMultiFromQuilt__10MultiWorldFUlsPcUc(param_1,(short)param_3,param_4,param_2);
  if ((cVar5 == '\0') && (uVar7 = _OpenImageFile__9OffScreenFPc(param_1,param_2), (short)uVar7 == 0)
     ) {
    if ((short)param_3 == 0) {
      param_3 = 1000;
    }
    uVar4 = .glue::Count1Resources(0x50494354);
    sVar6 = (short)param_4;
    *(undefined2 *)(param_1 + 0x5c) = uVar4;
    if ((0 < sVar6) && (sVar6 < *(short *)(param_1 + 0x5c))) {
      *(short *)(param_1 + 0x5c) = sVar6;
    }
    iVar3 = .glue::GetResource(0x504e5423,1000);
    *(int *)(param_1 + 0xb0) = iVar3;
    if (iVar3 == 0) {
      _CloseImageFile__9OffScreenFv(param_1);
      uVar7 = _PrivateIOffScreen__9AnimWorldFPcssUc(param_1,param_2,param_3,param_4,param_5);
    }
    else {
      .glue::DetachResource();
      .glue::HUnlock(*(undefined4 *)(param_1 + 0xb0));
      .glue::HNoPurge(*(undefined4 *)(param_1 + 0xb0));
      .glue::MoveHHi(*(undefined4 *)(param_1 + 0xb0));
      .glue::HLock(*(undefined4 *)(param_1 + 0xb0));
      *(undefined4 *)(param_1 + 0xac) = **(undefined4 **)(param_1 + 0xb0);
      _CloseImageFile__9OffScreenFv(param_1);
      if (DAT_100b7c60 != 0) {
        FUN_100a0700(auStack_120,param_2);
        _c2pstr(auStack_120);
        _AddPatch__5QuiltFUlUlPUcPvUl
                  (DAT_100b7c60,0x504e5423,1000,auStack_120,*(undefined4 *)(param_1 + 0xac),
                   ((longlong)*(short *)(param_1 + 0x5c) + 1U & 0x3fffffff) << 2);
      }
      uVar1 = FUN_1009c350(0x1c);
      if (uVar1 != 0) {
        ___ct__14Collection_gdcFv();
      }
      *(int *)(param_1 + 0xb4) = (int)uVar1;
      if ((uVar1 & 0xffffffff) == 0) {
        uVar4 = .glue::MemError();
        _ErrorTerminate(uVar4,(ulonglong)local_14c + 0x210);
      }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(*(undefined4 *)(param_1 + 0xb4),*(undefined2 *)(param_1 + 0x5c));
      sVar6 = (short)param_3;
      for (sVar8 = 0; sVar8 < *(short *)(param_1 + 0x5c); sVar8 = sVar8 + 1) {
        lVar2 = _NewAnimWorld__9AnimWorldFPcssUc(param_2,sVar6,1,param_5);
        if (lVar2 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200();
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0xb4),lVar2);
        }
        sVar6 = sVar6 + 1;
      }
    }
  }
  return uVar7;
}


// ==== .GetMultiWorld__10MultiWorldFPc @ 10059080 ====

ulonglong .debug::_GetMultiWorld__10MultiWorldFPc(undefined8 param_1)

{
  int iVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  undefined2 uVar4;
  short sVar5;
  int local_17c;
  undefined1 local_150 [4];
  short sStack_14c;
  short sStack_14a;
  undefined1 local_148 [8];
  undefined1 local_140 [8];
  undefined1 local_138 [8];
  undefined1 auStack_130 [304];
  
  sStack_14a = (short)*(undefined8 *)PTR_DAT_100ab23c;
  sStack_14c = (short)((ulonglong)*(undefined8 *)PTR_DAT_100ab23c >> 0x10);
  .glue::OffsetRect(local_150,
                    DAT_100b8852 -
                    (short)((int)(((longlong)sStack_14a & 0xffffffffU) >> 0x1f) + (int)sStack_14a >>
                           1),
                    (DAT_100b8850 -
                    (short)((int)(((longlong)sStack_14c & 0xffffffffU) >> 0x1f) + (int)sStack_14c >>
                           1)) + -0x24);
  .glue::OffsetRect(local_148,0,0x20);
  iVar1 = local_17c;
  if (DAT_100b884c == 0) {
    uVar2 = FUN_1009c350(0x1c);
    if (uVar2 != 0) {
      ___ct__14Collection_gdcFv();
    }
    DAT_100b884c = (int)uVar2;
    if ((uVar2 & 0xffffffff) == 0) {
      _ErrorTerminate(0,&DAT_100b2623);
    }
    else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar2,0x19);
      iVar1 = local_17c;
    }
  }
  if (DAT_100b8854 != '\0') {
    _SavePort__9OffScreenFv();
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
    FUN_100a3200();
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200();
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
    FUN_100a3200(DAT_100b7d90,local_140);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
    FUN_100a3200(DAT_100b7d90,local_138);
    uVar3 = FUN_100a06e0(&DAT_100b2618);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
    FUN_100a3200(DAT_100b7d90,&DAT_100b2618,uVar3,local_150,1);
    uVar4 = FUN_100a06e0(param_1);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
    FUN_100a3200(DAT_100b7d90,param_1,uVar4,local_148,1);
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
    iVar1 = local_17c;
    _RestorePort__9OffScreenFv();
  }
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  uVar2 = FUN_100a3200(DAT_100b884c,*(undefined4 *)(iVar1 + -0x7628),param_1);
  if (uVar2 == 0) {
    if (DAT_100b8854 != '\0') {
      _SavePort__9OffScreenFv();
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
      FUN_100a3200();
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
      FUN_100a3200();
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
      FUN_100a3200(DAT_100b7d90,local_140);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
      FUN_100a3200(DAT_100b7d90,local_138);
      uVar3 = FUN_100a06e0(s__Frame_Collection_Could_Not_Be_A_100b25e0 + 0x28);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
      FUN_100a3200(DAT_100b7d90,s__Frame_Collection_Could_Not_Be_A_100b25e0 + 0x28,uVar3,local_150,1
                  );
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
      FUN_100a3200();
      _RestorePort__9OffScreenFv();
    }
    uVar2 = FUN_1009c350(0xb8);
    if (uVar2 != 0) {
      ___ct__10MultiWorldFv();
    }
    if ((uVar2 & 0xffffffff) != 0) {
      sVar5 = _IOffScreen__9AnimWorldFPcssUc(uVar2,param_1,0,0,0);
      if (sVar5 == 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(DAT_100b884c,uVar2);
      }
      else {
        FUN_100a0700(auStack_130,s_I_think_we_are_short_on_memoryFi_100b2624 + 0x1e);
        FUN_100a0770(auStack_130,param_1);
        _c2pstr(auStack_130);
        _ErrorTerminate(sVar5,auStack_130);
        if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(uVar2,1);
        }
        uVar2 = 0;
      }
    }
  }
  else if (DAT_100b8854 != '\0') {
    _SavePort__9OffScreenFv();
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
    FUN_100a3200();
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200();
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
    FUN_100a3200(DAT_100b7d90,local_140);
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
    FUN_100a3200(DAT_100b7d90,local_138);
    uVar3 = FUN_100a06e0(s_Found__100b2611);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
    FUN_100a3200(DAT_100b7d90,s_Found__100b2611,uVar3,local_150,1);
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
    _RestorePort__9OffScreenFv();
  }
  return uVar2;
}


// ==== .CopyFrame__10MultiWorldFP9OffScreensfsUcUcs5PointP4Rect @ 10059550 ====

/* WARNING: Removing unreachable block (ram,0x100597f0) */
/* WARNING: Removing unreachable block (ram,0x100595d4) */
/* WARNING: Removing unreachable block (ram,0x1005963c) */
/* WARNING: Removing unreachable block (ram,0x100595f4) */
/* WARNING: Removing unreachable block (ram,0x1005965c) */
/* WARNING: Removing unreachable block (ram,0x10059808) */
/* WARNING: Removing unreachable block (ram,0x100597e4) */
/* WARNING: Removing unreachable block (ram,0x100597f4) */
/* WARNING: Removing unreachable block (ram,0x100597fc) */
/* WARNING: Removing unreachable block (ram,0x100597e8) */
/* WARNING: Removing unreachable block (ram,0x10059828) */
/* WARNING: Removing unreachable block (ram,0x10059868) */
/* WARNING: Removing unreachable block (ram,0x10059840) */
/* WARNING: Removing unreachable block (ram,0x10059850) */
/* WARNING: Removing unreachable block (ram,0x10059884) */
/* WARNING: Removing unreachable block (ram,0x10059858) */
/* WARNING: Removing unreachable block (ram,0x10059844) */
/* WARNING: Removing unreachable block (ram,0x1005985c) */
/* WARNING: Removing unreachable block (ram,0x1005984c) */
/* WARNING: Removing unreachable block (ram,0x10059890) */
/* WARNING: Removing unreachable block (ram,0x100598a4) */
/* WARNING: Removing unreachable block (ram,0x100598b4) */

void .debug::_CopyFrame__10MultiWorldFP9OffScreensfsUcUcs5PointP4Rect(int param_1)

{
  ulonglong uVar1;
  undefined2 in_r7;
  undefined1 local_a0 [160];
  
  uVar1 = ZEXT48(&_toc);
  if (*(int *)(param_1 + 0xac) == 0) {
    _CopyFrame__9AnimWorldFP9OffScreensfsUcUcs5PointP4Rect();
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xb4),in_r7,local_a0);
    _ErrorTerminate(in_r7,uVar1 + 0x281);
  }
  return;
}


// ==== .GetAnimWorldFromFrame__10MultiWorldFs @ 10059960 ====

undefined4 .debug::_GetAnimWorldFromFrame__10MultiWorldFs(int param_1,undefined2 param_2)

{
  undefined1 local_10 [16];
  
  if (*(int *)(param_1 + 0xb4) != 0) {
    _Get__14Collection_gdcFlPl(*(int *)(param_1 + 0xb4),param_2,local_10);
  }
  return 0;
}


// ==== .GetOffsetFromFrame__10MultiWorldFs @ 100599e0 ====

void .debug::_GetOffsetFromFrame__10MultiWorldFs(undefined4 *param_1,int param_2,short param_3)

{
  int iVar1;
  undefined4 local_10;
  
  iVar1 = *(int *)(param_2 + 0xac);
  local_10 = 0;
  if (iVar1 != 0) {
    local_10 = CONCAT22(*(undefined2 *)(iVar1 + param_3 * 4),
                        *(undefined2 *)(iVar1 + param_3 * 4 + 2));
  }
  *param_1 = local_10;
  return;
}


// ==== .InitMultiFromQuilt__10MultiWorldFUlsPcUc @ 10059a60 ====

undefined8
.debug::_InitMultiFromQuilt__10MultiWorldFUlsPcUc
          (int param_1,ulonglong param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5)

{
  longlong lVar1;
  int iVar4;
  short sVar5;
  ulonglong uVar2;
  undefined2 uVar6;
  longlong lVar3;
  undefined8 uVar7;
  uint local_14c;
  undefined1 auStack_120 [288];
  
  uVar7 = 0;
  if (DAT_100b7c60 != 0) {
    FUN_100a0700(auStack_120,param_4);
    _c2pstr(auStack_120);
    if ((param_2 & 0xffffffff) == 0) {
      param_2 = 1000;
    }
    lVar1 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x50494354,param_2,auStack_120,0,0);
    if (lVar1 != 0) {
      FUN_100a0700(param_1 + 0x1c,param_4);
      iVar4 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x504e5423,1000,auStack_120,0,0);
      *(int *)(param_1 + 0xac) = iVar4;
      if (iVar4 == 0) {
        _PrivateIOffScreen__9AnimWorldFPcssUc(param_1,param_4,(short)param_2,param_3,param_5);
      }
      else {
        sVar5 = .glue::GetPtrSize();
        *(short *)(param_1 + 0x5c) = (short)(((longlong)sVar5 & 0xffffffffU) >> 2);
        .glue::PtrToHand(*(undefined4 *)(param_1 + 0xac),param_1 + 0xb0);
        _ReleasePatch__5QuiltFPv(DAT_100b7c60,*(undefined4 *)(param_1 + 0xac));
        .glue::HUnlock(*(undefined4 *)(param_1 + 0xb0));
        .glue::HNoPurge(*(undefined4 *)(param_1 + 0xb0));
        .glue::MoveHHi(*(undefined4 *)(param_1 + 0xb0));
        .glue::HLock(*(undefined4 *)(param_1 + 0xb0));
        sVar5 = (short)param_3;
        *(undefined4 *)(param_1 + 0xac) = **(undefined4 **)(param_1 + 0xb0);
        *(short *)(param_1 + 0x5c) = *(short *)(param_1 + 0x5c) + -1;
        if ((0 < sVar5) && (sVar5 < *(short *)(param_1 + 0x5c))) {
          *(short *)(param_1 + 0x5c) = sVar5;
        }
        uVar2 = FUN_1009c350(0x1c);
        if (uVar2 != 0) {
          ___ct__14Collection_gdcFv();
        }
        *(int *)(param_1 + 0xb4) = (int)uVar2;
        if ((uVar2 & 0xffffffff) == 0) {
          uVar6 = .glue::MemError();
          _ErrorTerminate(uVar6,(ulonglong)local_14c + 0x210);
        }
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(*(undefined4 *)(param_1 + 0xb4),*(undefined2 *)(param_1 + 0x5c));
        for (sVar5 = 0; sVar5 < *(short *)(param_1 + 0x5c); sVar5 = sVar5 + 1) {
          lVar3 = _NewAnimWorld__9AnimWorldFPcssUc(param_4,(short)param_2 + sVar5,1,param_5);
          if (lVar3 != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
            FUN_100a3200();
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
            FUN_100a3200(*(undefined4 *)(param_1 + 0xb4),lVar3);
          }
        }
      }
      _ReleasePatch__5QuiltFPv(DAT_100b7c60,lVar1);
      uVar7 = 1;
    }
  }
  return uVar7;
}


// ==== .DrawFrame__10MultiWorldFP9OffScreensfsUcUcs5PointP4Rect @ 10059d10 ====

/* WARNING: Removing unreachable block (ram,0x10059fb0) */
/* WARNING: Removing unreachable block (ram,0x10059d94) */
/* WARNING: Removing unreachable block (ram,0x10059dfc) */
/* WARNING: Removing unreachable block (ram,0x10059db4) */
/* WARNING: Removing unreachable block (ram,0x10059e1c) */
/* WARNING: Removing unreachable block (ram,0x10059fc8) */
/* WARNING: Removing unreachable block (ram,0x10059fa4) */
/* WARNING: Removing unreachable block (ram,0x10059fb4) */
/* WARNING: Removing unreachable block (ram,0x10059fbc) */
/* WARNING: Removing unreachable block (ram,0x10059fa8) */
/* WARNING: Removing unreachable block (ram,0x10059fe8) */
/* WARNING: Removing unreachable block (ram,0x1005a028) */
/* WARNING: Removing unreachable block (ram,0x1005a000) */
/* WARNING: Removing unreachable block (ram,0x1005a010) */
/* WARNING: Removing unreachable block (ram,0x1005a044) */
/* WARNING: Removing unreachable block (ram,0x1005a018) */
/* WARNING: Removing unreachable block (ram,0x1005a004) */
/* WARNING: Removing unreachable block (ram,0x1005a01c) */
/* WARNING: Removing unreachable block (ram,0x1005a00c) */
/* WARNING: Removing unreachable block (ram,0x1005a050) */
/* WARNING: Removing unreachable block (ram,0x1005a064) */
/* WARNING: Removing unreachable block (ram,0x1005a074) */

void .debug::_DrawFrame__10MultiWorldFP9OffScreensfsUcUcs5PointP4Rect(int param_1)

{
  ulonglong uVar1;
  undefined2 in_r7;
  undefined1 local_a0 [160];
  
  uVar1 = ZEXT48(&_toc);
  if (*(int *)(param_1 + 0xac) == 0) {
    _DrawFrame__9AnimWorldFP9OffScreensfsUcUcs5PointP4Rect();
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xb4),in_r7,local_a0);
    _ErrorTerminate(in_r7,uVar1 + 0x281);
  }
  return;
}


// ==== .GetBaseAddr__10MultiWorldFv @ 1005a110 ====

undefined8 .debug::_GetBaseAddr__10MultiWorldFv(int param_1)

{
  undefined8 uVar1;
  int local_20 [8];
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0xb4) == 0) {
    uVar1 = _GetBaseAddr__9OffScreenFv();
  }
  else {
    _Get__14Collection_gdcFlPl(*(int *)(param_1 + 0xb4),0,local_20);
    if (local_20[0] != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar1 = FUN_100a3200();
    }
  }
  return uVar1;
}


// ==== .NextFrameNumber__10MultiWorldFs @ 1005a1c0 ====

longlong .debug::_NextFrameNumber__10MultiWorldFs(int param_1,longlong param_2)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0xb4) == 0) {
    sVar1 = *(short *)(param_1 + 0x9c);
  }
  else {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    sVar1 = FUN_100a3200();
  }
  param_2 = param_2 + 1;
  if (sVar1 <= (short)param_2) {
    param_2 = 0;
  }
  return param_2;
}


// ==== .PreviousFrameNumber__10MultiWorldFs @ 1005a270 ====

longlong .debug::_PreviousFrameNumber__10MultiWorldFs(int param_1,longlong param_2)

{
  short sVar1;
  
  if (*(int *)(param_1 + 0xb4) == 0) {
    sVar1 = *(short *)(param_1 + 0x9c);
  }
  else {
                    /* VCALL slot 0x28: BeginRenderFrame | DrawColorTable | GetCurrentSize |
                       GetOffset | IsCamera | PossibleTarget | PrivateUpdate | UnAdvertiseService |
                       WriteDataFork */
    sVar1 = FUN_100a3200();
  }
  param_2 = param_2 + -1;
  if ((short)param_2 < 0) {
    param_2 = (longlong)(short)(sVar1 + -1);
  }
  return param_2;
}


// ==== .BindTexture__10MultiWorldFs @ 1005a320 ====

/* WARNING: Removing unreachable block (ram,0x1005a360) */

void .debug::_BindTexture__10MultiWorldFs(int param_1,undefined2 param_2)

{
  undefined1 local_10 [16];
  
  if (*(int *)(param_1 + 0xac) == 0) {
    _BindTexture__8OffWorldFs();
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xb4),param_2,local_10);
  }
  return;
}


// ==== .GetTextureCoords__10MultiWorldFsPfPfPfPf @ 1005a3c0 ====

/* WARNING: Removing unreachable block (ram,0x1005a420) */

void .debug::_GetTextureCoords__10MultiWorldFsPfPfPfPf(int param_1,undefined2 param_2)

{
  undefined1 local_20 [32];
  
  if (*(int *)(param_1 + 0xac) == 0) {
    _GetTextureCoords__8OffWorldFsPfPfPfPf();
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xb4),param_2,local_20);
  }
  return;
}


// ==== .GetFrameRect__10MultiWorldFsP4Rect @ 1005a4b0 ====

void .debug::_GetFrameRect__10MultiWorldFsP4Rect(int param_1,undefined2 param_2,undefined8 param_3)

{
  int local_20 [8];
  
  if (*(int *)(param_1 + 0xac) == 0) {
    _GetFrameRect__9OffScreenFsP4Rect();
  }
  else {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xb4),param_2,local_20);
    if (local_20[0] != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(local_20[0],0,param_3);
    }
  }
  return;
}
