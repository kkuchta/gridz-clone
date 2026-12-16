// ==== .__ct__6GroundFv @ 1007c060 ====

undefined4 * .debug::___ct__6GroundFv(undefined4 *param_1)

{
  float fVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  double dVar5;
  
  puVar3 = PTR_DAT_100ab3b8;
  ppuVar4 = &_toc;
  ___ct__10BackgroundFv();
  fVar1 = *(float *)(puVar3 + 4);
  *param_1 = ppuVar4 + 0x854;
  dVar5 = -(double)fVar1;
  *(undefined2 *)(param_1 + 1) = 0x98;
  *(undefined2 *)(param_1 + 0xae) = 0;
  uVar2 = *(undefined4 *)puVar3;
  *(undefined4 *)((int)param_1 + 0x12e) = 0;
  *(undefined1 *)((int)param_1 + 0x132) = 0;
  *(undefined1 *)((int)param_1 + 0x2be) = 0;
  param_1[0xa1] = 0;
  param_1[0xa2] = 0;
  *(undefined2 *)(param_1 + 0x3f) = 0;
  param_1[0xa3] = 0;
  param_1[0xa4] = 0;
  *(undefined1 *)((int)param_1 + 0x133) = 0;
  *(undefined1 *)((int)param_1 + 0x23a) = 0;
  *(undefined4 *)((int)param_1 + 0x27a) = 0;
  *(undefined4 *)((int)param_1 + 0x2ba) = 0;
  *(undefined1 *)((int)param_1 + 0x27e) = 0;
  param_1[0xa0] = 0;
  param_1[0x46] = 0;
  param_1[0x47] = 0;
  *(undefined2 *)(param_1 + 0x49) = 0;
  *(undefined2 *)(param_1 + 4) = 0x12;
  *(undefined2 *)((int)param_1 + 0x12) = 2;
  *(undefined1 *)((int)param_1 + 0x25) = 1;
  param_1[0x21] = uVar2;
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x2b);
  dVar5 = (double)*(float *)(puVar3 + 4);
  _SetVector(dVar5,dVar5,dVar5,param_1 + 0x2e);
  _BuildCollisionBox__5ThingFv(param_1);
  *(undefined2 *)(param_1 + 0xb0) = 0x10;
  return param_1;
}


// ==== .__dt__6GroundFv @ 1007c190 ====

undefined4 * .debug::___dt__6GroundFv(undefined4 *param_1,short param_2)

