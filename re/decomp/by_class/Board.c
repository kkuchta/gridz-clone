// ==== .__ct__5BoardFv @ 1007e280 ====

undefined4 * .debug::___ct__5BoardFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  undefined4 *puVar2;
  short sVar3;
  
  ppuVar1 = &_toc;
  ___ct__6GroundFv();
  *param_1 = ppuVar1 + 0x920;
  *(undefined2 *)(param_1 + 1) = 0x99;
  *(undefined4 *)((int)param_1 + 0x2ca) = 0;
  *(undefined4 *)((int)param_1 + 0x2c6) = 0;
  param_1[0xb4] = 0;
  *(undefined4 *)((int)param_1 + 0x2c2) = 0;
  param_1[0xb5] = 0;
  puVar2 = param_1;
  for (sVar3 = 0; sVar3 < 6; sVar3 = sVar3 + 5) {
    puVar2[0xb6] = 0;
    puVar2[0xb7] = 0;
    puVar2[0xb8] = 0;
    puVar2[0xb9] = 0;
    puVar2[0xba] = 0;
    puVar2 = puVar2 + 5;
  }
  param_1[sVar3 + 0xb6] = 0;
  puVar2 = param_1;
  for (sVar3 = 0; sVar3 < 10; sVar3 = sVar3 + 5) {
    *(undefined2 *)(puVar2 + 0xc1) = 0xffff;
    *(undefined2 *)(puVar2 + 0xc6) = 0xffff;
    *(undefined2 *)((int)puVar2 + 0x306) = 0xffff;
    *(undefined2 *)((int)puVar2 + 0x31a) = 0xffff;
    *(undefined2 *)(puVar2 + 0xc2) = 0xffff;
    *(undefined2 *)(puVar2 + 199) = 0xffff;
    *(undefined2 *)((int)puVar2 + 0x30a) = 0xffff;
    *(undefined2 *)((int)puVar2 + 0x31e) = 0xffff;
    *(undefined2 *)(puVar2 + 0xc3) = 0xffff;
    *(undefined2 *)(puVar2 + 200) = 0xffff;
    puVar2 = (undefined4 *)((int)puVar2 + 10);
  }
  *(undefined1 *)(param_1 + 0xd1) = 0;
  *(undefined2 *)((int)param_1 + 0x2ce) = 0x10;
  ppuVar1[0x19bb] = (undefined *)param_1;
  return param_1;
}


// ==== .__dt__5BoardFv @ 1007e3b0 ====

undefined4 * .debug::___dt__5BoardFv(undefined4 *param_1,short param_2)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4850;
    _DisposePieces__5BoardFv();
    _DisposeBoardValue__5BoardFv(param_1);
    ppuVar1[0x19bb] = (undefined *)0x0;
    ___dt__6GroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .InitFromFile__5BoardFPcP5MakerP10SpriteGame @ 1007e460 ====

void .debug::_InitFromFile__5BoardFPcP5MakerP10SpriteGame
               (int param_1,undefined8 param_2,undefined4 param_3,undefined4 param_4)

{
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200();
  *(undefined4 *)(param_1 + 0x126) = param_3;
  *(undefined4 *)(param_1 + 0x12a) = param_4;
  FUN_100a0700(param_1 + 0x133,param_2);
  _LoadMap__6GroundFPc(param_1,param_2);
  _CopyTexturesToPieces__5BoardFv(param_1);
  return;
}


// ==== .AddToScene__5BoardFP6Camera @ 1007e530 ====

void .debug::_AddToScene__5BoardFP6Camera(int param_1,longlong param_2)

{
  undefined4 uVar1;
  undefined4 uVar5;
  longlong lVar2;
  longlong lVar3;
  short *psVar6;
  short sVar7;
  undefined8 uVar4;
  short sVar8;
  short sVar10;
  int iVar9;
  short *psVar11;
  short local_70;
  short local_6e;
  undefined1 local_6c [4];
  undefined4 local_68 [2];
  undefined4 local_60;
  undefined4 local_5c;
  float local_58;
  undefined4 local_54;
  short local_50 [40];
  
  if (((param_2 != 0) && (*(int *)(param_1 + 0x118) != 0)) && (*(int *)(param_1 + 0x2ba) != 0)) {
    _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),6,local_6c);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    uVar5 = FUN_100a3200();
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
    lVar2 = FUN_100a3200(param_2);
    if (lVar2 != 0) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
      lVar3 = FUN_100a3200(lVar2,*(undefined2 *)(param_1 + 0xfc));
      if (lVar3 != 0) {
        _GetPosition__5ThingFP5RwV3d(param_2,local_68);
        _GetRotation__5ThingFP5RwV3d(param_2,&local_5c);
        uVar1 = *(undefined4 *)(param_1 + 0x68);
        _World2Tile(param_1 + 0x32c,&local_6e,&local_70);
        psVar11 = local_50;
        local_70 = local_70 + -4;
        psVar6 = psVar11;
        for (sVar8 = 0; sVar8 < 9; sVar8 = sVar8 + 1) {
          iVar9 = *(int *)(param_1 + 0x280);
          if (iVar9 <= local_70) break;
          if (-1 < local_70) {
            sVar10 = local_6e - *psVar6;
            sVar7 = sVar10 + psVar6[1];
            if (iVar9 <= sVar7) {
              sVar7 = (short)iVar9 + -1;
            }
            if (sVar10 < 0) {
              sVar10 = 0;
            }
            for (; sVar10 <= sVar7; sVar10 = sVar10 + 1) {
              *(undefined4 *)
               (*(int *)(param_1 + 0x118) +
               ((int)sVar10 + (int)local_70 * *(int *)(param_1 + 0x280)) * 8 + 6) = uVar5;
            }
          }
          psVar6 = psVar6 + 2;
          local_70 = local_70 + 1;
        }
        *(undefined4 *)(param_1 + 0x32c) = local_68[0];
        *(undefined4 *)(param_1 + 0x330) = uVar1;
        *(undefined4 *)(param_1 + 0x334) = local_60;
        *(undefined4 *)(param_1 + 0x338) = local_5c;
        *(float *)(param_1 + 0x33c) = local_58;
        *(undefined4 *)(param_1 + 0x340) = local_54;
        _World2Tile(local_68,&local_6e,&local_70);
        local_70 = local_70 + -4;
        for (sVar8 = 0; sVar8 < 9; sVar8 = sVar8 + 1) {
          iVar9 = *(int *)(param_1 + 0x280);
          if (iVar9 <= local_70) break;
          if (-1 < local_70) {
            sVar7 = local_6e - *psVar11;
            sVar10 = sVar7 + psVar11[1];
            if (iVar9 <= sVar10) {
              sVar10 = (short)iVar9 + -1;
            }
            if (sVar7 < 0) {
              sVar7 = 0;
            }
            iVar9 = (int)sVar7 << 1;
            for (; sVar7 <= sVar10; sVar7 = sVar7 + 1) {
              *(undefined4 *)
               (*(int *)(param_1 + 0x118) +
               ((int)sVar7 + (int)local_70 * *(int *)(param_1 + 0x280)) * 8 + 6) =
                   *(undefined4 *)
                    (*(int *)(param_1 + 0x2c2) +
                    ((int)local_70 * *(int *)(param_1 + 0x2c6) * 2 +
                    *(int *)(param_1 + 0x2c6) + iVar9) * 0x14 + 0x18);
              iVar9 = iVar9 + 2;
            }
          }
          psVar11 = psVar11 + 2;
          local_70 = local_70 + 1;
        }
        uVar4 = _GetGrafPort__9OffScreenFv(lVar3);
        _DrawBoardTilesC((double)local_58,uVar4,local_68);
      }
      _DrawMap__5BoardFP9HalfScene(param_1,lVar2);
    }
  }
  return;
}


// ==== .InitDefaultMap__5BoardFv @ 1007e8d0 ====

void .debug::_InitDefaultMap__5BoardFv(int param_1)

{
  _InitNewBoard__5BoardFP5MakerP10SpriteGame
            (param_1,*(undefined4 *)(param_1 + 0x126),*(undefined4 *)(param_1 + 0x12a));
  return;
}


// ==== .SetMapSize__5BoardFl @ 1007e930 ====

void .debug::_SetMapSize__5BoardFl(undefined8 param_1)

{
  _SetMapSize__6GroundFl();
  _CreatePieces__5BoardFv(param_1);
  return;
}


// ==== .DisposePieces__5BoardFv @ 1007e9a0 ====

void .debug::_DisposePieces__5BoardFv(int param_1)

{
  if (*(int *)(param_1 + 0x2c2) != 0) {
    .glue::DisposePtr();
    *(undefined4 *)(param_1 + 0x2c2) = 0;
  }
  return;
}


// ==== .CreatePieces__5BoardFv @ 1007ea10 ====

void .debug::_CreatePieces__5BoardFv(int param_1)

{
  int iVar1;
  undefined2 uVar2;
  uint local_3c;
  
  _DisposePieces__5BoardFv();
  iVar1 = *(int *)(param_1 + 0x280) * 2 + 1;
  *(int *)(param_1 + 0x2c6) = iVar1;
  *(int *)(param_1 + 0x2ca) = (int)((longlong)iVar1 * (longlong)iVar1);
  iVar1 = .glue::NewPtrClear((longlong)iVar1 * (longlong)iVar1 * 0x14);
  *(int *)(param_1 + 0x2c2) = iVar1;
  if (iVar1 == 0) {
    uVar2 = .glue::MemError();
    _ErrorTerminate(uVar2,(ulonglong)local_3c + 0x2553);
  }
  return;
}


// ==== .PlantPost__5BoardFllss @ 1007eac0 ====

/* WARNING: Removing unreachable block (ram,0x1007ec78) */
/* WARNING: Removing unreachable block (ram,0x1007ecfc) */

undefined4
.debug::_PlantPost__5BoardFllss
          (int param_1,int param_2,undefined8 param_3,ulonglong param_4,short param_5)

{
  float fVar1;
  bool bVar2;
  undefined *puVar3;
  undefined4 uVar4;
  undefined **ppuVar5;
  char cVar6;
  undefined1 local_50 [4];
  undefined1 auStack_4c [4];
  float local_48;
  float local_44;
  float local_40;
  
  uVar4 = DAT_100b7720;
  puVar3 = PTR_DAT_100ab3c4;
  ppuVar5 = &_toc;
  bVar2 = false;
  if (*(int *)(param_1 + 0x2c2) != 0) {
    if ((*(char *)(*(int *)(param_1 + 0x2c2) +
                   (param_2 * 2 + (int)param_3 * *(int *)(param_1 + 0x2c6) * 2) * 0x14 + 9) == '\0')
       && (cVar6 = _PostNextToEnemy__5BoardFlls(), cVar6 == '\0')) {
      if (param_5 == 0x14) {
        bVar2 = true;
      }
      else {
        cVar6 = _OwnedPostAdjacent__5BoardFllUc(param_1,param_2,param_3,param_4 & 0xff);
        if ((cVar6 != '\0') &&
           (cVar6 = _OwnedTileAdjacent__5BoardFllUc(param_1,param_2,param_3,param_4 & 0xff),
           cVar6 == '\0')) {
          bVar2 = true;
        }
      }
      if (bVar2) {
        _TileCorner2World((short)param_2,(short)param_3,&local_48);
        fVar1 = *(float *)(puVar3 + 4);
        if ((fVar1 == local_48) && (fVar1 == local_40)) {
          local_48 = *(float *)(puVar3 + 8);
          local_40 = local_48;
        }
        _GetPostControllerTemplate__13PowerGridGameFs(uVar4,param_4);
        if (*(char *)(ppuVar5 + 0x19bc) == '\0') {
          _Make__5MakerFPP5ThingPP10ControllerssfffP10ControllerP9WorldItem
                    ((double)local_48,(double)local_44,(double)local_40,
                     *(undefined4 *)(param_1 + 0x126),local_50,auStack_4c,0xa4,6);
        }
        else {
          _Make__5MakerFPP5ThingPP10ControllerssfffP10ControllerP9WorldItem
                    ((double)local_48,(double)local_44,(double)local_40,
                     *(undefined4 *)(param_1 + 0x126),local_50,auStack_4c,0xa4,0x24);
        }
      }
    }
    if ((short)param_4 == 1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x6985);
    }
  }
  return 0;
}


// ==== .ActivatePost__5BoardFsss @ 1007ed80 ====