{
  undefined **ppuVar1;
  undefined **local_3c;
  
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4520;
    ppuVar1 = &_toc;
    if (DAT_100b771c != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(DAT_100b771c,1);
      DAT_100b771c = 0;
      ppuVar1 = local_3c;
    }
    if (*(int *)((int)param_1 + 0x12e) != 0) {
      if (*(char *)((int)param_1 + 0x132) != '\0') {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
        FUN_100a3200(*(int *)((int)param_1 + 0x12e),ppuVar1[-0x1ebc],0);
      }
      if (*(int *)((int)param_1 + 0x12e) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(*(int *)((int)param_1 + 0x12e),1);
      }
    }
    if (*(int *)((int)param_1 + 0x27a) != 0) {
      .glue::HUnlock();
      .glue::HPurge(*(undefined4 *)((int)param_1 + 0x27a));
      .glue::DisposeHandle(*(undefined4 *)((int)param_1 + 0x27a));
      *(undefined4 *)((int)param_1 + 0x27a) = 0;
      param_1[0x46] = 0;
    }
    if (param_1[0x46] != 0) {
      .glue::DisposePtr();
      param_1[0x46] = 0;
    }
    _DisposeMultTable__6GroundFv(param_1);
    ___dt__10BackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__6GroundFP6Camera @ 1007c310 ====

void .debug::_AddToScene__6GroundFP6Camera(int param_1,ulonglong param_2)

{
  int iVar1;
  undefined **ppuVar2;
  ulonglong uVar3;
  double dVar4;
  double dVar5;
  
  ppuVar2 = &_toc;
  dVar4 = (double)_GetRelativeRotation__6CameraFv(param_2);
  dVar5 = (double)_AddAngle(dVar4,(double)*(float *)(param_1 + 0x74));
  if ((double)*(float *)(ppuVar2[-0x1c06] + 8) == dVar4) {
    iVar1 = (0x168 - (int)dVar5) * (*(int *)(param_1 + 0x2a8) - *(int *)(param_1 + 0x2ac));
    *(short *)(param_1 + 0x124) =
         (short)((ulonglong)((longlong)iVar1 * 0xb60b60b7) >> 0x28) -
         ((short)(char)((char)(iVar1 / 0x1680000) + (char)(iVar1 >> 0x1f)) >> 0xf);
  }
  else {
    iVar1 = (0x168 - (int)dVar5) * (*(int *)(param_1 + 0x2b0) - *(int *)(param_1 + 0x2b4));
    *(short *)(param_1 + 0x124) =
         (short)((ulonglong)((longlong)iVar1 * 0xb60b60b7) >> 0x28) -
         ((short)(char)((char)(iVar1 / 0x1680000) + (char)(iVar1 >> 0x1f)) >> 0xf);
  }
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
  if (((((param_2 & 0xffffffff) != 0) && (*(int *)(param_1 + 0x118) != 0)) &&
      (uVar3 = FUN_100a3200(param_2), (uVar3 & 0xffffffff) != 0)) &&
     (uVar3 = FUN_100a3200(uVar3,*(undefined2 *)(param_1 + 0xfc)), (uVar3 & 0xffffffff) != 0)) {
    if (*(char *)(param_1 + 0x2be) == '\0') {
      _DrawGroundTiles__9OffScreenFP5RwV3dfP7TileMapP9OffScreensPUl(dVar5,uVar3,param_1 + 100);
    }
    else {
      _DrawGroundTilesPD__9OffScreenFP5RwV3dfP7TileMapP9OffScreensPUl(dVar5,uVar3,param_1 + 100);
    }
  }
  return;
}


// ==== .InitFromFile__6GroundFPcP5MakerP10SpriteGame @ 1007c4f0 ====

void .debug::_InitFromFile__6GroundFPcP5MakerP10SpriteGame
               (int param_1,char *param_2,undefined4 param_3,undefined4 param_4)

{
  undefined8 uVar1;
  
  if (DAT_100b76b8 != 0) {
    uVar1 = _GetTilePixelDoublingMode__8GDCPrefsFv();
    _SetPixelDoublingMode__6GroundFUc(param_1,uVar1);
  }
  *(undefined4 *)(param_1 + 0x126) = param_3;
  *(undefined4 *)(param_1 + 0x12a) = param_4;
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(param_1);
  if ((param_2 != (char *)0x0) && (*param_2 != '\0')) {
    FUN_100a0700(param_1 + 0x133,param_2);
    _LoadMap__6GroundFPc(param_1,param_1 + 0x133);
  }
  return;
}


// ==== .FindSurfaceHeight__6GroundFP5RwV3d @ 1007c600 ====

double .debug::_FindSurfaceHeight__6GroundFP5RwV3d(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  short sVar2;
  ushort uVar3;
  double dVar4;
  ushort local_30;
  ushort local_2e [23];
  
  puVar1 = PTR_DAT_100ab3b8;
  dVar4 = (double)*(float *)(PTR_DAT_100ab3b8 + 8);
  if (*(int *)(param_1 + 0x118) != 0) {
    _World2Tile(param_2,&local_30,local_2e);
    sVar2 = (short)(1 << ((int)*(short *)(*(int *)(param_1 + 0x118) + 2) & 0x3fU));
    uVar3 = sVar2 - 1;
    if ((*(byte *)(*(int *)(param_1 + 0x118) +
                   ((int)(short)(local_30 & uVar3) + (int)(short)(local_2e[0] & uVar3) * (int)sVar2)
                   * 8 + 10) & 4) != 0) {
      dVar4 = (double)*(float *)(puVar1 + 0x14);
    }
  }
  return dVar4;
}


// ==== .TestPatternTable__6GroundFv @ 1007c700 ====

void .debug::_TestPatternTable__6GroundFv(int param_1)

{
  float fVar1;
  double *pdVar2;
  int iVar3;
  undefined *puVar4;
  undefined2 *puVar9;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined2 uVar14;
  int iVar10;
  int iVar11;
  int iVar12;
  undefined4 uVar13;
  short sVar15;
  short sVar16;
  double dVar17;
  int local_6c;
  
  puVar4 = PTR_DAT_100ab3b8;
  puVar9 = (undefined2 *).glue::NewPtr(0x20006);
  *(undefined2 **)(param_1 + 0x118) = puVar9;
  if (puVar9 != (undefined2 *)0x0) {
    pdVar2 = *(double **)(local_6c + -0x7020);
    *puVar9 = 6;
    dVar17 = *pdVar2;
    fVar1 = *(float *)(puVar4 + 0x1c);
    *(undefined2 *)(*(int *)(param_1 + 0x118) + 2) = 7;
    _SetWorldPerTile((double)(*(float *)(puVar4 + 0x18) *
                             (float)((double)CONCAT44(0x43300000,
                                                      1 << ((int)**(short **)(param_1 + 0x118) &
                                                           0x3fU) ^ 0x80000000) - dVar17) * fVar1));
    uVar5 = _GetAnimWorld__9AnimWorldFPc(s_WoodEdgeTileH_PICR_100b46ab);
    uVar6 = _GetAnimWorld__9AnimWorldFPc(s_WoodEdgeTileV_PICR_100b46be);
    uVar7 = _GetAnimWorld__9AnimWorldFPc(s_WoodTile_PICR_100b46d1);
    uVar8 = _GetAnimWorld__9AnimWorldFPc(s_WoodCornerTile_PICR_100b46df);
    if (((((uVar5 & 0xffffffff) == 0) && ((uVar6 & 0xffffffff) == 0)) && ((uVar7 & 0xffffffff) == 0)
        ) && ((uVar8 & 0xffffffff) == 0)) {
      _ErrorTerminate(0xffffffffffffffff,&DAT_100b46f3);
    }
    uVar14 = _GetRowBytes__9OffScreenFv(uVar7);
    _SetTileRowBytes__6GroundFUls
              (param_1,uVar14,(short)(1 << ((int)**(short **)(param_1 + 0x118) & 0x3fU)));
    iVar10 = 0;
    for (sVar16 = 0; sVar16 < 0x4000; sVar16 = sVar16 + 1) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar7);
      iVar11 = iVar10 + 10;
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
      iVar12 = iVar10 + 0xb;
      iVar3 = iVar10 + 0xc;
      iVar10 = iVar10 + 8;
      *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar11) = 0;
      *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar12) = 0;
      *(undefined2 *)(*(int *)(param_1 + 0x118) + iVar3) = 0xffff;
    }
    for (sVar16 = 0; sVar16 < 0x80; sVar16 = sVar16 + 1) {
      iVar10 = (int)sVar16 << 3;
      for (sVar15 = 0; sVar15 < 0x80; sVar15 = sVar15 + 1) {
        if (((sVar16 < 1) || (0x7f < sVar16)) || ((sVar15 < 1 || (0x7f < sVar15)))) {
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 4;
        }
        else if ((sVar16 == 1) && (sVar15 == 1)) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar8);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
        }
        else if ((sVar16 == 1) && (sVar15 == 0x7f)) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar8);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 2;
        }
        else if ((sVar16 == 0x7f) && (sVar15 == 1)) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar8);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 1;
        }
        else if ((sVar16 == 0x7f) && (sVar15 == 0x7f)) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar8);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 1;
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 2;
        }
        else if (sVar16 == 1) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar5);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
        }
        else if (sVar16 == 0x7f) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar5);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 1;
        }
        else if (sVar15 == 1) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar6);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
        }
        else if (sVar15 == 0x7f) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
          uVar13 = FUN_100a3200(uVar6);
          *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
          *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar10 + 10) = 2;
        }
        iVar10 = iVar10 + 0x400;
      }
    }
    uVar5 = _GetAnimWorld__9AnimWorldFPc(s_Tile_Art_MissingTrackTile_PICR_100b46f4 + 0x11);
    uVar6 = _GetAnimWorld__9AnimWorldFPc(s_TrackEdgeTileH_PICR_100b4714);
    iVar10 = _GetAnimWorld__9AnimWorldFPc(s_TrackEdgeTileV_PICR_100b4728);
    uVar7 = _GetAnimWorld__9AnimWorldFPc(s_TrackTile1_PICR_100b473c);
    iVar11 = _GetAnimWorld__9AnimWorldFPc(s_TrackTile2_PICR_100b474c);
    uVar8 = _GetAnimWorld__9AnimWorldFPc(s_TrackTile3_PICR_100b475c);
    iVar12 = _GetAnimWorld__9AnimWorldFPc(s_TrackTile4_PICR_100b476c);
    if ((((((uVar5 & 0xffffffff) == 0) || ((uVar6 & 0xffffffff) == 0)) || (iVar10 == 0)) ||
        (((uVar7 & 0xffffffff) == 0 || (iVar11 == 0)))) ||
       (((uVar8 & 0xffffffff) == 0 || (iVar12 == 0)))) {
      _ErrorTerminate(0xffffffffffffffff,&DAT_100b477c);
    }
    iVar10 = 0x1430;
    for (sVar16 = 5; sVar16 < 0x11; sVar16 = sVar16 + 1) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar6);
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar5);
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 0xe) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar6);
      iVar11 = iVar10 + 0x1a;
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 0x16) = uVar13;
      iVar10 = iVar10 + 0x400;
      *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar11) = 1;
    }
    *(undefined1 *)(*(int *)(param_1 + 0x118) + 0x443a) = 1;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar7);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x4436) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar5);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x443e) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar5);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x4446) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar8);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x444e) = uVar13;
    *(undefined1 *)(*(int *)(param_1 + 0x118) + 0x4452) = 2;
    *(undefined1 *)(*(int *)(param_1 + 0x118) + 0x483a) = 1;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar8);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x4836) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar5);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x483e) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar5);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x4846) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar13 = FUN_100a3200(uVar7);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + 0x484e) = uVar13;
    iVar10 = 0x4c38;
    *(undefined1 *)(*(int *)(param_1 + 0x118) + 0x4852) = 2;
    for (sVar16 = 0x13; sVar16 < 0x3d; sVar16 = sVar16 + 1) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar6);
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 6) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar5);
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 0xe) = uVar13;
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar13 = FUN_100a3200(uVar6);
      iVar11 = iVar10 + 0x1a;
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar10 + 0x16) = uVar13;
      iVar10 = iVar10 + 0x400;
      *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar11) = 1;
    }
  }
  return;
}