bool .debug::_ActivatePost__5BoardFsss
               (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  int iVar1;
  int iVar2;
  short sVar3;
  short sVar4;
  ushort uVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  bool bVar9;
  int iVar10;
  int local_7c;
  undefined1 local_50 [12];
  undefined1 local_44 [68];
  
  bVar9 = false;
  *(undefined1 *)(param_1 + 0x344) = 0;
  sVar4 = (short)param_3;
  lVar7 = ((longlong)sVar4 & 0x7fffffffU) * 2;
  iVar1 = *(int *)(param_1 + 0x2c2);
  sVar3 = (short)param_2;
  iVar6 = sVar3 * 2;
  if (iVar1 != 0) {
    iVar8 = (int)lVar7;
    iVar10 = (iVar6 + *(int *)(param_1 + 0x2c6) * iVar8) * 0x14;
    if (((*(byte *)(iVar1 + iVar10 + 9) & 2) != 0) &&
       (uVar5 = (ushort)param_4, uVar5 == *(byte *)(iVar1 + iVar10 + 8))) {
      iVar1 = *(int *)(iVar1 + iVar10);
      bVar9 = iVar1 != 0;
      if (bVar9) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
        FUN_100a3200(iVar1,0x7d1);
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar10 + 9) = 1;
        *(char *)(*(int *)(param_1 + 0x2c2) + iVar10 + 8) = (char)param_4;
        _GetPlayer__13PowerGridGameFs(*(undefined4 *)(local_7c + 0x5350),param_4);
        _SetPostActive__10PostSpriteFUc(iVar1,1);
      }
      if (0 < sVar3) {
        iVar1 = iVar6 + *(int *)(param_1 + 0x2c6) * iVar8;
        iVar10 = (iVar1 + -2) * 0x14;
        iVar2 = *(int *)(param_1 + 0x2c2) + 9;
        if ((((*(byte *)(iVar2 + iVar10) & 1) != 0) &&
            (uVar5 == *(byte *)(*(int *)(param_1 + 0x2c2) + iVar10 + 8))) &&
           (*(char *)(iVar2 + (iVar1 + -1) * 0x14) == '\0')) {
          _TileCorner2World(param_2,param_3,local_50);
          _TileCorner2World(sVar3 + -1,param_3,local_44);
          _CreateWallX__5BoardFP5RwV3dlls(param_1,local_50,iVar6 + -1,lVar7,param_4);
        }
      }
      if ((int)sVar3 < *(int *)(param_1 + 0x280)) {
        iVar1 = iVar6 + *(int *)(param_1 + 0x2c6) * iVar8;
        iVar10 = (iVar1 + 2) * 0x14;
        iVar2 = *(int *)(param_1 + 0x2c2) + 9;
        if ((((*(byte *)(iVar2 + iVar10) & 1) != 0) &&
            (uVar5 == *(byte *)(*(int *)(param_1 + 0x2c2) + iVar10 + 8))) &&
           (*(char *)(iVar2 + (iVar1 + 1) * 0x14) == '\0')) {
          _TileCorner2World(param_2,param_3,local_50);
          _TileCorner2World(sVar3 + 1,param_3,local_44);
          _CreateWallX__5BoardFP5RwV3dlls(param_1,local_50,iVar6 + 1,lVar7,param_4);
        }
      }
      if (0 < sVar4) {
        iVar1 = iVar6 + *(int *)(param_1 + 0x2c6) * (iVar8 + -2);
        iVar2 = iVar1 * 0x14;
        iVar10 = *(int *)(param_1 + 0x2c2) + 9;
        if ((((*(byte *)(iVar10 + iVar2) & 1) != 0) &&
            (uVar5 == *(byte *)(*(int *)(param_1 + 0x2c2) + iVar2 + 8))) &&
           (*(char *)(iVar10 + (iVar1 + *(int *)(param_1 + 0x2c6)) * 0x14) == '\0')) {
          _TileCorner2World(param_2,param_3,local_50);
          _TileCorner2World(param_2,sVar4 + -1,local_44);
          _CreateWallZ__5BoardFP5RwV3dlls(param_1,local_50,iVar6,lVar7 + -1,param_4);
        }
      }
      if ((int)sVar4 < *(int *)(param_1 + 0x280)) {
        iVar1 = iVar6 + *(int *)(param_1 + 0x2c6) * (iVar8 + 2);
        iVar10 = iVar1 * 0x14;
        iVar8 = *(int *)(param_1 + 0x2c2) + 9;
        if ((((*(byte *)(iVar8 + iVar10) & 1) != 0) &&
            (uVar5 == *(byte *)(*(int *)(param_1 + 0x2c2) + iVar10 + 8))) &&
           (*(char *)(iVar8 + (iVar1 - *(int *)(param_1 + 0x2c6)) * 0x14) == '\0')) {
          _TileCorner2World(param_2,param_3,local_50);
          _TileCorner2World(param_2,sVar4 + 1,local_44);
          _CreateWallZ__5BoardFP5RwV3dlls(param_1,local_50,iVar6,lVar7 + 1,param_4);
        }
      }
    }
  }
  return bVar9;
}


// ==== .CreateWallX__5BoardFP5RwV3dlls @ 1007f1a0 ====

void .debug::_CreateWallX__5BoardFP5RwV3dlls
               (int param_1,undefined8 param_2,int param_3,longlong param_4,undefined8 param_5)

{
  char cVar1;
  int iVar2;
  
  iVar2 = (param_3 + *(int *)(param_1 + 0x2c6) * (int)param_4) * 0x14;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar2 + 9) = 1;
  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar2) = 0;
  *(char *)(*(int *)(param_1 + 0x2c2) + iVar2 + 8) = (char)param_5;
  _ClearTempOwner__5BoardFv();
  if ((0 < param_4 + -1) &&
     (cVar1 = _FindTileOwner__5BoardFlls(param_1,param_3,param_4 + -1,param_5),
     (int)cVar1 == (int)(short)param_5)) {
    _ChangeOwner__5BoardFs(param_1,param_5);
  }
  _ClearTempOwner__5BoardFv(param_1);
  if (((int)(param_4 + 1) < *(int *)(param_1 + 0x2c6) + -1) &&
     (cVar1 = _FindTileOwner__5BoardFlls(param_1,param_3,param_4 + 1,param_5),
     (int)cVar1 == (int)(short)param_5)) {
    _ChangeOwner__5BoardFs(param_1,param_5);
  }
  return;
}


// ==== .CreateWallZ__5BoardFP5RwV3dlls @ 1007f2f0 ====

void .debug::_CreateWallZ__5BoardFP5RwV3dlls
               (int param_1,undefined8 param_2,longlong param_3,undefined8 param_4,
               undefined8 param_5)

{
  int iVar1;
  char cVar2;
  
  iVar1 = ((int)param_3 + *(int *)(param_1 + 0x2c6) * (int)param_4) * 0x14;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar1 + 9) = 1;
  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar1) = 0;
  *(char *)(*(int *)(param_1 + 0x2c2) + iVar1 + 8) = (char)param_5;
  _ClearTempOwner__5BoardFv();
  if ((0 < param_3 + -1) &&
     (cVar2 = _FindTileOwner__5BoardFlls(param_1,param_3 + -1,param_4,param_5),
     (int)cVar2 == (int)(short)param_5)) {
    _ChangeOwner__5BoardFs(param_1,param_5);
  }
  _ClearTempOwner__5BoardFv(param_1);
  if (((int)(param_3 + 1) < *(int *)(param_1 + 0x2c6) + -1) &&
     (cVar2 = _FindTileOwner__5BoardFlls(param_1,param_3 + 1,param_4,param_5),
     (int)cVar2 == (int)(short)param_5)) {
    _ChangeOwner__5BoardFs(param_1,param_5);
  }
  return;
}


// ==== .ClearTempOwner__5BoardFv @ 1007f440 ====

void .debug::_ClearTempOwner__5BoardFv(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  for (iVar2 = 0; iVar2 < *(int *)(param_1 + 0x2ca); iVar2 = iVar2 + 1) {
    *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar1 + 10) = 0;
    iVar1 = iVar1 + 0x14;
  }
  return;
}


// ==== .ChangeOwner__5BoardFs @ 1007f4a0 ====

longlong .debug::_ChangeOwner__5BoardFs(int param_1,undefined8 param_2)

{
  byte bVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  int iVar4;
  ulonglong uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  longlong lVar10;
  undefined4 unaff_r20;
  longlong lVar11;
  int iVar12;
  int unaff_r25;
  int unaff_r26;
  int unaff_r27;
  int iVar13;
  ushort uVar14;
  uint local_7c;
  int local_50 [20];
  
  uVar5 = ZEXT48(&_toc);
  lVar11 = 0;
  iVar12 = -1;
  uVar14 = (ushort)param_2;
  uVar2 = *(undefined2 *)(param_1 + (short)uVar14 * 2 + 0x302);
  uVar3 = *(undefined4 *)(param_1 + 0x12a);
  _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),uVar2,local_50);
  if (local_50[0] == 0) {
    _ErrorCodeAlert(uVar14,&DAT_100b499d);
    _ErrorTerminate(uVar2,&DAT_100b49a9);
  }
  else {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    unaff_r20 = FUN_100a3200();
    uVar5 = (ulonglong)local_7c;
  }
  iVar8 = 0;
  for (lVar10 = 1; (int)lVar10 < *(int *)(param_1 + 0x2c6) + -1; lVar10 = lVar10 + 2) {
    iVar7 = 0;
    for (iVar9 = 1; iVar9 < *(int *)(param_1 + 0x2c6) + -1; iVar9 = iVar9 + 2) {
      iVar13 = (iVar9 + *(int *)(param_1 + 0x2c6) * (int)lVar10) * 0x14;
      if (uVar14 == *(byte *)(*(int *)(param_1 + 0x2c2) + iVar13 + 10)) {
        iVar4 = *(int *)(param_1 + 0x118);
        iVar6 = (iVar7 + *(int *)(param_1 + 0x280) * iVar8) * 8 + 0xb;
        bVar1 = *(byte *)(iVar4 + iVar6);
        if (bVar1 == 3) {
          *(undefined1 *)(iVar4 + iVar6) = 0;
          _AddEnergy__13PowerGridGameFsUl(uVar3,param_2,500);
        }
        else if ((bVar1 < 3) && (1 < bVar1)) {
          *(undefined1 *)(iVar4 + iVar6) = 0;
          _TakeEnergy__13PowerGridGameFsUlUc(uVar3,param_2,0xfa,1);
        }
        *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar13 + 4) = unaff_r20;
        *(char *)(*(int *)(param_1 + 0x2c2) + iVar13 + 8) = (char)param_2;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar13 + 9) = 1;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar13 + 0xc) = 1;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar13 + 0x10) = 0;
        _CheckAdjacentPosts__5BoardFlls(param_1,iVar9,lVar10,param_2);
        lVar11 = lVar11 + 1;
        if (iVar12 == -1) {
          unaff_r27 = iVar8;
          unaff_r25 = iVar8;
          iVar12 = iVar7;
          unaff_r26 = iVar7;
        }
        else {
          if (iVar7 < iVar12) {
            iVar12 = iVar7;
          }
          if (unaff_r26 < iVar7) {
            unaff_r26 = iVar7;
          }
          if (iVar8 < unaff_r25) {
            unaff_r25 = iVar8;
          }
          if (unaff_r27 < iVar8) {
            unaff_r27 = iVar8;
          }
        }
      }
      iVar7 = iVar7 + 1;
    }
    iVar8 = iVar8 + 1;
  }
  if (uVar14 == 1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(*(undefined4 *)((int)uVar5 + 0x5354),0x6984);
  }
  return lVar11;
}


// ==== .DestroyPost__5BoardFssUc @ 1007f740 ====

void .debug::_DestroyPost__5BoardFssUc(int param_1,short param_2,short param_3,undefined8 param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  longlong lVar4;
  int iVar5;
  
  lVar4 = ((longlong)param_3 & 0x7fffffffU) * 2;
  iVar1 = *(int *)(param_1 + 0x2c2);
  iVar3 = param_2 * 2;
  if (iVar1 != 0) {
    iVar5 = (int)lVar4;
    iVar2 = (iVar3 + *(int *)(param_1 + 0x2c6) * iVar5) * 0x14;
    if (*(char *)(iVar1 + iVar2 + 9) != '\0') {
      iVar1 = *(int *)(iVar1 + iVar2);
      if (iVar1 != 0) {
        _Spark__11TrailSpriteFP5Thing(iVar1);
        _UseThing__5ThingFUc(iVar1,0);
        if (iVar1 != 0) {
                    /* VCALL slot 0x8: __dt */
          FUN_100a3200(iVar1,1);
        }
      }
      *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar2) = 0;
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar2 + 9) = 0;
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar2 + 8) = 0;
      if ((0 < param_2) &&
         (*(char *)(*(int *)(param_1 + 0x2c2) +
                    (iVar3 + *(int *)(param_1 + 0x2c6) * iVar5 + -1) * 0x14 + 9) == '\x01')) {
        _DestroyWallX__5BoardFllUc(param_1,iVar3 + -1,lVar4,param_4);
      }
      if (((int)param_2 < *(int *)(param_1 + 0x280) + -1) &&
         (*(char *)(*(int *)(param_1 + 0x2c2) +
                    (iVar3 + *(int *)(param_1 + 0x2c6) * iVar5 + 1) * 0x14 + 9) == '\x01')) {
        _DestroyWallX__5BoardFllUc(param_1,iVar3 + 1,lVar4,param_4);
      }
      if ((0 < param_3) &&
         (*(char *)(*(int *)(param_1 + 0x2c2) +
                    (*(int *)(param_1 + 0x2c6) + iVar3 + *(int *)(param_1 + 0x2c6) * (iVar5 + -2)) *
                    0x14 + 9) == '\x01')) {
        _DestroyWallZ__5BoardFllUc(param_1,iVar3,lVar4 + -1,param_4);
      }
      if (((int)param_3 < *(int *)(param_1 + 0x280) + -1) &&
         (*(char *)(*(int *)(param_1 + 0x2c2) +
                    ((iVar3 + *(int *)(param_1 + 0x2c6) * (iVar5 + 2)) - *(int *)(param_1 + 0x2c6))
                    * 0x14 + 9) == '\x01')) {
        _DestroyWallZ__5BoardFllUc(param_1,iVar3,lVar4 + 1,param_4);
      }
    }
  }
  return;
}


// ==== .DestroyWallX__5BoardFllUc @ 1007f990 ====

void .debug::_DestroyWallX__5BoardFllUc(int param_1,longlong param_2,longlong param_3,char param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  longlong lVar7;
  
  lVar7 = param_2 + (longlong)*(int *)(param_1 + 0x2c6) * (longlong)(int)param_3;
  iVar4 = (int)lVar7;
  iVar3 = iVar4 * 0x14;
  iVar2 = *(int *)(*(int *)(param_1 + 0x2c2) + iVar3);
  if ((iVar2 != 0) && (_UseThing__5ThingFUc(iVar2,0), iVar2 != 0)) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(iVar2,1);
  }
  cVar1 = *(char *)(*(int *)(param_1 + 0x2c2) + iVar3 + 8);
  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar3) = 0;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 9) = 0;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 8) = 0;
  if (param_4 != '\0') {
    uVar6 = 0xff;
    uVar5 = 0xff;
    lVar7 = lVar7 - (ulonglong)*(uint *)(param_1 + 0x2c6);
    if (-1 < lVar7) {
      uVar6 = (uint)*(byte *)(*(int *)(param_1 + 0x2c2) + (int)lVar7 * 0x14 + 8);
    }
    iVar4 = iVar4 + *(uint *)(param_1 + 0x2c6);
    if (iVar4 < *(int *)(param_1 + 0x2ca)) {
      uVar5 = (uint)*(byte *)(*(int *)(param_1 + 0x2c2) + iVar4 * 0x14 + 8);
    }
    if (((int)cVar1 == uVar6) && ((int)cVar1 == uVar5)) {
      return;
    }
    _ClearTempOwner__5BoardFv(param_1);
    if (0 < param_3 + -1) {
      _CheckTileOwner__5BoardFllc(param_1,param_2,param_3 + -1,cVar1);
    }
    if ((int)(param_3 + 1) < *(int *)(param_1 + 0x2c6) + -1) {
      _CheckTileOwner__5BoardFllc(param_1,param_2,param_3 + 1,cVar1);
    }
    _RemoveOwner__5BoardFv(param_1);
  }
  return;
}


// ==== .DestroyWallZ__5BoardFllUc @ 1007fb30 ====

void .debug::_DestroyWallZ__5BoardFllUc
               (int param_1,longlong param_2,undefined8 param_3,char param_4)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  longlong lVar7;
  
  lVar7 = param_2 + (longlong)*(int *)(param_1 + 0x2c6) * (longlong)(int)param_3;
  iVar4 = (int)lVar7;
  iVar3 = iVar4 * 0x14;
  iVar2 = *(int *)(*(int *)(param_1 + 0x2c2) + iVar3);
  if ((iVar2 != 0) && (_UseThing__5ThingFUc(iVar2,0), iVar2 != 0)) {
                    /* VCALL slot 0x8: __dt */
    FUN_100a3200(iVar2,1);
  }
  cVar1 = *(char *)(*(int *)(param_1 + 0x2c2) + iVar3 + 8);
  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar3) = 0;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 9) = 0;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 8) = 0;
  if (param_4 != '\0') {
    lVar7 = lVar7 + -1;
    uVar6 = 0xff;
    uVar5 = 0xff;
    if (-1 < lVar7) {
      uVar6 = (uint)*(byte *)(*(int *)(param_1 + 0x2c2) + (int)lVar7 * 0x14 + 8);
    }
    iVar4 = iVar4 + 1;
    if (iVar4 < *(int *)(param_1 + 0x2ca)) {
      uVar5 = (uint)*(byte *)(*(int *)(param_1 + 0x2c2) + iVar4 * 0x14 + 8);
    }
    if (((int)cVar1 == uVar6) && ((int)cVar1 == uVar5)) {
      return;
    }
    _ClearTempOwner__5BoardFv(param_1);
    if (0 < param_2 + -1) {
      _CheckTileOwner__5BoardFllc(param_1,param_2 + -1,param_3,cVar1);
    }
    if ((int)(param_2 + 1) < *(int *)(param_1 + 0x2c6) + -1) {
      _CheckTileOwner__5BoardFllc(param_1,param_2 + 1,param_3,cVar1);
    }
    _RemoveOwner__5BoardFv(param_1);
  }
  return;
}


// ==== .RemoveOwner__5BoardFv @ 1007fcd0 ====

void .debug::_RemoveOwner__5BoardFv(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined1 local_30 [48];
  
  _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),0,local_30);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar1 = FUN_100a3200();
  for (iVar4 = 1; iVar4 < *(int *)(param_1 + 0x2c6) + -1; iVar4 = iVar4 + 2) {
    for (iVar3 = 1; iVar3 < *(int *)(param_1 + 0x2c6) + -1; iVar3 = iVar3 + 2) {
      iVar5 = (iVar3 + *(int *)(param_1 + 0x2c6) * iVar4) * 0x14;
      iVar2 = *(int *)(param_1 + 0x2c2) + iVar5;
      if (*(char *)(iVar2 + 10) == -1) {
        *(undefined4 *)(iVar2 + 4) = uVar1;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xc) = 1;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0x10) = 0;
        if (*(char *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) != '\0') {
          _SetGameLoser__13PowerGridGameFs(*(undefined4 *)(param_1 + 0x12a));
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = 0;
        }
      }
    }
  }
  return;
}


// ==== .DrawMap__5BoardFP9HalfScene @ 1007fe10 ====

void .debug::_DrawMap__5BoardFP9HalfScene(int param_1,undefined8 param_2)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  uint uVar4;
  longlong lVar5;
  int *piVar6;
  short sVar7;
  short sVar8;
  undefined2 uVar9;
  short sVar10;
  int iVar11;
  int iVar12;
  short *psVar13;
  int iVar14;
  int *piVar15;
  int *piVar16;
  undefined1 auStack_50 [2];
  short local_4e;
  short local_4a;
  short local_48 [7];
  short local_3a;
  short local_2a;
  short local_1a;
  
  iVar14 = param_1;
  for (sVar7 = 0; sVar7 < 6; sVar7 = sVar7 + 5) {
    *(undefined4 *)(iVar14 + 0x2d8) = 0;
    *(undefined4 *)(iVar14 + 0x2dc) = 0;
    *(undefined4 *)(iVar14 + 0x2e0) = 0;
    *(undefined4 *)(iVar14 + 0x2e4) = 0;
    *(undefined4 *)(iVar14 + 0x2e8) = 0;
    iVar14 = iVar14 + 0x14;
  }
  *(undefined4 *)(param_1 + sVar7 * 4 + 0x2d8) = 0;
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
  lVar5 = FUN_100a3200(param_2,3);
  if (lVar5 != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    piVar6 = (int *)FUN_100a3200();
    sVar7 = _GetRowBytes__9OffScreenFv(lVar5);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(lVar5,auStack_50);
    uVar4 = *(uint *)(param_1 + 0x280);
    sVar8 = 1;
    uVar4 = ((int)local_4a - (int)local_4e) /
            (int)(((int)uVar4 >> 2) + (uint)((int)uVar4 < 0 && (uVar4 & 3) != 0));
    sVar10 = (short)((int)uVar4 >> 2) + (ushort)((int)uVar4 < 0 && (uVar4 & 3) != 0);
    if (1 < sVar10) {
      if (8 < (short)(sVar10 + -1)) {
        psVar13 = local_48 + 1;
        for (; sVar8 < (short)(sVar10 + -8); sVar8 = sVar8 + 8) {
          *psVar13 = sVar7 * (sVar8 + 1);
          psVar13[1] = sVar7 * (sVar8 + 2);
          psVar13[2] = sVar7 * (sVar8 + 3);
          psVar13[3] = sVar7 * (sVar8 + 4);
          psVar13[4] = sVar7 * (sVar8 + 5);
          psVar13[5] = sVar7 * (sVar8 + 6);
          psVar13[6] = sVar7 * (sVar8 + 7);
          psVar13[7] = sVar7 * (sVar8 + 8);
          psVar13 = psVar13 + 8;
        }
      }
      psVar13 = local_48 + sVar8;
      for (; sVar8 < sVar10; sVar8 = sVar8 + 1) {
        *psVar13 = sVar7 * (sVar8 + 1);
        psVar13 = psVar13 + 1;
      }
    }
    if (uVar4 == 0x20) {
      for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
        piVar16 = piVar6;
        for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
          bVar1 = *(byte *)(*(int *)(param_1 + 0x2c2) +
                           (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8);
          piVar15 = (int *)((int)piVar16 + (int)sVar7);
          bVar2 = *(byte *)(param_1 + bVar1 + 0x345);
          iVar12 = (uint)bVar1 * 4 + 0x2d8;
          *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
          iVar12 = (uint)CONCAT11(bVar2,bVar2) + (uint)bVar2 * 0x1000000 + (uint)bVar2 * 0x10000;
          *piVar16 = iVar12;
          piVar16[1] = iVar12;
          piVar16 = piVar16 + 2;
          *piVar15 = iVar12;
          piVar15[1] = iVar12;
          piVar15 = (int *)((int)piVar15 + (int)sVar7);
          *piVar15 = iVar12;
          piVar15[1] = iVar12;
          piVar15 = (int *)((int)piVar15 + (int)sVar7);
          *piVar15 = iVar12;
          piVar15[1] = iVar12;
          piVar15 = (int *)((int)piVar15 + (int)sVar7);
          *piVar15 = iVar12;
          piVar15[1] = iVar12;
          piVar15 = (int *)((int)piVar15 + (int)sVar7);
          *piVar15 = iVar12;
          piVar15[1] = iVar12;
          piVar15 = (int *)((int)piVar15 + (int)sVar7);
          *piVar15 = iVar12;
          piVar15[1] = iVar12;
          *(int *)((int)piVar15 + (int)sVar7) = iVar12;
          ((int *)((int)piVar15 + (int)sVar7))[1] = iVar12;
        }
        piVar6 = (int *)((int)piVar6 + (int)local_3a);
      }
    }
    else {
      if ((int)uVar4 < 0x20) {
        if (uVar4 == 8) {
          for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
            piVar16 = piVar6;
            for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
              bVar1 = *(byte *)(*(int *)(param_1 + 0x2c2) +
                               (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8);
              iVar12 = (uint)bVar1 * 4 + 0x2d8;
              uVar3 = *(undefined1 *)(param_1 + bVar1 + 0x345);
              *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
              uVar9 = CONCAT11(uVar3,uVar3);
              *(undefined2 *)piVar16 = uVar9;
              *(undefined2 *)((int)piVar16 + (int)sVar7) = uVar9;
              piVar16 = (int *)((int)piVar16 + 2);
            }
            piVar6 = (int *)((int)piVar6 + (int)local_48[1]);
          }
          return;
        }
        if ((int)uVar4 < 8) {
          if (uVar4 == 4) {
            for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
              piVar16 = piVar6;
              for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
                iVar12 = (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8;
                *(undefined1 *)piVar16 =
                     *(undefined1 *)
                      (param_1 + *(byte *)(*(int *)(param_1 + 0x2c2) + iVar12) + 0x345);
                piVar16 = (int *)((int)piVar16 + 1);
                iVar12 = (uint)*(byte *)(*(int *)(param_1 + 0x2c2) + iVar12) * 4 + 0x2d8;
                *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
              }
              piVar6 = (int *)((int)piVar6 + (int)sVar7);
            }
            return;
          }
        }
        else if (uVar4 == 0x10) {
          for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
            piVar16 = piVar6;
            for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
              bVar1 = *(byte *)(*(int *)(param_1 + 0x2c2) +
                               (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8);
              bVar2 = *(byte *)(param_1 + bVar1 + 0x345);
              iVar12 = (uint)bVar1 * 4 + 0x2d8;
              *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
              iVar12 = (uint)CONCAT11(bVar2,bVar2) + (uint)bVar2 * 0x1000000 + (uint)bVar2 * 0x10000
              ;
              *piVar16 = iVar12;
              *(int *)((int)piVar16 + (int)sVar7) = iVar12;
              *(int *)((int)piVar16 + (int)local_48[1]) = iVar12;
              *(int *)((int)piVar16 + (int)local_48[2]) = iVar12;
              piVar16 = piVar16 + 1;
            }
            piVar6 = (int *)((int)piVar6 + (int)local_48[3]);
          }
          return;
        }
      }
      else {
        if (uVar4 == 0x60) {
          for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
            piVar16 = piVar6;
            for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
              bVar1 = *(byte *)(*(int *)(param_1 + 0x2c2) +
                               (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8);
              piVar15 = (int *)((int)piVar16 + (int)sVar7);
              bVar2 = *(byte *)(param_1 + bVar1 + 0x345);
              iVar12 = (uint)bVar1 * 4 + 0x2d8;
              *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
              iVar12 = (uint)CONCAT11(bVar2,bVar2) + (uint)bVar2 * 0x1000000 + (uint)bVar2 * 0x10000
              ;
              *piVar16 = iVar12;
              piVar16[1] = iVar12;
              piVar16[2] = iVar12;
              piVar16[3] = iVar12;
              piVar16[4] = iVar12;
              piVar16[5] = iVar12;
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar16 = piVar16 + 6;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15[4] = iVar12;
              piVar15[5] = iVar12;
            }
            piVar6 = (int *)((int)piVar6 + (int)local_1a);
          }
          return;
        }
        if (((int)uVar4 < 0x60) && (uVar4 == 0x40)) {
          for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
            piVar16 = piVar6;
            for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
              bVar1 = *(byte *)(*(int *)(param_1 + 0x2c2) +
                               (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8);
              piVar15 = (int *)((int)piVar16 + (int)sVar7);
              bVar2 = *(byte *)(param_1 + bVar1 + 0x345);
              iVar12 = (uint)bVar1 * 4 + 0x2d8;
              *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
              iVar12 = (uint)CONCAT11(bVar2,bVar2) + (uint)bVar2 * 0x1000000 + (uint)bVar2 * 0x10000
              ;
              *piVar16 = iVar12;
              piVar16[1] = iVar12;
              piVar16[2] = iVar12;
              piVar16[3] = iVar12;
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar16 = piVar16 + 4;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
              piVar15 = (int *)((int)piVar15 + (int)sVar7);
              *piVar15 = iVar12;
              piVar15[1] = iVar12;
              piVar15[2] = iVar12;
              piVar15[3] = iVar12;
            }
            piVar6 = (int *)((int)piVar6 + (int)local_2a);
          }
          return;
        }
      }
      for (iVar14 = 1; iVar14 < *(int *)(param_1 + 0x2c6) + -1; iVar14 = iVar14 + 2) {
        for (iVar11 = 1; iVar11 < *(int *)(param_1 + 0x2c6) + -1; iVar11 = iVar11 + 2) {
          iVar12 = (uint)*(byte *)(*(int *)(param_1 + 0x2c2) +
                                  (iVar11 + *(int *)(param_1 + 0x2c6) * iVar14) * 0x14 + 8) * 4 +
                   0x2d8;
          *(int *)(param_1 + iVar12) = *(int *)(param_1 + iVar12) + 1;
        }
      }
    }
  }
  return;
}