// ==== .Project__6GroundFP6Camera @ 1007ce60 ====

void .debug::_Project__6GroundFP6Camera(void)

{
  return;
}


// ==== .LoadMap__6GroundFv @ 1007ce90 ====

void .debug::_LoadMap__6GroundFv(int param_1)

{
  char cVar3;
  int iVar1;
  short sVar2;
  
  cVar3 = _ReadTilesFromQuilt__6GroundFv();
  if (cVar3 == '\0') {
    iVar1 = .glue::Get1Resource(0x53545223,1000);
    if (iVar1 == 0) {
      _ReadTilesFromPICTs__6GroundFv(param_1);
    }
    else {
      _ReadTilesFromSTR__6GroundFv(param_1);
    }
  }
                    /* VCALL slot 0x8c: ApplyDamage | DoHitPost | FindClearForwardDirection |
                       GetShooter | ReadMap | SetForeColor | SetupISpNeeds */
  sVar2 = FUN_100a3200(param_1);
  if (sVar2 != 0) {
                    /* VCALL slot 0x90: ExplodePiece | FindClearBackwardDirection | GetMousePosition
                       | GetShooterID | InitDefaultMap | SetTextTraits */
    FUN_100a3200(param_1);
    FUN_100a3200(param_1,1 << ((int)*(short *)(*(int *)(param_1 + 0x118) + 2) & 0x3fU));
    *(undefined1 *)(param_1 + 0x27e) = 1;
  }
                    /* VCALL slot 0x94: FixTileTypes | StringWidth | TestGrid */
  FUN_100a3200(param_1);
  return;
}