// ==== .GetOwnedTiles__5BoardFs @ 100808d0 ====

undefined4 .debug::_GetOwnedTiles__5BoardFs(int param_1,short param_2)

{
  return *(undefined4 *)(param_1 + param_2 * 4 + 0x2d8);
}


// ==== .CreateHomeTile__5BoardFP17PlayerPieceSpriteP9OffScreenP9OffScreen @ 10080910 ====

void .debug::_CreateHomeTile__5BoardFP17PlayerPieceSpriteP9OffScreenP9OffScreen
               (int param_1,ulonglong param_2,longlong param_3,ulonglong param_4)

{
  undefined *puVar1;
  undefined2 uVar4;
  undefined8 uVar2;
  undefined4 uVar3;
  int iVar5;
  short sVar6;
  short local_30;
  short local_2e;
  undefined1 auStack_2c [44];
  
  puVar1 = PTR_PTR_100aaaac;
  if (param_3 == 0) {
    uVar4 = .glue::MemError();
    _ErrorTerminate(uVar4,&DAT_100b49d2);
  }
  if ((param_4 & 0xffffffff) == 0) {
    uVar4 = .glue::MemError();
    _ErrorTerminate(uVar4,&DAT_100b49e6);
  }
  if ((param_2 & 0xffffffff) != 0) {
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
    _World2Tile(auStack_2c,&local_30,&local_2e);
    uVar2 = _GetOwner__11PieceSpriteFv(param_2);
    sVar6 = (short)uVar2;
    if ((DAT_100b77c4 == 0) && (sVar6 == 1)) {
      local_30 = (short)*(undefined4 *)(param_1 + 0x280) + -2;
      local_2e = (short)*(undefined4 *)(param_1 + 0x280) + -2;
    }
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x12e),param_3);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(undefined4 *)(param_1 + 0x12e),param_4);
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    uVar4 = FUN_100a3200(*(undefined4 *)(param_1 + 0x12e),puVar1,param_3);
    *(undefined2 *)(param_1 + sVar6 * 2 + 0x316) = uVar4;
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    uVar4 = FUN_100a3200(*(undefined4 *)(param_1 + 0x12e),puVar1,param_4);
    *(undefined2 *)(param_1 + sVar6 * 2 + 0x302) = uVar4;
    iVar5 = (local_30 * 2 + *(int *)(param_1 + 0x2c6) * (local_2e * 2 + 1) + 1) * 0x14;
    uVar3 = FUN_100a3200(param_3);
    *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 4) = uVar3;
    *(char *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = (char)uVar2;
    *(char *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = (char)uVar2;
    *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 1;
    *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xc) = 1;
    *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0x10) = 0;
    _PlantPost__5BoardFllss(param_1,local_30,local_2e,uVar2,0x14);
    _PlantPost__5BoardFllss(param_1,(longlong)local_30 + 1,local_2e,uVar2,0x14);
    _PlantPost__5BoardFllss(param_1,(longlong)local_30 + 1,(longlong)local_2e + 1,uVar2,0x14);
    _PlantPost__5BoardFllss(param_1,local_30,(longlong)local_2e + 1,uVar2,0x14);
    _ActivatePost__5BoardFsss(param_1,local_30,local_2e,uVar2);
    _ActivatePost__5BoardFsss(param_1,local_30 + 1,local_2e,uVar2);
    _ActivatePost__5BoardFsss(param_1,local_30 + 1,local_2e + 1,uVar2);
    _ActivatePost__5BoardFsss(param_1,local_30,local_2e + 1,uVar2);
    iVar5 = DAT_100b77c4;
    if ((sVar6 == 1) && (DAT_100b77c4 != 0)) {
      _ChangePostObjectID__12GridzNetGameFss(DAT_100b77c4,local_30,local_2e);
      _ChangePostObjectID__12GridzNetGameFss(iVar5,local_30 + 1,local_2e);
      _ChangePostObjectID__12GridzNetGameFss(iVar5,local_30 + 1,local_2e + 1);
      _ChangePostObjectID__12GridzNetGameFss(iVar5,local_30,local_2e + 1);
    }
    _SetHomeTileIndex__17PlayerPieceSpriteFll(param_2,local_30,local_2e);
  }
  return;
}


// ==== .FindNearestActiveWall__5BoardFP5RwV3dssUc @ 10080ce0 ====

int .debug::_FindNearestActiveWall__5BoardFP5RwV3dssUc
              (int param_1,undefined8 param_2,ushort param_3,short param_4,char param_5)

{
  int iVar1;
  uint uVar2;
  short sVar4;
  uint uVar3;
  short sVar6;
  int *piVar5;
  uint uVar7;
  int iVar8;
  int iVar9;
  double dVar10;
  double dVar11;
  short local_50;
  short local_4e;
  undefined1 auStack_4c [76];
  
  dVar11 = (double)*(float *)(PTR_DAT_100ab3c4 + 0x10);
  iVar9 = 0;
  _World2Tile(param_2,&local_50,&local_4e);
  uVar2 = (uint)param_4;
  sVar6 = local_50 * 2 + 1;
  sVar4 = local_4e * 2 + 1;
  uVar7 = (int)sVar6 + (uVar2 & 0x7fffffff) * -2;
  do {
    if ((int)((int)sVar6 + uVar2 * 2) <= (int)uVar7) {
      return iVar9;
    }
    uVar3 = (uint)sVar4;
    for (iVar8 = uVar3 + (uVar2 & 0x7fffffff) * -2; iVar8 < (int)((int)sVar4 + uVar2 * 2);
        iVar8 = iVar8 + 1) {
      if (((-1 < (int)uVar7) && (-1 < iVar8)) &&
         (iVar1 = *(int *)(param_1 + 0x2c6), (int)uVar7 < iVar1)) {
        if ((iVar8 < iVar1) &&
           ((((uVar3 & 1) != 0 && ((uVar7 & 1) == 0)) || (((uVar3 & 1) == 0 && ((uVar7 & 1) != 0))))
           )) {
          piVar5 = (int *)(*(int *)(param_1 + 0x2c2) + (uVar7 + iVar1 * iVar8) * 0x14);
          if (*(char *)((int)piVar5 + 9) == '\x01') {
            if (param_5 == '\0') {
LAB_10080dec:
              if ((param_5 != '\0') || (param_3 == *(byte *)(piVar5 + 2))) goto LAB_10080e54;
            }
            else if (param_3 != *(byte *)(piVar5 + 2)) goto LAB_10080dec;
            iVar1 = *piVar5;
            if (iVar1 != 0) {
              _GetPosition__5ThingFP5RwV3d(iVar1,auStack_4c);
              _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_4c,param_2,auStack_4c);
              dVar10 = (double)_VectorMagnitude__FP5RwV3d(auStack_4c);
              if ((double)(float)dVar10 < dVar11) {
                dVar11 = (double)(float)dVar10;
                iVar9 = iVar1;
              }
            }
          }
        }
      }
LAB_10080e54:
      uVar3 = uVar3 + 1;
    }
    uVar7 = uVar7 + 1;
  } while( true );
}


// ==== .MapToTile__5BoardFP5SceneP5Point @ 10080ee0 ====

void .debug::_MapToTile__5BoardFP5SceneP5Point(int param_1,ulonglong param_2,short *param_3)

{
  ulonglong uVar1;
  undefined1 auStack_20 [2];
  short local_1e;
  short local_1a;
  
  if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    uVar1 = FUN_100a3200(param_2,3);
    if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar1,auStack_20);
      param_3[1] = (short)((*(int *)(param_1 + 0x280) * (int)param_3[1]) /
                          (int)(short)(local_1a - local_1e));
      *param_3 = (short)((*(int *)(param_1 + 0x280) * (int)*param_3) /
                        (int)(short)(local_1a - local_1e));
    }
  }
  return;
}


// ==== .GetTileOwner__5BoardFll @ 10080fc0 ====

undefined1 .debug::_GetTileOwner__5BoardFll(int param_1,int param_2,int param_3)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = _IsTileOnMap__6GroundFss(param_1,(short)param_2,(short)param_3);
  if (cVar1 == '\0') {
    uVar2 = 0xfe;
  }
  else {
    uVar2 = *(undefined1 *)
             (*(int *)(param_1 + 0x2c2) +
              (param_2 * 2 + *(int *)(param_1 + 0x2c6) * (param_3 * 2 + 1) + 1) * 0x14 + 8);
  }
  return uVar2;
}


// ==== .FindFarthestEmptyPostPlace__5BoardFP5ThingPlPls @ 10081080 ====

void .debug::_FindFarthestEmptyPostPlace__5BoardFP5ThingPlPls
               (int param_1,ulonglong param_2,int *param_3,int *param_4,short param_5)

{
  short sVar1;
  int iVar2;
  ulonglong uVar3;
  short sVar6;
  uint uVar4;
  undefined1 uVar7;
  char cVar8;
  int iVar5;
  longlong lVar9;
  int iVar10;
  longlong lVar11;
  int iVar12;
  int unaff_r29;
  short local_30;
  short local_2e;
  undefined1 auStack_2c [44];
  
  sVar6 = .glue::Random();
  uVar4 = (int)param_5 * (int)sVar6;
  *param_3 = -1;
  *param_4 = -1;
  if ((param_2 & 0xffffffff) != 0) {
    uVar7 = _GetOwner__11PieceSpriteFv(param_2);
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_2c);
    _World2Tile(auStack_2c,&local_30,&local_2e);
    uVar3 = (longlong)
            (short)(param_5 +
                   (short)(uVar4 >> 0x10) + (ushort)((int)uVar4 < 0 && (uVar4 & 0xffff) != 0)) &
            0x7fffffff;
    iVar2 = (int)uVar3 * 2;
    sVar6 = local_30 << 1;
    sVar1 = local_2e << 1;
    for (lVar9 = (longlong)sVar6 + uVar3 * -2; iVar10 = (int)lVar9, iVar10 < sVar6 + iVar2;
        lVar9 = lVar9 + 2) {
      for (lVar11 = (longlong)sVar1 + uVar3 * -2; iVar12 = (int)lVar11, iVar12 < sVar1 + iVar2;
          lVar11 = lVar11 + 2) {
        if ((((-1 < iVar10) && (-1 < iVar12)) && (iVar5 = *(int *)(param_1 + 0x2c6), iVar10 < iVar5)
            ) && (((iVar12 < iVar5 &&
                   (*(char *)(*(int *)(param_1 + 0x2c2) + (iVar10 + iVar5 * iVar12) * 0x14 + 9) ==
                    '\0')) &&
                  (cVar8 = _OwnedTileAdjacent__5BoardFllUc(param_1,lVar9,lVar11,uVar7),
                  cVar8 == '\0')))) {
          if (*param_3 == -1) {
            *param_3 = iVar10;
            *param_4 = iVar12;
            iVar12 = (sVar6 - iVar10) * (sVar1 - iVar12);
            uVar4 = iVar12 - (iVar12 >> 0x1f) >> 0x1f;
            unaff_r29 = (uVar4 ^ iVar12 / 2) - uVar4;
          }
          else {
            iVar5 = (sVar6 - iVar10) * (sVar1 - iVar12);
            uVar4 = iVar5 - (iVar5 >> 0x1f) >> 0x1f;
            iVar5 = (uVar4 ^ iVar5 / 2) - uVar4;
            if (unaff_r29 < iVar5) {
              *param_3 = iVar10;
              *param_4 = iVar12;
              unaff_r29 = iVar5;
            }
          }
        }
      }
    }
  }
  if (*param_3 != -1) {
    *param_3 = *param_3 / 2;
    *param_4 = *param_4 / 2;
  }
  return;
}


// ==== .OwnedTileAdjacent__5BoardFllUc @ 100812e0 ====

undefined8
.debug::_OwnedTileAdjacent__5BoardFllUc(int param_1,uint param_2,int param_3,char param_4)

{
  ulonglong uVar1;
  int iVar2;
  undefined8 uVar3;
  longlong lVar4;
  longlong lVar5;
  int iVar6;
  
  uVar1 = (ulonglong)*(uint *)(param_1 + 0x2c6);
  lVar4 = ((ulonglong)param_2 & 0x7fffffff) * 2 +
          (longlong)param_3 * (longlong)(int)(*(uint *)(param_1 + 0x2c6) << 1);
  uVar3 = 0;
  if (0 < param_3) {
    if ((((0 < (int)param_2) && (lVar5 = (lVar4 - uVar1) + -1, -1 < lVar5)) &&
        (iVar2 = (int)lVar5, iVar2 < *(int *)(param_1 + 0x2ca))) &&
       (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar2 * 0x14 + 8))) {
      uVar3 = 1;
    }
  }
  if (0 < param_3) {
    if ((((int)param_2 < *(int *)(param_1 + 0x280)) && (lVar5 = (lVar4 - uVar1) + 1, -1 < lVar5)) &&
       ((iVar2 = (int)lVar5, iVar2 < *(int *)(param_1 + 0x2ca) &&
        (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar2 * 0x14 + 8))))) {
      uVar3 = 1;
    }
  }
  iVar2 = *(int *)(param_1 + 0x280);
  if (param_3 < iVar2) {
    if (((0 < (int)param_2) && (lVar5 = uVar1 + lVar4 + -1, -1 < lVar5)) &&
       ((iVar6 = (int)lVar5, iVar6 < *(int *)(param_1 + 0x2ca) &&
        (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar6 * 0x14 + 8))))) {
      uVar3 = 1;
    }
  }
  if (param_3 < iVar2) {
    if (((((int)param_2 < iVar2) && (lVar4 = uVar1 + lVar4 + 1, -1 < lVar4)) &&
        (iVar2 = (int)lVar4, iVar2 < *(int *)(param_1 + 0x2ca))) &&
       (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar2 * 0x14 + 8))) {
      uVar3 = 1;
    }
  }
  return uVar3;
}


// ==== .InitNewBoard__5BoardFP5MakerP10SpriteGame @ 10081460 ====

void .debug::_InitNewBoard__5BoardFP5MakerP10SpriteGame
               (int param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int iVar2;
  ulonglong uVar3;
  ushort uVar5;
  undefined2 *puVar4;
  short sVar6;
  undefined2 uVar7;
  int iVar8;
  int iVar9;
  uint local_4c;
  undefined4 local_20 [8];
  
  uVar5 = _GetBoardSize__13PowerGridGameFv(param_3);
  *(ushort *)(param_1 + 0x2c0) =
       ((short)uVar5 >> 2) + (ushort)((short)uVar5 < 0 && (uVar5 & 3) != 0);
                    /* VCALL slot 0xa4: CreateInitialThings | SetMapSize | UseBlackPalette */
  FUN_100a3200(param_1);
  puVar4 = (undefined2 *)
           .glue::NewPtr(((longlong)*(int *)(param_1 + 0x280) * (longlong)*(int *)(param_1 + 0x280)
                         & 0x1fffffffU) * 8 + 6);
  uVar3 = (ulonglong)local_4c;
  *(undefined2 **)(param_1 + 0x118) = puVar4;
  if (puVar4 != (undefined2 *)0x0) {
    *puVar4 = 7;
    *(undefined2 *)(*(int *)(param_1 + 0x118) + 2) = 0;
    while( true ) {
      if ((short)uVar5 < 2) break;
      uVar5 = (short)uVar5 >> 1;
      *(short *)(*(int *)(param_1 + 0x118) + 2) = *(short *)(*(int *)(param_1 + 0x118) + 2) + 1;
    }
    _SetWorldPerTile((double)**(float **)(local_4c - 0x700c));
    sVar6 = _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),0,local_20);
    if (sVar6 != 0) {
      _ErrorTerminate(sVar6,uVar3 + 0x2534);
    }
    uVar7 = _GetRowBytes__9OffScreenFv(local_20[0]);
    _SetTileRowBytes__6GroundFUls
              (param_1,uVar7,(short)(1 << ((int)**(short **)(param_1 + 0x118) & 0x3fU)));
    _SetTextures__6GroundFs(param_1,0);
    iVar8 = 0;
    for (iVar9 = 0; iVar9 < *(int *)(param_1 + 0x280) * *(int *)(param_1 + 0x280); iVar9 = iVar9 + 1
        ) {
      iVar1 = iVar8 + 0xb;
      *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar8 + 10) = 0;
      iVar2 = iVar8 + 0xc;
      iVar8 = iVar8 + 8;
      *(undefined1 *)(*(int *)(param_1 + 0x118) + iVar1) = 0;
      *(undefined2 *)(*(int *)(param_1 + 0x118) + iVar2) = 0xffff;
    }
  }
  return;
}


// ==== .CheckAdjacentPosts__5BoardFlls @ 10081640 ====

void .debug::_CheckAdjacentPosts__5BoardFlls
               (int param_1,longlong param_2,longlong param_3,ushort param_4)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar1 = (int)param_2;
  if ((-1 < param_2 + -1) && (-1 < param_3 + -1)) {
    iVar3 = (int)(param_3 - 1U);
    uVar2 = (ushort)*(byte *)(*(int *)(param_1 + 0x2c2) +
                              (iVar1 + *(int *)(param_1 + 0x2c6) * iVar3 + -1) * 0x14 + 8);
    if ((uVar2 != param_4) && ((uVar2 != 0 && (uVar2 != 0xfe)))) {
      _DestroyPost__5BoardFssUc
                (param_1,(short)((int)((param_2 - 1U & 0xffffffff) >> 0x1f) + (int)(param_2 - 1U) >>
                                1),(short)((int)((param_3 - 1U & 0xffffffff) >> 0x1f) + iVar3 >> 1),
                 0);
    }
  }
  iVar3 = (int)(param_2 + 1U);
  if ((iVar3 < *(int *)(param_1 + 0x2c6)) && (-1 < param_3 + -1)) {
    iVar4 = (int)(param_3 - 1U);
    uVar2 = (ushort)*(byte *)(*(int *)(param_1 + 0x2c2) +
                              (iVar1 + *(int *)(param_1 + 0x2c6) * iVar4 + 1) * 0x14 + 8);
    if ((uVar2 != param_4) && ((uVar2 != 0 && (uVar2 != 0xfe)))) {
      _DestroyPost__5BoardFssUc
                (param_1,(short)((int)((param_2 + 1U & 0xffffffff) >> 0x1f) + iVar3 >> 1),
                 (short)((int)((param_3 - 1U & 0xffffffff) >> 0x1f) + iVar4 >> 1),0);
    }
  }
  iVar3 = *(int *)(param_1 + 0x2c6);
  iVar4 = (int)(param_2 + 1U);
  if (iVar4 < iVar3) {
    iVar5 = (int)(param_3 + 1U);
    if (iVar5 < iVar3) {
      uVar2 = (ushort)*(byte *)(*(int *)(param_1 + 0x2c2) + (iVar1 + iVar3 * iVar5 + 1) * 0x14 + 8);
      if (((uVar2 != param_4) && (uVar2 != 0)) && (uVar2 != 0xfe)) {
        _DestroyPost__5BoardFssUc
                  (param_1,(short)((int)((param_2 + 1U & 0xffffffff) >> 0x1f) + iVar4 >> 1),
                   (short)((int)((param_3 + 1U & 0xffffffff) >> 0x1f) + iVar5 >> 1),0);
      }
    }
  }
  if (-1 < param_2 + -1) {
    iVar3 = (int)(param_3 + 1U);
    if (iVar3 < *(int *)(param_1 + 0x2c6)) {
      uVar2 = (ushort)*(byte *)(*(int *)(param_1 + 0x2c2) +
                                (iVar1 + *(int *)(param_1 + 0x2c6) * iVar3 + -1) * 0x14 + 8);
      if (((uVar2 != param_4) && (uVar2 != 0)) && (uVar2 != 0xfe)) {
        _DestroyPost__5BoardFssUc
                  (param_1,(short)((int)((param_2 - 1U & 0xffffffff) >> 0x1f) + (int)(param_2 - 1U)
                                  >> 1),
                   (short)((int)((param_3 + 1U & 0xffffffff) >> 0x1f) + iVar3 >> 1),0);
      }
    }
  }
  return;
}


// ==== .PostNextToEnemy__5BoardFlls @ 100818d0 ====

undefined8
.debug::_PostNextToEnemy__5BoardFlls
          (undefined8 param_1,longlong param_2,longlong param_3,short param_4)

{
  short sVar1;
  undefined8 uVar2;
  
  uVar2 = 0;
  sVar1 = _GetTileOwner__5BoardFll();
  if (((sVar1 != param_4) && (sVar1 != 0)) && (sVar1 != 0xfe)) {
    uVar2 = 1;
  }
  sVar1 = _GetTileOwner__5BoardFll(param_1,param_2 + -1,param_3 + -1);
  if (((sVar1 != param_4) && (sVar1 != 0)) && (sVar1 != 0xfe)) {
    uVar2 = 1;
  }
  sVar1 = _GetTileOwner__5BoardFll(param_1,param_2 + -1,param_3);
  if (((sVar1 != param_4) && (sVar1 != 0)) && (sVar1 != 0xfe)) {
    uVar2 = 1;
  }
  sVar1 = _GetTileOwner__5BoardFll(param_1,param_2,param_3 + -1);
  if (((sVar1 != param_4) && (sVar1 != 0)) && (sVar1 != 0xfe)) {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== .SetTileThing__5BoardFllP5Thing @ 10081a00 ====

void .debug::_SetTileThing__5BoardFllP5Thing(int param_1,int param_2,int param_3,undefined4 param_4)

{
  *(undefined4 *)
   (*(int *)(param_1 + 0x2c2) +
   (param_2 * 2 + *(int *)(param_1 + 0x2c6) * (param_3 * 2 + 1) + 1) * 0x14) = param_4;
  return;
}


// ==== .GetTileOwner__5BoardFP5RwV3d @ 10081a60 ====

void .debug::_GetTileOwner__5BoardFP5RwV3d(undefined8 param_1,undefined8 param_2)

{
  undefined2 local_20;
  undefined2 local_1e [15];
  
  _World2Tile(param_2,&local_20,local_1e);
  _GetTileOwner__5BoardFll(param_1,local_20,local_1e[0]);
  return;
}


// ==== .GetPostThing__5BoardFll @ 10081ae0 ====

undefined4 .debug::_GetPostThing__5BoardFll(int param_1,int param_2,int param_3)

{
  return *(undefined4 *)
          (*(int *)(param_1 + 0x2c2) +
          (param_2 * 2 + *(int *)(param_1 + 0x2c6) * param_3 * 2) * 0x14);
}


// ==== .FindNearestActiveTile__5BoardFP5RwV3dssUc @ 10081b30 ====

undefined8
.debug::_FindNearestActiveTile__5BoardFP5RwV3dssUc
          (int param_1,undefined8 param_2,ushort param_3,short param_4,char param_5)

{
  short sVar2;
  short sVar3;
  short sVar4;
  int iVar1;
  int iVar5;
  int iVar6;
  int iVar7;
  undefined8 uVar8;
  int iVar9;
  int iVar10;
  short local_50;
  short local_4e [39];
  
  iVar7 = 500;
  uVar8 = 0;
  _World2Tile(param_2,&local_50,local_4e);
  sVar2 = local_50 - param_4;
  if (sVar2 < 0) {
    sVar2 = 0;
  }
  sVar3 = local_50 + param_4;
  iVar9 = *(int *)(param_1 + 0x280);
  if (iVar9 <= sVar3) {
    sVar3 = (short)iVar9 + -1;
  }
  sVar4 = local_4e[0] - param_4;
  if (sVar4 < 0) {
    sVar4 = 0;
  }
  param_4 = local_4e[0] + param_4;
  if (iVar9 <= param_4) {
    param_4 = (short)iVar9 + -1;
  }
  iVar5 = (int)sVar2;
  iVar9 = iVar5 << 1;
  do {
    if (sVar3 < iVar5) {
      return uVar8;
    }
    iVar6 = (int)sVar4;
    iVar10 = iVar6 * 2 + 1;
    for (; iVar6 <= param_4; iVar6 = iVar6 + 1) {
      iVar1 = *(int *)(param_1 + 0x2c2) + (iVar9 + *(int *)(param_1 + 0x2c6) * iVar10 + 1) * 0x14;
      if (*(char *)(iVar1 + 9) == '\x01') {
        if (param_5 == '\0') {
LAB_10081c30:
          if ((param_5 != '\0') || (param_3 == *(byte *)(iVar1 + 8))) goto LAB_10081c88;
        }
        else if (param_3 != *(byte *)(iVar1 + 8)) goto LAB_10081c30;
        iVar1 = (local_50 - iVar5) * (local_50 - iVar5) +
                (local_4e[0] - iVar6) * (local_4e[0] - iVar6);
        if (iVar1 < iVar7) {
          _TileCenter2World((short)iVar5,(short)iVar6,param_2);
          uVar8 = 1;
          iVar7 = iVar1;
        }
      }
LAB_10081c88:
      iVar10 = iVar10 + 2;
    }
    iVar9 = iVar9 + 2;
    iVar5 = iVar5 + 1;
  } while( true );
}


// ==== .CheckTileOwner__5BoardFllc @ 10081d00 ====

void .debug::_CheckTileOwner__5BoardFllc
               (int param_1,longlong param_2,longlong param_3,undefined8 param_4)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  int iVar6;
  int iVar7;
  char cVar8;
  
  iVar7 = (int)param_3;
  iVar2 = (int)param_2;
  iVar4 = (iVar2 + *(int *)(param_1 + 0x2c6) * iVar7) * 0x14;
  iVar6 = *(int *)(param_1 + 0x2c2) + iVar4;
  bVar1 = *(byte *)(iVar6 + 8);
  if (bVar1 != 0xfe) {
    cVar8 = (char)param_4;
    if ((int)cVar8 == (uint)bVar1) {
      *(undefined1 *)(iVar6 + 8) = 0;
      lVar5 = param_3 + -1;
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar4 + 10) = 0xff;
      if (lVar5 < 0) {
        _ErrorTerminate(lVar5,&DAT_100b493c);
      }
      iVar6 = *(int *)(param_1 + 0x2c2) + 8;
      if (((*(char *)(iVar6 + (iVar2 + *(int *)(param_1 + 0x2c6) * (int)lVar5) * 0x14) == '\0') &&
          (0 < param_3 + -2)) &&
         ((int)cVar8 ==
          (uint)*(byte *)(iVar6 + (iVar2 + *(int *)(param_1 + 0x2c6) * (iVar7 + -2)) * 0x14))) {
        _CheckTileOwner__5BoardFllc(param_1,param_2,param_3 + -2,param_4);
      }
      iVar6 = (int)(param_3 + 1);
      if (*(int *)(param_1 + 0x2c6) <= iVar6) {
        _ErrorTerminate(param_3 + 1,&DAT_100b4953);
      }
      iVar4 = *(int *)(param_1 + 0x2c6);
      iVar3 = *(int *)(param_1 + 0x2c2) + 8;
      if (*(char *)(iVar3 + (iVar2 + iVar4 * iVar6) * 0x14) == '\0') {
        if (iVar7 + 2 < iVar4 + -1) {
          if ((int)cVar8 == (uint)*(byte *)(iVar3 + (iVar2 + iVar4 * (iVar7 + 2)) * 0x14)) {
            _CheckTileOwner__5BoardFllc(param_1,param_2,param_3 + 2,param_4);
          }
        }
      }
      lVar5 = param_2 + -1;
      if (lVar5 < 0) {
        _ErrorTerminate(lVar5,&DAT_100b496a);
      }
      iVar6 = (int)lVar5 + *(int *)(param_1 + 0x2c6) * iVar7;
      iVar4 = *(int *)(param_1 + 0x2c2) + 8;
      if (((*(char *)(iVar4 + iVar6 * 0x14) == '\0') && (0 < param_2 + -2)) &&
         ((int)cVar8 == (uint)*(byte *)(iVar4 + (iVar6 + -1) * 0x14))) {
        _CheckTileOwner__5BoardFllc(param_1,param_2 + -2,param_3,param_4);
      }
      if (*(int *)(param_1 + 0x2c6) <= iVar2 + 1) {
        _ErrorTerminate(param_3,&DAT_100b4983);
      }
      iVar6 = iVar2 + 1 + *(int *)(param_1 + 0x2c6) * iVar7;
      iVar4 = *(int *)(param_1 + 0x2c2) + 8;
      if (((*(char *)(iVar4 + iVar6 * 0x14) == '\0') && (iVar2 + 2 < *(int *)(param_1 + 0x2c6) + -1)
          ) && ((int)cVar8 == (uint)*(byte *)(iVar4 + (iVar6 + 1) * 0x14))) {
        _CheckTileOwner__5BoardFllc(param_1,param_2 + 2,param_3,param_4);
      }
    }
  }
  return;
}