// ==== .LoadMap__6GroundFPc @ 1007cfa0 ====

void .debug::_LoadMap__6GroundFPc(undefined8 param_1,undefined8 param_2)

{
  undefined8 uVar1;
  
  uVar1 = _OpenResourceFile__9OffScreenFPc(param_2);
  if ((short)uVar1 != -1) {
                    /* VCALL slot 0x88: CheckISpStates | CheckTileObstacles | DrawInsideNumbers |
                       InitMissile | LoadMap | SetBackColor | SetFadeIn | SetFrameBG | zInitFromFile
                       | zProject */
    FUN_100a3200(param_1);
    .glue::CloseResFile(uVar1);
  }
  return;
}


// ==== .ReadTilesFromSTR__6GroundFv @ 1007d040 ====

void .debug::_ReadTilesFromSTR__6GroundFv(int param_1)

{
  ulonglong uVar1;
  longlong lVar2;
  longlong lVar3;
  char local_110 [272];
  
  *(undefined1 *)(param_1 + 0x132) = 0;
  uVar1 = FUN_1009c350(0x1c);
  if (uVar1 != 0) {
    ___ct__14Collection_gdcFv();
  }
  *(int *)(param_1 + 0x12e) = (int)uVar1;
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1,0x19);
    lVar3 = 1;
    .glue::GetIndString(local_110,1000,1);
    while (local_110[0] != '\0') {
      _p2cstr(local_110);
      lVar2 = _GetMultiWorld__10MultiWorldFPc(local_110);
      if (lVar2 != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200();
      }
      lVar3 = lVar3 + 1;
      .glue::GetIndString(local_110,1000,lVar3);
    }
  }
  return;
}