// ==== .FindTileOwner__5BoardFlls @ 10081fa0 ====

ulonglong .debug::_FindTileOwner__5BoardFlls
                    (int param_1,longlong param_2,longlong param_3,undefined8 param_4)

{
  int iVar1;
  ulonglong uVar2;
  char cVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  longlong lVar7;
  int iVar8;
  short sVar9;
  
  iVar8 = (int)param_3;
  iVar1 = (int)param_2;
  iVar5 = *(int *)(param_1 + 0x2c2) + (iVar1 + *(int *)(param_1 + 0x2c6) * iVar8) * 0x14;
  uVar2 = (ulonglong)*(char *)(iVar5 + 10);
  if (uVar2 == 0) {
    lVar7 = param_3 + -1;
    *(char *)(iVar5 + 10) = (char)param_4;
    if (lVar7 < 0) {
      _ErrorTerminate(lVar7,&DAT_100b493c);
    }
    iVar5 = *(int *)(param_1 + 0x2c2) + 8;
    cVar3 = *(char *)(iVar5 + (iVar1 + *(int *)(param_1 + 0x2c6) * (int)lVar7) * 0x14);
    sVar9 = (short)param_4;
    if (cVar3 == '\0') {
      if (0 < param_3 + -2) {
        cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2,param_3 + -2,param_4);
      }
    }
    else if ((((int)cVar3 != (int)sVar9) && (0 < param_3 + -2)) &&
            ((int)cVar3 !=
             (uint)*(byte *)(iVar5 + (iVar1 + *(int *)(param_1 + 0x2c6) * (int)(param_3 + -2)) *
                                     0x14))) {
      cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2,param_3 + -2,param_4);
    }
    if ((int)cVar3 == (int)sVar9) {
      iVar5 = (int)(param_3 + 1);
      if (*(int *)(param_1 + 0x2c6) <= iVar5) {
        _ErrorTerminate(param_3 + 1,&DAT_100b4953);
      }
      iVar6 = *(int *)(param_1 + 0x2c6);
      iVar4 = *(int *)(param_1 + 0x2c2) + 8;
      cVar3 = *(char *)(iVar4 + (iVar1 + iVar6 * iVar5) * 0x14);
      if (cVar3 == '\0') {
        if ((int)(param_3 + 2) < iVar6 + -1) {
          cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2,param_3 + 2,param_4);
        }
      }
      else if ((int)cVar3 != (int)sVar9) {
        iVar5 = (int)(param_3 + 2);
        if ((iVar5 < iVar6 + -1) &&
           ((int)cVar3 != (uint)*(byte *)(iVar4 + (iVar1 + iVar6 * iVar5) * 0x14))) {
          cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2,param_3 + 2,param_4);
        }
      }
      if ((int)cVar3 == (int)sVar9) {
        lVar7 = param_2 + -1;
        if (lVar7 < 0) {
          _ErrorTerminate(lVar7,&DAT_100b496a);
        }
        iVar5 = (int)lVar7 + *(int *)(param_1 + 0x2c6) * iVar8;
        iVar6 = *(int *)(param_1 + 0x2c2) + 8;
        cVar3 = *(char *)(iVar6 + iVar5 * 0x14);
        if (cVar3 == '\0') {
          if (0 < param_2 + -2) {
            cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2 + -2,param_3,param_4);
          }
        }
        else if ((((int)cVar3 != (int)sVar9) && (0 < param_2 + -2)) &&
                ((int)cVar3 != (uint)*(byte *)(iVar6 + (iVar5 + -1) * 0x14))) {
          cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2 + -2,param_3,param_4);
        }
        if ((int)cVar3 == (int)sVar9) {
          if (*(int *)(param_1 + 0x2c6) <= iVar1 + 1) {
            _ErrorTerminate(param_3,&DAT_100b4983);
          }
          iVar5 = *(int *)(param_1 + 0x2c6);
          iVar1 = iVar1 + 1 + iVar5 * iVar8;
          iVar8 = *(int *)(param_1 + 0x2c2) + 8;
          cVar3 = *(char *)(iVar8 + iVar1 * 0x14);
          if (cVar3 == '\0') {
            if ((int)(param_2 + 2) < iVar5 + -1) {
              cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2 + 2,param_3,param_4);
            }
          }
          else if ((((int)cVar3 != (int)sVar9) && ((int)(param_2 + 2) < iVar5 + -1)) &&
                  ((int)cVar3 != (uint)*(byte *)(iVar8 + (iVar1 + 1) * 0x14))) {
            cVar3 = _FindTileOwner__5BoardFlls(param_1,param_2 + 2,param_3,param_4);
          }
          uVar2 = (longlong)(char)param_4 &
                  ~(longlong)(((int)cVar3 - (int)sVar9 | (int)sVar9 - (int)cVar3) >> 0x1f);
        }
        else {
          uVar2 = 0;
        }
      }
      else {
        uVar2 = 0;
      }
    }
    else {
      uVar2 = 0;
    }
  }
  return uVar2;
}


// ==== .SetMapColors__5BoardFv @ 10082320 ====

void .debug::_SetMapColors__5BoardFv(int param_1)

{
  undefined4 uVar1;
  short sVar3;
  longlong lVar2;
  undefined1 uVar4;
  longlong lVar5;
  
  uVar1 = DAT_100b7720;
  *(undefined1 *)(param_1 + 0x345) = 0xdb;
  *(undefined1 *)(param_1 + 0x3c4) = 0xff;
  sVar3 = _GetNumPlayers__13PowerGridGameFv(uVar1);
  lVar5 = 1;
  while( true ) {
    if (sVar3 < (short)lVar5) break;
                    /* VCALL slot 0x104: GetPlayerColor */
    lVar2 = FUN_100a3200(uVar1,lVar5);
    if ((short)lVar2 != 0) {
      lVar2 = (longlong)(short)(char)((ulonglong)lVar2 >> 8);
    }
    uVar4 = _TranslateColorIndex__Fcs(0x47,lVar2);
    *(undefined1 *)(param_1 + (short)lVar5 + 0x345) = uVar4;
    lVar5 = lVar5 + 1;
  }
  return;
}


// ==== .RemovePlayer__5BoardFs @ 10082420 ====

void .debug::_RemovePlayer__5BoardFs(int param_1,ushort param_2)

{
  int iVar1;
  undefined4 uVar2;
  int *piVar3;
  short sVar4;
  int iVar5;
  undefined4 *puVar6;
  int iVar7;
  int iVar8;
  undefined1 local_30 [48];
  
  _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),0,local_30);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar2 = FUN_100a3200();
  iVar8 = 1;
  while( true ) {
    iVar5 = *(int *)(param_1 + 0x2c6) + -1;
    if (iVar5 <= iVar8) break;
    for (iVar5 = 1; iVar5 < *(int *)(param_1 + 0x2c6) + -1; iVar5 = iVar5 + 2) {
      iVar7 = (iVar5 + *(int *)(param_1 + 0x2c6) * iVar8) * 0x14;
      puVar6 = (undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar7);
      if (param_2 == *(byte *)(puVar6 + 2)) {
        *puVar6 = 0;
        *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 4) = uVar2;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 9) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 8) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 10) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 0xb) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 0xc) = 1;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar7 + 0x10) = 0;
      }
    }
    iVar8 = iVar8 + 2;
  }
  for (iVar8 = 0; iVar8 <= iVar5; iVar8 = iVar8 + 2) {
    iVar7 = 0;
    while( true ) {
      iVar5 = *(int *)(param_1 + 0x2c6) + -1;
      if (iVar5 < iVar7) break;
      iVar5 = (iVar7 + *(int *)(param_1 + 0x2c6) * iVar8) * 0x14;
      piVar3 = (int *)(*(int *)(param_1 + 0x2c2) + iVar5);
      if ((param_2 == *(byte *)(piVar3 + 2)) && (iVar1 = *piVar3, iVar1 != 0)) {
        sVar4 = _GetObjectID__9GDCObjectFv(iVar1);
        if (sVar4 != -1) {
          _Fire__11TrailSpriteFP5Thing(iVar1);
          _UseThing__5ThingFUc(iVar1,0);
          if (iVar1 != 0) {
                    /* VCALL slot 0x8: __dt */
            FUN_100a3200(iVar1,1);
          }
        }
        *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar5) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 10) = 0;
        *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = 0;
      }
      if (0 < iVar8) {
        iVar5 = (iVar7 + *(int *)(param_1 + 0x2c6) * (iVar8 + -1)) * 0x14;
        puVar6 = (undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar5);
        if (param_2 == *(byte *)(puVar6 + 2)) {
          *puVar6 = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 10) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = 0;
        }
      }
      if (iVar8 < *(int *)(param_1 + 0x2c6) + -1) {
        iVar5 = (iVar7 + *(int *)(param_1 + 0x2c6) * (iVar8 + 1)) * 0x14;
        puVar6 = (undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar5);
        if (param_2 == *(byte *)(puVar6 + 2)) {
          *puVar6 = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 10) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = 0;
        }
      }
      if (0 < iVar7) {
        iVar5 = (iVar7 + *(int *)(param_1 + 0x2c6) * iVar8 + -1) * 0x14;
        puVar6 = (undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar5);
        if (param_2 == *(byte *)(puVar6 + 2)) {
          *puVar6 = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 10) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = 0;
        }
      }
      if (iVar7 < *(int *)(param_1 + 0x2c6) + -1) {
        iVar5 = (iVar7 + *(int *)(param_1 + 0x2c6) * iVar8 + 1) * 0x14;
        puVar6 = (undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar5);
        if (param_2 == *(byte *)(puVar6 + 2)) {
          *puVar6 = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 9) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 8) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 10) = 0;
          *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar5 + 0xb) = 0;
        }
      }
      iVar7 = iVar7 + 2;
    }
  }
  return;
}


// ==== .OwnedPostAdjacent__5BoardFllUc @ 10082810 ====

undefined8
.debug::_OwnedPostAdjacent__5BoardFllUc(int param_1,uint param_2,int param_3,char param_4)

{
  ulonglong uVar1;
  undefined8 uVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  
  uVar1 = (ulonglong)*(uint *)(param_1 + 0x2c6) & 0x7fffffff;
  lVar5 = uVar1 * 2;
  lVar6 = ((ulonglong)param_2 & 0x7fffffff) * 2 + (longlong)param_3 * (longlong)(int)lVar5;
  uVar2 = 0;
  if ((((0 < param_3) && (lVar4 = lVar6 + uVar1 * -2, -1 < lVar4)) &&
      (iVar3 = (int)lVar4, iVar3 < *(int *)(param_1 + 0x2ca))) &&
     (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar3 * 0x14 + 8))) {
    uVar2 = 1;
  }
  if (((0 < (int)param_2) && (-1 < lVar6 + -2)) &&
     ((iVar3 = (int)(lVar6 + -2), iVar3 < *(int *)(param_1 + 0x2ca) &&
      (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar3 * 0x14 + 8))))) {
    uVar2 = 1;
  }
  if (((param_3 < *(int *)(param_1 + 0x280)) && (lVar5 = lVar6 + lVar5, -1 < lVar5)) &&
     ((iVar3 = (int)lVar5, iVar3 < *(int *)(param_1 + 0x2ca) &&
      (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar3 * 0x14 + 8))))) {
    uVar2 = 1;
  }
  if (((((int)param_2 < *(int *)(param_1 + 0x280)) && (-1 < lVar6 + 2)) &&
      (iVar3 = (int)(lVar6 + 2), iVar3 < *(int *)(param_1 + 0x2ca))) &&
     (param_4 == *(char *)(*(int *)(param_1 + 0x2c2) + iVar3 * 0x14 + 8))) {
    uVar2 = 1;
  }
  return uVar2;
}


// ==== .CopyTexturesToPieces__5BoardFv @ 10082960 ====

void .debug::_CopyTexturesToPieces__5BoardFv(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  undefined1 local_20 [32];
  
  _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),6,local_20);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar2 = FUN_100a3200();
  for (uVar5 = 0; uVar5 < *(uint *)(param_1 + 0x280); uVar5 = uVar5 + 1) {
    iVar4 = 0;
    for (uVar6 = 0; uVar6 < *(uint *)(param_1 + 0x280); uVar6 = uVar6 + 1) {
      iVar3 = (uVar5 * *(int *)(param_1 + 0x2c6) * 2 + *(int *)(param_1 + 0x2c6) + iVar4 + 1) * 0x14
      ;
      iVar1 = (uVar6 + uVar5 * *(uint *)(param_1 + 0x280)) * 8 + 6;
      *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 4) =
           *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar1);
      iVar4 = iVar4 + 2;
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 0xc) = 1;
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar3 + 0x10) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x118) + iVar1) = uVar2;
    }
  }
  return;
}