// ==== .ReadMap__6GroundFv @ 1007d160 ====

undefined8 .debug::_ReadMap__6GroundFv(int param_1)

{
  short *psVar1;
  undefined *puVar2;
  int iVar3;
  undefined2 uVar5;
  undefined4 uVar4;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  double dVar9;
  int local_5c;
  undefined4 local_30 [12];
  
  puVar2 = PTR_DAT_100ab3b8;
  uVar8 = 0;
  iVar3 = .glue::GetResource(0x74696c6d,1000);
  *(int *)(param_1 + 0x27a) = iVar3;
  if (iVar3 == 0) {
    uVar8 = 0xffffffffffffffff;
  }
  else {
    .glue::DetachResource();
    .glue::MoveHHi(*(undefined4 *)(param_1 + 0x27a));
    .glue::HLock(*(undefined4 *)(param_1 + 0x27a));
    .glue::HNoPurge(*(undefined4 *)(param_1 + 0x27a));
    psVar1 = (short *)**(undefined4 **)(param_1 + 0x27a);
    dVar9 = **(double **)(local_5c + -0x7020);
    *(short **)(param_1 + 0x118) = psVar1;
    _SetWorldPerTile((double)(*(float *)(puVar2 + 0x18) *
                             (float)((double)CONCAT44(0x43300000,
                                                      1 << ((int)*psVar1 & 0x3fU) ^ 0x80000000) -
                                    dVar9) * *(float *)(puVar2 + 0x1c)));
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),0,local_30);
    uVar5 = _GetRowBytes__9OffScreenFv(local_30[0]);
    _SetTileRowBytes__6GroundFUls
              (param_1,uVar5,(short)(1 << ((int)**(short **)(param_1 + 0x118) & 0x3fU)));
    FUN_100a3200(param_1,1 << ((int)*(short *)(*(int *)(param_1 + 0x118) + 2) & 0x3fU));
    iVar3 = *(int *)(param_1 + 0x280);
    iVar7 = 0;
    for (iVar6 = 0; iVar6 < iVar3 * iVar3; iVar6 = iVar6 + 1) {
      uVar4 = *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar7 + 6);
      uVar8 = _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),uVar4,local_30);
      if ((short)uVar8 != 0) {
        _ErrorTerminate(uVar4,&DAT_100b47bd);
      }
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar4 = FUN_100a3200();
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar7 + 6) = uVar4;
      iVar7 = iVar7 + 8;
    }
  }
  return uVar8;
}


// ==== .InitDefaultMap__6GroundFv @ 1007d350 ====

void .debug::_InitDefaultMap__6GroundFv(void)

{
  _TestPatternTable__6GroundFv();
  return;
}


// ==== .ReadTilesFromPICTs__6GroundFv @ 1007d3a0 ====

void .debug::_ReadTilesFromPICTs__6GroundFv(int param_1)

{
  short sVar1;
  bool bVar2;
  ulonglong uVar3;
  short sVar7;
  int *piVar5;
  uint uVar6;
  undefined8 uVar4;
  short sVar8;
  undefined8 unaff_r27;
  uint local_26c;
  undefined1 local_240 [8];
  char local_238 [256];
  undefined1 auStack_138 [312];
  
  bVar2 = false;
  FUN_100a0700(auStack_138,param_1 + 0x133);
  _c2pstr(auStack_138);
  *(undefined1 *)(param_1 + 0x132) = 1;
  _SavePort__9OffScreenFv();
  uVar3 = FUN_1009c350(0x1c);
  if (uVar3 != 0) {
    ___ct__14Collection_gdcFv();
  }
  *(int *)(param_1 + 0x12e) = (int)uVar3;
  if ((uVar3 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar3,0x19);
    sVar7 = .glue::Count1Resources(0x50494354);
    if (sVar7 == 0) {
      .glue::GetIndString(local_238,999,1);
      uVar3 = (ulonglong)local_26c;
      if (local_238[0] != '\0') {
        _p2cstr(local_238);
        unaff_r27 = _OpenResourceFile__9OffScreenFPc(local_238);
        if ((short)unaff_r27 == -1) {
          _ErrorTerminate(0xffffffffffffffff,uVar3 + 0x241e);
        }
        sVar7 = .glue::Count1Resources(0x50494354);
        bVar2 = true;
      }
    }
    if (0 < sVar7) {
      for (sVar8 = 0; sVar8 < sVar7; sVar8 = sVar8 + 1) {
        piVar5 = (int *).glue::GetResource(0x50494354,(short)((longlong)sVar8 + 1000));
        if (piVar5 != (int *)0x0) {
          sVar1 = *(short *)(*piVar5 + 6);
          if (DAT_100b7c60 != 0) {
            _AddPatch__5QuiltFUlUlPUcPvUl(DAT_100b7c60,0x52454354,1000,auStack_138,local_240,8);
          }
          uVar3 = FUN_1009c350(0x96);
          if (uVar3 != 0) {
            ___ct__8OffWorldFv();
          }
          if ((uVar3 & 0xffffffff) != 0) {
            _IOffScreen__9OffScreenFP4Rect(uVar3,local_240);
            _Use__9OffScreenFv(uVar3);
            .glue::DrawPicture(piVar5,local_240);
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
            FUN_100a3200();
          }
          if (DAT_100b7c60 != 0) {
            uVar6 = _GetRowBytes__9OffScreenFv(uVar3);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
            uVar4 = FUN_100a3200(uVar3);
            _AddPatch__5QuiltFUlUlPUcPvUl
                      (DAT_100b7c60,0x54494c45,(longlong)sVar8 + 1000,auStack_138,uVar4,
                       (longlong)(int)sVar1 * (longlong)(int)(uVar6 & 0xffff));
          }
          .glue::HPurge(piVar5);
          .glue::HUnlock(piVar5);
          .glue::ReleaseResource(piVar5);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x12e),uVar3);
        }
      }
    }
    if (bVar2) {
      .glue::CloseResFile(unaff_r27);
    }
  }
  _RestorePort__9OffScreenFv();
  return;
}