// ==== .SetTexture__5BoardFs @ 10082a90 ====

void .debug::_SetTexture__5BoardFs(int param_1,undefined2 param_2)

{
  ulonglong uVar1;
  short sVar2;
  undefined1 uVar3;
  char cVar4;
  int iVar5;
  undefined4 local_20 [8];
  
  uVar1 = ZEXT48(&_toc);
  sVar2 = _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0x12e),param_2,local_20);
  if (sVar2 != 0) {
    _ErrorTerminate(sVar2,uVar1 + 0x262a);
  }
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x10) = 0;
  sVar2 = _GetClassType__9GDCObjectFv(local_20[0]);
  if (sVar2 == 0x80) {
    sVar2 = _GetNumFrames__9OffScreenFv(local_20[0]);
    if (1 < sVar2) {
      *(char *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x10) = (char)param_2
      ;
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x11) = 0;
      uVar3 = _GetAnimRate__9AnimWorldFv(local_20[0]);
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x12) = uVar3;
      if ('\0' < *(char *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x12)) {
        cVar4 = _GetRandom(3);
        iVar5 = *(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14;
        *(char *)(iVar5 + 0x12) = cVar4 + *(char *)(iVar5 + 0x12) + -1;
      }
      uVar3 = _GetRandom(*(undefined1 *)
                          (*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x12));
      *(undefined1 *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0x13) = uVar3;
    }
  }
                    /* VCALL slot 0x9c: SetTexture | TestHorizon | UpdatePalette */
  FUN_100a3200(param_1,local_20[0]);
  return;
}


// ==== .SetTexture__5BoardFP9OffScreen @ 10082c50 ====

void .debug::_SetTexture__5BoardFP9OffScreen(int param_1,undefined8 param_2)

{
  undefined4 uVar1;
  
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
  uVar1 = FUN_100a3200(param_2);
  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 4) = uVar1;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + *(int *)(param_1 + 0x2d0) * 0x14 + 0xc) = 1;
  *(undefined1 *)(param_1 + 0x27e) = 1;
  return;
}


// ==== .SelectCell__5BoardFll @ 10082cf0 ====

void .debug::_SelectCell__5BoardFll(int param_1,int param_2,int param_3)

{
  _SelectCell__6GroundFll();
  *(int *)(param_1 + 0x2d0) = param_2 * 2 + *(int *)(param_1 + 0x2c6) * (param_3 * 2 + 1) + 1;
  return;
}


// ==== .GetPostOwner__5BoardFss @ 10082d80 ====

undefined1 .debug::_GetPostOwner__5BoardFss(int param_1,short param_2,short param_3)

{
  return *(undefined1 *)
          (*(int *)(param_1 + 0x2c2) +
           (param_2 * 2 + *(int *)(param_1 + 0x2c6) * param_3 * 2) * 0x14 + 8);
}


// ==== .DisposeBoardValue__5BoardFv @ 10082de0 ====

void .debug::_DisposeBoardValue__5BoardFv(int param_1)

{
  if (*(int *)(param_1 + 0x2d4) != 0) {
    .glue::DisposePtr();
    *(undefined4 *)(param_1 + 0x2d4) = 0;
  }
  return;
}


// ==== .AddToken__5BoardFssP5Thing @ 10082e60 ====

void .debug::_AddToken__5BoardFssP5Thing(int param_1,short param_2,short param_3,undefined4 param_4)

{
  int iVar1;
  
  iVar1 = (short)(param_2 * 2 + (short)*(undefined4 *)(param_1 + 0x2c6) * (param_3 * 2 + 1) + 1) *
          0x14;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar1 + 0xd) = 1;
  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar1 + 9) = 0x20;
  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar1) = param_4;
  return;
}


// ==== .GetToken__5BoardFss @ 10082ef0 ====

undefined4 .debug::_GetToken__5BoardFss(int param_1,short param_2,short param_3)

{
  int iVar1;
  
  iVar1 = (short)(param_2 * 2 + (short)*(undefined4 *)(param_1 + 0x2c6) * (param_3 * 2 + 1) + 1) *
          0x14;
  if (*(char *)(*(int *)(param_1 + 0x2c2) + iVar1 + 0xd) == '\0') {
    return 0;
  }
  return *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar1);
}


// ==== .IsHomeTile__5BoardFss @ 10082f70 ====

undefined1 .debug::_IsHomeTile__5BoardFss(int param_1,short param_2,short param_3)

{
  return *(undefined1 *)
          (*(int *)(param_1 + 0x2c2) +
           (short)(param_2 * 2 + (short)*(undefined4 *)(param_1 + 0x2c6) * (param_3 * 2 + 1) + 1) *
           0x14 + 0xb);
}


// ==== .ScanBoardBuilder__5BoardFP5Thingff @ 10082fe0 ====

void .debug::_ScanBoardBuilder__5BoardFP5Thingff
               (undefined8 param_1,double param_2,undefined8 param_3,longlong param_4)

{
  byte bVar1;
  undefined *puVar2;
  short sVar3;
  short sVar4;
  short sVar5;
  short sVar6;
  undefined **ppuVar7;
  int iVar9;
  undefined8 uVar8;
  ushort uVar11;
  undefined4 *puVar10;
  int iVar12;
  int iVar13;
  double extraout_f1;
  double dVar14;
  undefined8 uVar15;
  double dVar16;
  short local_80;
  short local_7e;
  undefined1 auStack_7c [12];
  undefined1 auStack_70 [112];
  
  ppuVar7 = &_toc;
  iVar9 = FUN_1009c618();
  puVar2 = ppuVar7[-0x1c03];
  if (param_4 != 0) {
    dVar16 = extraout_f1;
    uVar8 = _GetController__5ThingFv(param_4);
    uVar11 = _GetOwner__11PieceSpriteFv(param_4);
    _GetPosition__5ThingFP5RwV3d(param_4,auStack_7c);
    _World2Tile(auStack_7c,&local_80,&local_7e);
    sVar3 = local_80 * 2 + -8;
    if (sVar3 < 0) {
      sVar3 = 0;
    }
    sVar4 = local_7e * 2 + -8;
    if (sVar4 < 0) {
      sVar4 = 0;
    }
    sVar5 = local_80 * 2 + 8;
    iVar12 = *(int *)(iVar9 + 0x2c6);
    if (iVar12 <= sVar5) {
      sVar5 = (short)iVar12 + -1;
    }
    sVar6 = local_7e * 2 + 8;
    if (iVar12 <= sVar6) {
      sVar6 = (short)iVar12 + -1;
    }
    for (iVar12 = (int)sVar3; iVar12 <= sVar5; iVar12 = iVar12 + 2) {
      for (iVar13 = (int)sVar4; iVar13 <= sVar6; iVar13 = iVar13 + 2) {
        puVar10 = (undefined4 *)
                  (*(int *)(iVar9 + 0x2c2) + (iVar12 + *(int *)(iVar9 + 0x2c6) * iVar13) * 0x14);
        if (uVar11 == *(byte *)(puVar10 + 2)) {
          bVar1 = *(byte *)((int)puVar10 + 9);
          if ((bVar1 & 4) == 0) {
            if ((bVar1 & 2) == 0) {
              if ((bVar1 & 1) == 0) {
                dVar14 = (double)*(float *)(puVar2 + 4);
              }
              else {
                dVar14 = (double)*(float *)(puVar2 + 0x18);
              }
            }
            else {
              dVar14 = dVar16;
            }
          }
          else {
            dVar14 = param_2;
          }
          if ((double)*(float *)(puVar2 + 4) != dVar14) {
            _GetPosition__5ThingFP5RwV3d(*puVar10,auStack_70);
            dVar14 = (double)_GetDistanceTo(auStack_70,auStack_7c);
            dVar14 = (double)(float)dVar14;
            uVar15 = _AngleToTarget(auStack_7c,auStack_70);
            if (*(float *)(puVar2 + 4) < (float)((double)*(float *)(puVar2 + 0x1c) - dVar14)) {
              _AddObstacle__21RobotWorkerControllerFffs(dVar14,uVar15,uVar8);
            }
          }
        }
      }
    }
  }
  FUN_1009c668();
  return;
}


// ==== .NearHomeTile__5BoardFss @ 10083220 ====

undefined8 .debug::_NearHomeTile__5BoardFss(undefined8 param_1,short param_2,short param_3)

{
  short sVar1;
  short sVar2;
  char cVar3;
  undefined8 uVar4;
  short sVar5;
  short *psVar6;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  
  uVar4 = 0;
  sVar5 = 0;
  psVar6 = (short *)&local_50;
  local_50 = *(undefined4 *)PTR_DAT_100ab3bc;
  local_4c = *(undefined4 *)(PTR_DAT_100ab3bc + 4);
  local_48 = *(undefined4 *)(PTR_DAT_100ab3bc + 8);
  local_44 = *(undefined4 *)(PTR_DAT_100ab3bc + 0xc);
  local_40 = *(undefined4 *)(PTR_DAT_100ab3bc + 0x10);
  local_3c = *(undefined4 *)(PTR_DAT_100ab3bc + 0x14);
  local_38 = *(undefined4 *)(PTR_DAT_100ab3bc + 0x18);
  local_34 = *(undefined4 *)(PTR_DAT_100ab3bc + 0x1c);
  local_30 = *(undefined4 *)(PTR_DAT_100ab3bc + 0x20);
  while( true ) {
    if (8 < sVar5) {
      return uVar4;
    }
    sVar1 = psVar6[1];
    sVar2 = *psVar6;
    cVar3 = _IsTileOnMap__6GroundFss(param_1,param_2 + sVar1,param_3 + sVar2);
    if ((cVar3 != '\0') &&
       (uVar4 = _IsHomeTile__5BoardFss(param_1,param_2 + sVar1,param_3 + sVar2), (short)uVar4 != 0))
    break;
    psVar6 = psVar6 + 2;
    sVar5 = sVar5 + 1;
  }
  return uVar4;
}


// ==== .DamagePost__5BoardFss @ 10083340 ====

void .debug::_DamagePost__5BoardFss(int param_1,short param_2,short param_3)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x2c2) == 0) {
    return;
  }
  iVar1 = *(int *)(param_1 + 0x2c2) + (param_2 * 2 + *(int *)(param_1 + 0x2c6) * param_3 * 2) * 0x14
  ;
  *(byte *)(iVar1 + 9) = *(byte *)(iVar1 + 9) | 4;
  return;
}


// ==== .FindFurthestPost__5BoardFP5ThingUcP5Thing @ 100833b0 ====

int .debug::_FindFurthestPost__5BoardFP5ThingUcP5Thing
              (int param_1,longlong param_2,char param_3,int param_4)

{
  ushort uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  double dVar7;
  double dVar8;
  short local_50;
  short local_4e;
  undefined1 auStack_4c [12];
  undefined1 auStack_40 [64];
  
  dVar8 = (double)*(float *)(PTR_DAT_100ab3c4 + 4);
  iVar6 = 0;
  if (param_2 != 0) {
    uVar1 = _GetOwner__11PieceSpriteFv(param_2);
    _GetPosition__5ThingFP5RwV3d(param_2,auStack_4c);
    _World2Tile(auStack_4c,&local_50,&local_4e);
    for (iVar4 = (short)(local_50 << 1) + -8; iVar4 < (short)(local_50 << 1) + 8; iVar4 = iVar4 + 2)
    {
      for (iVar5 = (short)(local_4e << 1) + -8; iVar5 < (short)(local_4e << 1) + 8;
          iVar5 = iVar5 + 2) {
        if (((-1 < iVar4) && (-1 < iVar5)) && (iVar3 = *(int *)(param_1 + 0x2c6), iVar4 < iVar3)) {
          if (iVar5 < iVar3) {
            iVar3 = iVar4 + iVar3 * iVar5;
            if (param_3 == '\0') {
LAB_10083498:
              if ((param_3 != '\0') ||
                 (piVar2 = (int *)(*(int *)(param_1 + 0x2c2) + iVar3 * 0x14),
                 uVar1 == *(byte *)(piVar2 + 2))) goto LAB_10083514;
            }
            else {
              piVar2 = (int *)(*(int *)(param_1 + 0x2c2) + iVar3 * 0x14);
              if (uVar1 != *(byte *)(piVar2 + 2)) goto LAB_10083498;
            }
            iVar3 = *piVar2;
            if ((iVar3 != 0) && (iVar3 != param_4)) {
              _GetPosition__5ThingFP5RwV3d(iVar3,auStack_40);
              _RwSubtractVector__FP5RwV3dP5RwV3dP5RwV3d(auStack_40,auStack_4c,auStack_40);
              dVar7 = (double)_VectorMagnitude__FP5RwV3d(auStack_40);
              if (dVar8 < (double)(float)dVar7) {
                dVar8 = (double)(float)dVar7;
                iVar6 = iVar3;
              }
            }
          }
        }
LAB_10083514:
      }
    }
  }
  return iVar6;
}


// ==== .RepairPost__5BoardFss @ 100835a0 ====

void .debug::_RepairPost__5BoardFss(int param_1,short param_2,short param_3)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x2c2) == 0) {
    return;
  }
  iVar1 = *(int *)(param_1 + 0x2c2) + (param_2 * 2 + *(int *)(param_1 + 0x2c6) * param_3 * 2) * 0x14
  ;
  *(byte *)(iVar1 + 9) = *(byte *)(iVar1 + 9) & 0xfb;
  return;
}


// ==== .IsPostOnMap__5BoardFss @ 10083610 ====

undefined8 .debug::_IsPostOnMap__5BoardFss(int param_1,short param_2,short param_3)