// ==== .FixTileTypes__6GroundFv @ 1007d6c0 ====

void .debug::_FixTileTypes__6GroundFv(void)

{
  return;
}


// ==== .FixPickupTypes__6GroundFfffUc @ 1007d6f0 ====

void .debug::_FixPickupTypes__6GroundFfffUc(void)

{
  return;
}


// ==== .SetTexture__6GroundFP9OffScreen @ 1007d730 ====

void .debug::_SetTexture__6GroundFP9OffScreen(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar1 = FUN_100a3200(param_2);
  *(undefined4 *)(*(int *)(param_1 + 0x118) + *(int *)(param_1 + 0x28c) * 8 + 6) = uVar1;
  *(undefined1 *)(param_1 + 0x27e) = 1;
  return;
}


// ==== .SetTextures__6GroundFP9OffScreen @ 1007d7c0 ====

void .debug::_SetTextures__6GroundFP9OffScreen(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  for (iVar2 = 0; iVar2 < *(int *)(param_1 + 0x280) * *(int *)(param_1 + 0x280); iVar2 = iVar2 + 1)
  {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar1 = FUN_100a3200(param_2);
    *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar3 + 6) = uVar1;
    iVar3 = iVar3 + 8;
  }
  return;
}


// ==== .SetTexture__6GroundFs @ 1007d880 ====

void .debug::_SetTexture__6GroundFs(int param_1,undefined2 param_2)

{
  ulonglong uVar1;
  short sVar2;
  undefined4 local_20 [8];
  
  uVar1 = ZEXT48(&_toc);
  sVar2 = _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),param_2,local_20);
  if (sVar2 != 0) {
    _ErrorTerminate(sVar2,uVar1 + 0x23ed);
  }
                    /* VCALL slot 0x9c: SetTexture | TestHorizon | UpdatePalette */
  FUN_100a3200(param_1,local_20[0]);
  return;
}


// ==== .SetTextures__6GroundFs @ 1007d920 ====

void .debug::_SetTextures__6GroundFs(int param_1,undefined2 param_2)

{
  ulonglong uVar1;
  short sVar2;
  undefined4 local_20 [8];
  
  uVar1 = ZEXT48(&_toc);
  sVar2 = _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),param_2,local_20);
  if (sVar2 != 0) {
    _ErrorTerminate(sVar2,uVar1 + 0x23ed);
  }
  _SetTextures__6GroundFP9OffScreen(param_1,local_20[0]);
  return;
}


// ==== .SetMapSize__6GroundFl @ 1007d9b0 ====

void .debug::_SetMapSize__6GroundFl(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  longlong lVar2;
  undefined1 auStack_30 [12];
  float local_24 [2];
  float local_1c;
  
  puVar1 = PTR_DAT_100ab3b8;
  *(int *)(param_1 + 0x280) = (int)param_2;
  _SetWorldLimits(param_2);
  if (DAT_100b771c == 0) {
    lVar2 = FUN_1009c350(0x22);
    if (lVar2 != 0) {
      ___ct__4AreaFv();
    }
    DAT_100b771c = (int)lVar2;
  }
  if (DAT_100b771c != 0) {
    _GetWorldLimits(auStack_30,local_24);
    _MakeAreas__4AreaFffffs
              ((double)*(float *)(puVar1 + 8),(double)local_24[0],(double)*(float *)(puVar1 + 8),
               (double)local_1c,DAT_100b771c);
  }
  return;
}


// ==== .SetTileRowBytes__6GroundFUls @ 1007daa0 ====

void .debug::_SetTileRowBytes__6GroundFUls(int param_1,int param_2,short param_3)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  ulonglong uVar6;
  
  if (*(int *)(param_1 + 0x118) != 0) {
    _DisposeMultTable__6GroundFv();
    *(short *)(*(int *)(param_1 + 0x118) + 4) = (short)param_2;
    puVar1 = (undefined4 *).glue::NewPtrClear(((longlong)param_3 & 0x3fffffffU) << 2);
    *(undefined4 **)(param_1 + 0x2ba) = puVar1;
    if (puVar1 != (undefined4 *)0x0) {
      *puVar1 = 0;
      iVar3 = 1;
      if (1 < param_3) {
        if (8 < param_3 + -1) {
          uVar6 = ((longlong)param_3 - 2U & 0xffffffff) >> 3;
          iVar2 = 4;
          if (1 < param_3 + -8) {
            do {
              iVar3 = iVar3 + 8;
              piVar4 = (int *)(*(int *)(param_1 + 0x2ba) + iVar2);
              *piVar4 = param_2 + piVar4[-1];
              piVar4 = (int *)(*(int *)(param_1 + 0x2ba) + iVar2);
              piVar4[1] = param_2 + *piVar4;
              iVar5 = *(int *)(param_1 + 0x2ba) + iVar2;
              *(int *)(iVar5 + 8) = param_2 + *(int *)(iVar5 + 4);
              iVar5 = *(int *)(param_1 + 0x2ba) + iVar2;
              *(int *)(iVar5 + 0xc) = param_2 + *(int *)(iVar5 + 8);
              iVar5 = *(int *)(param_1 + 0x2ba) + iVar2;
              *(int *)(iVar5 + 0x10) = param_2 + *(int *)(iVar5 + 0xc);
              iVar5 = *(int *)(param_1 + 0x2ba) + iVar2;
              *(int *)(iVar5 + 0x14) = param_2 + *(int *)(iVar5 + 0x10);
              iVar5 = *(int *)(param_1 + 0x2ba) + iVar2;
              *(int *)(iVar5 + 0x18) = param_2 + *(int *)(iVar5 + 0x14);
              iVar5 = *(int *)(param_1 + 0x2ba) + iVar2;
              iVar2 = iVar2 + 0x20;
              *(int *)(iVar5 + 0x1c) = param_2 + *(int *)(iVar5 + 0x18);
              uVar6 = uVar6 - 1;
            } while (uVar6 != 0);
          }
        }
        iVar2 = param_3 - iVar3;
        iVar5 = iVar3 << 2;
        if (iVar3 < param_3) {
          do {
            piVar4 = (int *)(*(int *)(param_1 + 0x2ba) + iVar5);
            iVar5 = iVar5 + 4;
            *piVar4 = param_2 + piVar4[-1];
            iVar2 = iVar2 + -1;
          } while (iVar2 != 0);
        }
      }
    }
  }
  return;
}


// ==== .DisposeMultTable__6GroundFv @ 1007dc70 ====

void .debug::_DisposeMultTable__6GroundFv(int param_1)

{
  if (*(int *)(param_1 + 0x2ba) != 0) {
    .glue::DisposePtr();
    *(undefined4 *)(param_1 + 0x2ba) = 0;
  }
  return;
}


// ==== .GetMapSize__6GroundFv @ 1007dcf0 ====

undefined4 .debug::_GetMapSize__6GroundFv(int param_1)

{
  return *(undefined4 *)(param_1 + 0x280);
}


// ==== .SetPixelDoublingMode__6GroundFUc @ 1007dd20 ====

void .debug::_SetPixelDoublingMode__6GroundFUc(int param_1,undefined1 param_2)

{
  *(undefined1 *)(param_1 + 0x2be) = param_2;
  return;
}


// ==== .DrawDebugInfo__6GroundFP6Window @ 1007dd60 ====

void .debug::_DrawDebugInfo__6GroundFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Tile_MapHorizon_Info__100b480c + 8);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x74) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b4822,s_Y_Rotation_100b482e,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x74) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  FUN_100a05e0(auStack_110,s__s____d_100b4839,s_Scroll_Index_100b4841,
               *(undefined2 *)(param_1 + 0x124));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0xc),param_2);
  }
  return;
}