{
  undefined8 uVar1;
  
  uVar1 = 0;
  if (-1 < param_2) {
    if ((((int)param_2 <= *(int *)(param_1 + 0x280)) && (-1 < param_3)) &&
       ((int)param_3 <= *(int *)(param_1 + 0x280))) {
      uVar1 = 1;
    }
  }
  return uVar1;
}


// ==== .ScanBoardHacker__5BoardFP5Thingffff @ 10083680 ====

void .debug::_ScanBoardHacker__5BoardFP5Thingffff
               (undefined8 param_1,double param_2,double param_3,double param_4,undefined8 param_5,
               longlong param_6)

{
  byte bVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  int iVar5;
  undefined8 uVar4;
  ushort uVar8;
  int iVar6;
  int iVar7;
  char cVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  longlong lVar13;
  longlong lVar14;
  int iVar15;
  double extraout_f1;
  double dVar16;
  undefined8 uVar17;
  double dVar18;
  double dVar19;
  double dVar20;
  double dVar21;
  int local_dc;
  short local_b0;
  short local_ae;
  undefined1 auStack_ac [12];
  undefined1 auStack_a0 [160];
  
  ppuVar3 = &_toc;
  iVar5 = FUN_1009c604();
  puVar2 = ppuVar3[-0x1c03];
  dVar21 = (double)*(float *)(puVar2 + 4);
  iVar12 = 0;
  if (param_6 != 0) {
    dVar18 = extraout_f1;
    uVar4 = _GetController__5ThingFv(param_6);
    uVar8 = _GetOwner__11PieceSpriteFv(param_6);
                    /* VCALL slot 0x3c: AboutGame | BindTexture | ErasePorts | Expand | FrameRect |
                       GetTarget | MakeNetNode | PrivateUseThing */
    iVar6 = FUN_100a3200(uVar4);
    _GetPosition__5ThingFP5RwV3d(param_6,auStack_ac);
    _World2Tile(auStack_ac,&local_b0,&local_ae);
    iVar10 = (short)(local_b0 << 1) + -8;
    dVar20 = (double)(*(float *)(puVar2 + 0x20) * *(float *)(local_dc + 0x537c));
    lVar13 = (longlong)(iVar10 >> 1);
    for (; iVar10 < (short)(local_b0 << 1) + 8; iVar10 = iVar10 + 2) {
      iVar11 = (short)(local_ae << 1) + -8;
      lVar14 = (longlong)(iVar11 >> 1);
      for (; iVar11 < (short)(local_ae << 1) + 8; iVar11 = iVar11 + 2) {
        if ((((-1 < iVar10) && (-1 < iVar11)) && (iVar7 = *(int *)(iVar5 + 0x2c6), iVar10 < iVar7))
           && (iVar11 < iVar7)) {
          iVar15 = (iVar10 + iVar7 * iVar11) * 0x14;
          iVar7 = *(int *)(iVar5 + 0x2c2) + iVar15;
          if (uVar8 != *(byte *)(iVar7 + 8)) {
            bVar1 = *(byte *)(iVar7 + 9);
            if ((bVar1 & 2) == 0) {
              if ((bVar1 & 1) == 0) {
                dVar19 = (double)*(float *)(puVar2 + 4);
              }
              else {
                cVar9 = _OwnedTileAdjacent__5BoardFllUc(iVar5,lVar13,lVar14);
                if (cVar9 == '\0') {
                  dVar19 = param_2;
                }
                else {
                  dVar19 = param_3;
                }
              }
            }
            else {
              dVar19 = dVar18;
            }
            if ((double)*(float *)(puVar2 + 4) != dVar19) {
              if ((bVar1 & 4) != 0) {
                dVar19 = (double)(float)(dVar19 + param_4);
              }
              iVar7 = *(int *)(*(int *)(iVar5 + 0x2c2) + iVar15);
              _GetPosition__5ThingFP5RwV3d(iVar7,auStack_a0);
              dVar16 = (double)_GetDistanceTo(auStack_a0,auStack_ac);
              dVar16 = (double)(float)dVar16;
              uVar17 = _AngleToTarget(auStack_ac,auStack_a0);
              if ((double)*(float *)(puVar2 + 4) != (double)(float)(dVar20 - dVar16)) {
                dVar19 = (double)(float)(dVar19 * (double)(float)(dVar20 - dVar16));
              }
              _AddObstacle__21RobotWorkerControllerFffs(dVar16,uVar17,uVar4);
              if (((iVar6 == 0) && (dVar21 < dVar19)) &&
                 (cVar9 = _IsDirectionSafe__21RobotWorkerControllerFff(dVar16,uVar17,uVar4),
                 cVar9 != '\0')) {
                dVar21 = dVar19;
                iVar12 = iVar7;
              }
            }
          }
        }
        lVar14 = lVar14 + 1;
      }
      lVar13 = lVar13 + 1;
    }
    if ((iVar6 == 0) && (iVar12 != 0)) {
                    /* VCALL slot 0x40: CheckClickedThing | ClickSelf | ComputeMoveRates | DoClick |
                       FindKey | GetBounds | GetNextMessageHeader | GetTextureCoords | RecycleBullet
                       | RemovePorts | SetInterval | SetTarget */
      FUN_100a3200(uVar4,iVar12);
    }
  }
  FUN_1009c654();
  return;
}


// ==== .ForcePlantPost__5BoardFllss @ 10083980 ====

/* WARNING: Removing unreachable block (ram,0x10083ad0) */
/* WARNING: Removing unreachable block (ram,0x10083b54) */

undefined4
.debug::_ForcePlantPost__5BoardFllss(int param_1,int param_2,int param_3,undefined8 param_4)

{
  float fVar1;
  undefined *puVar2;
  undefined4 uVar3;
  undefined **ppuVar4;
  char cVar5;
  undefined1 local_50 [4];
  undefined1 auStack_4c [4];
  float local_48;
  float local_44;
  float local_40;
  
  uVar3 = DAT_100b7720;
  puVar2 = PTR_DAT_100ab3c4;
  ppuVar4 = &_toc;
  if (*(int *)(param_1 + 0x2c2) != 0) {
    if ((*(char *)(*(int *)(param_1 + 0x2c2) +
                   (param_2 * 2 + param_3 * *(int *)(param_1 + 0x2c6) * 2) * 0x14 + 9) == '\0') &&
       (cVar5 = _PostNextToEnemy__5BoardFlls(), cVar5 == '\0')) {
      _TileCorner2World((short)param_2,(short)param_3,&local_48);
      fVar1 = *(float *)(puVar2 + 4);
      if ((fVar1 == local_48) && (fVar1 == local_40)) {
        local_48 = *(float *)(puVar2 + 8);
        local_40 = local_48;
      }
      _GetPostControllerTemplate__13PowerGridGameFs(uVar3,param_4);
      if (*(char *)(ppuVar4 + 0x19bc) == '\0') {
        _Make__5MakerFPP5ThingPP10ControllerssfffP10ControllerP9WorldItem
                  ((double)local_48,(double)local_44,(double)local_40,
                   *(undefined4 *)(param_1 + 0x126),local_50,auStack_4c,0xa4,6);
      }
      else {
        _Make__5MakerFPP5ThingPP10ControllerssfffP10ControllerP9WorldItem
                  ((double)local_48,(double)local_44,(double)local_40,
                   *(undefined4 *)(param_1 + 0x126),local_50,auStack_4c,0xa4,0x24);
      }
    }
    if ((short)param_4 == 1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x6985);
    }
  }
  return 0;
}


// ==== .SetTimedPosts__5BoardFUc @ 10083bd0 ====

void .debug::_SetTimedPosts__5BoardFUc(undefined1 param_1)

{
  DAT_100b8ac0 = param_1;
  return;
}


// ==== .ArePostsTimed__5BoardFv @ 10083c10 ====

undefined1 .debug::_ArePostsTimed__5BoardFv(void)

{
  return DAT_100b8ac0;
}


// ==== .SuckEnergyFromPosts__5BoardFP17PlayerPieceSpriteP5RwV3dss @ 10083c50 ====

longlong .debug::_SuckEnergyFromPosts__5BoardFP17PlayerPieceSpriteP5RwV3dss
                   (int param_1,longlong param_2,undefined8 param_3,short param_4,short param_5)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  ushort uVar7;
  ushort uVar8;
  undefined4 *puVar6;
  char cVar9;
  longlong lVar4;
  undefined8 uVar5;
  int iVar10;
  int iVar11;
  int iVar12;
  longlong lVar13;
  int iVar14;
  longlong lVar15;
  double dVar16;
  undefined8 uVar17;
  double dVar18;
  undefined1 local_60 [4];
  undefined1 auStack_5c [92];
  
  puVar3 = PTR_DAT_100ab3c4;
  iVar10 = 0;
  if ((param_2 != 0) && (DAT_100b77c4 != 0)) {
    uVar7 = _GetOwner__11PieceSpriteFv(param_2);
    uVar8 = _GetColor__11PieceSpriteFv(param_2);
    iVar11 = (short)(param_4 << 1) + -4;
    lVar13 = (longlong)(iVar11 >> 1);
    iVar14 = (short)(param_5 << 1) + -4;
    iVar10 = 0;
    for (; iVar11 <= (short)(param_4 << 1) + 4; iVar11 = iVar11 + 2) {
      lVar15 = (longlong)(iVar14 >> 1);
      for (iVar12 = iVar14; iVar12 <= (short)(param_5 << 1) + 4; iVar12 = iVar12 + 2) {
        if ((((-1 < iVar11) && (-1 < iVar12)) && (iVar1 = *(int *)(param_1 + 0x2c6), iVar11 < iVar1)
            ) && (iVar12 < iVar1)) {
          puVar6 = (undefined4 *)(*(int *)(param_1 + 0x2c2) + (iVar11 + iVar1 * iVar12) * 0x14);
          if (uVar7 == *(byte *)(puVar6 + 2)) {
            uVar2 = *puVar6;
            cVar9 = _OwnedTileAdjacent__5BoardFllUc(param_1,lVar13,lVar15);
            if (cVar9 != '\0') {
              iVar10 = iVar10 + 1;
              _GetPosition__5ThingFP5RwV3d(uVar2,auStack_5c);
              lVar4 = _ThrowSpark__11TrailSpriteFP5RwV3ds(auStack_5c,uVar8 | 0x24);
              if (lVar4 != 0) {
                dVar16 = (double)_GetDistanceTo(auStack_5c,param_3);
                dVar16 = (double)(float)dVar16;
                uVar17 = _AngleToTarget(auStack_5c,param_3);
                dVar18 = (double)(float)(dVar16 * (double)*(float *)(puVar3 + 0x28));
                uVar5 = _GetController__5ThingFv(lVar4);
                _SetTicks__15TrailControllerFs(uVar5,0);
                _RotateToY__5ThingFf(uVar17,lVar4);
                dVar16 = (double)*(float *)(puVar3 + 4);
                _ImpetusTo__5ThingFfffUc(dVar16,dVar16,-dVar18,lVar4);
              }
            }
            _GetObjectID__9GDCObjectFv(uVar2);
            _ProcessHitPostMessage__12GridzNetGameFUcPv(0x5e,local_60);
          }
        }
        lVar15 = lVar15 + 1;
      }
      lVar13 = lVar13 + 1;
    }
  }
  return (longlong)iVar10 * (longlong)iVar10;
}


// ==== .RecyclePost__5BoardFss @ 10083ec0 ====

undefined8 .debug::_RecyclePost__5BoardFss(undefined8 param_1,undefined8 param_2,undefined8 param_3)

{
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  undefined1 local_30 [48];
  
  iVar1 = DAT_100b77c4;
  uVar3 = 0;
  iVar2 = _CanPostBeRecycled__5BoardFss();
  if (iVar2 != 0) {
    uVar3 = 1;
    if (iVar1 == 0) {
      _DestroyPost__5BoardFssUc(param_1,param_2,param_3,0);
    }
    else {
      _GetObjectID__9GDCObjectFv();
      _ProcessHitPostMessage__12GridzNetGameFUcPv(0x5e,local_30);
    }
  }
  return uVar3;
}


// ==== .CanPostBeRecycled__5BoardFss @ 10083f90 ====

int .debug::_CanPostBeRecycled__5BoardFss(int param_1,short param_2,short param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  short sVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = 0;
  if (0 < param_2) {
    if ((((int)param_2 < *(int *)(param_1 + 0x280)) && (0 < param_3)) &&
       ((int)param_3 < *(int *)(param_1 + 0x280))) {
      iVar1 = *(int *)(param_1 + 0x2c2);
      iVar8 = param_2 * 2;
      iVar7 = param_3 * 2;
      if (iVar1 != 0) {
        iVar2 = *(int *)(param_1 + 0x2c6);
        iVar6 = iVar1 + 9;
        iVar3 = (iVar8 + iVar2 * iVar7) * 0x14;
        if ((*(byte *)(iVar6 + iVar3) & 1) != 0) {
          iVar4 = iVar2 * (iVar7 + -1) + iVar8;
          if ((*(byte *)(iVar6 + (iVar4 + -1) * 0x14) & 1) != 0) {
            if ((*(byte *)(iVar6 + (iVar4 + 1) * 0x14) & 1) != 0) {
              iVar8 = iVar2 * (iVar7 + 1) + iVar8;
              if ((((*(byte *)(iVar6 + (iVar8 + 1) * 0x14) & 1) != 0) &&
                  ((*(byte *)(iVar6 + (iVar8 + -1) * 0x14) & 1) != 0)) &&
                 ((iVar9 = *(int *)(iVar1 + iVar3), iVar9 != 0 &&
                  (sVar5 = _GetArmor__11PieceSpriteFv(iVar9), sVar5 != 0x14)))) {
                iVar9 = 0;
              }
            }
          }
        }
      }
    }
  }
  return iVar9;
}


// ==== .IsLocationVisible__5BoardFff @ 100840e0 ====

undefined8 .debug::_IsLocationVisible__5BoardFff(void)

{
  return 1;
}