// ==== .SelectCell__6GroundFll @ 1007de60 ====

void .debug::_SelectCell__6GroundFll(int param_1,uint param_2,uint param_3)

{
  uint unaff_1000002c;
  uint uVar1;
  
  uVar1 = (uint)(short)((short)(1 << ((int)*(short *)(*(int *)(param_1 + 0x118) + 2) & 0x3fU)) + -1)
  ;
  *(uint *)(param_1 + 0x284) = param_2 & uVar1;
  *(uint *)(param_1 + 0x288) = param_3 & uVar1;
  *(uint *)(param_1 + 0x28c) =
       (param_2 & uVar1) + (unaff_1000002c & uVar1) * *(int *)(param_1 + 0x280);
  return;
}


// ==== .SetBackground__6GroundFPc @ 1007ded0 ====

void .debug::_SetBackground__6GroundFPc(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  
  uVar1 = _GetAnimWorld__9AnimWorldFPc(param_2);
  *(undefined4 *)(param_1 + 0x11c) = uVar1;
  return;
}


// ==== .ReadTilesFromQuilt__6GroundFv @ 1007df40 ====

undefined8 .debug::_ReadTilesFromQuilt__6GroundFv(int param_1)

{
  short sVar1;
  int iVar4;
  ulonglong uVar2;
  ulonglong uVar3;
  uint uVar5;
  undefined8 uVar6;
  short sVar7;
  undefined1 auStack_120 [288];
  
  uVar6 = 0;
  if (DAT_100b7c60 != 0) {
    FUN_100a0700(auStack_120,param_1 + 0x133);
    _c2pstr(auStack_120);
    iVar4 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x52454354,1000,auStack_120,0,0);
    if (iVar4 != 0) {
      uVar2 = FUN_1009c350(0x1c);
      if (uVar2 != 0) {
        ___ct__14Collection_gdcFv();
      }
      *(int *)(param_1 + 0x12e) = (int)uVar2;
      if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
        FUN_100a3200(uVar2,0x19);
        sVar7 = 1000;
        uVar2 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x54494c45,1000,auStack_120,0,0);
        while ((uVar2 & 0xffffffff) != 0) {
          uVar3 = FUN_1009c350(0x96);
          if (uVar3 != 0) {
            ___ct__8OffWorldFv();
          }
          if ((uVar3 & 0xffffffff) != 0) {
            _IOffScreen__9OffScreenFP4Rect(uVar3,iVar4);
            uVar5 = _GetRowBytes__9OffScreenFv(uVar3);
            sVar1 = *(short *)(iVar4 + 4);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
            uVar6 = FUN_100a3200(uVar3);
            FUN_1009d960(uVar6,uVar2,(longlong)(int)sVar1 * (longlong)(int)(uVar5 & 0xffff));
          }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
          FUN_100a3200(*(undefined4 *)(param_1 + 0x12e),uVar3);
          _ReleasePatch__5QuiltFPv(DAT_100b7c60,uVar2);
          sVar7 = sVar7 + 1;
          uVar2 = _GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x54494c45,sVar7,auStack_120,0,0);
        }
        uVar6 = 1;
      }
      _ReleasePatch__5QuiltFPv(DAT_100b7c60,iVar4);
    }
  }
  return uVar6;
}


// ==== .IsTileOnMap__6GroundFss @ 1007e150 ====

undefined8 .debug::_IsTileOnMap__6GroundFss(int param_1,short param_2,short param_3)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (-1 < param_2) {
    if ((((int)param_2 < *(int *)(param_1 + 0x280)) && (-1 < param_3)) &&
       ((int)param_3 < *(int *)(param_1 + 0x280))) {
      uVar1 = 1;
    }
  }
  return uVar1;
}


// ==== .GetTileTypeFromPosition__6GroundFll @ 1007e1c0 ====

undefined1 .debug::_GetTileTypeFromPosition__6GroundFll(int param_1,int param_2,int param_3)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = _IsTileOnMap__6GroundFss(param_1,(short)param_2,(short)param_3);
  if (cVar1 == '\0') {
    uVar2 = 10;
  }
  else {
    uVar2 = *(undefined1 *)
             (*(int *)(param_1 + 0x118) +
              (param_2 + (param_3 << ((int)*(short *)(*(int *)(param_1 + 0x118) + 2) & 0x3fU))) * 8
             + 0xb);
  }
  return uVar2;
}
