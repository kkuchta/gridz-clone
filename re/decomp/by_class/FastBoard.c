// ==== .__ct__9FastBoardFv @ 10084120 ====

int * .debug::___ct__9FastBoardFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__5BoardFv();
  *param_1 = (int)(ppuVar1 + 0x994);
  *(undefined4 *)((int)param_1 + 0x3c6) = 0;
  param_1[0xf5] = 0;
  *(undefined2 *)(param_1 + 0xf7) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x3de) = 0xffff;
  *(undefined2 *)(param_1 + 0xf6) = 0;
  *(undefined2 *)((int)param_1 + 0x3da) = 0;
  *(undefined1 *)((int)param_1 + 0x3d2) = 1;
  return param_1;
}


// ==== .__dt__9FastBoardFv @ 100841b0 ====

undefined4 * .debug::___dt__9FastBoardFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s_Tile_Texture_Is_Nil_Error_Gettin_100b49e7 + 0x39;
    if (*(int *)((int)param_1 + 0x3c6) != 0) {
      _DisposePtrAlign();
    }
    ___dt__5BoardFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .InitFromFile__9FastBoardFPcP5MakerP10SpriteGame @ 10084260 ====

void .debug::_InitFromFile__9FastBoardFPcP5MakerP10SpriteGame(int param_1)

{
  uint uVar1;
  int iVar2;
  undefined2 uVar3;
  uint local_3c;
  
  _InitFromFile__5BoardFPcP5MakerP10SpriteGame();
  if (*(short **)(param_1 + 0x118) != (short *)0x0) {
    iVar2 = 1 << ((int)**(short **)(param_1 + 0x118) & 0x3fU);
    iVar2 = _NewPtrAlign(((longlong)iVar2 * (longlong)iVar2 & 0x3ffffffU) << 6);
    *(int *)(param_1 + 0x3c6) = iVar2;
    if (iVar2 == 0) {
      uVar3 = .glue::MemError();
      _ErrorTerminate(uVar3,(ulonglong)local_3c + 0x2708);
    }
    *(short *)(param_1 + 0x3d8) = (short)(4 << ((int)**(short **)(param_1 + 0x118) & 0x3fU));
    *(short *)(param_1 + 0x3da) = (short)(4 << ((int)**(short **)(param_1 + 0x118) & 0x3fU));
    uVar1 = 1 << ((int)**(short **)(param_1 + 0x118) & 0x3fU);
    *(uint *)(param_1 + 0x3ca) = uVar1 << 3;
    *(uint *)(param_1 + 0x3ce) = (uVar1 & 0x1fffffff) << 2;
    _BuildRectangleOffsets__9FastBoardFv(param_1);
  }
  return;
}


// ==== .UpdateBoardBuffer__9FastBoardFP6Camera @ 10084370 ====

void .debug::_UpdateBoardBuffer__9FastBoardFP6Camera(int param_1)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  short sVar5;
  short sVar6;
  undefined8 uVar7;
  short sVar11;
  short sVar12;
  char cVar13;
  int iVar9;
  undefined8 uVar8;
  undefined4 uVar10;
  short sVar14;
  int iVar15;
  short sVar16;
  short sVar17;
  uint uVar18;
  uint uVar19;
  short local_60;
  short local_5e;
  undefined1 local_5c [4];
  int local_58;
  undefined1 local_54 [84];
  
  if ((*(int *)(param_1 + 0x118) != 0) && (*(int *)(param_1 + 0x2c2) != 0)) {
    if (*(int *)(param_1 + 0x12e) != 0) {
      iVar4 = *(int *)(param_1 + 0x280);
      _Get__14Collection_gdcFlPl(*(int *)(param_1 + 0x12e),6,local_5c);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
      uVar7 = FUN_100a3200();
      _World2Tile(local_54,&local_60,&local_5e);
      if (local_60 < 0) {
        local_60 = 0;
      }
      else if (DAT_100b7740 <= local_60) {
        local_60 = (short)DAT_100b7740 + -1;
      }
      if (local_5e < 0) {
        local_5e = 0;
      }
      else if (DAT_100b7740 <= local_5e) {
        local_5e = (short)DAT_100b7740 + -1;
      }
      if (*(short *)(param_1 + 0x3dc) == -1) {
        *(short *)(param_1 + 0x3dc) = local_60;
        *(short *)(param_1 + 0x3de) = local_5e;
      }
      sVar11 = local_60 - *(short *)(param_1 + 0x3dc);
      sVar5 = local_5e - *(short *)(param_1 + 0x3de);
      *(short *)(param_1 + 0x3dc) = local_60;
      *(short *)(param_1 + 0x3de) = local_5e;
      *(short *)(param_1 + 0x3d8) =
           *(short *)(param_1 + 0x3d8) +
           (short)((int)sVar11 << ((int)**(short **)(param_1 + 0x118) & 0x3fU));
      *(short *)(param_1 + 0x3da) =
           *(short *)(param_1 + 0x3da) +
           (short)((int)sVar5 << ((int)**(short **)(param_1 + 0x118) & 0x3fU));
      local_60 = local_60 + -3;
      sVar14 = local_5e + -7;
      sVar1 = **(short **)(param_1 + 0x118);
      uVar3 = *(ushort *)(param_1 + 0x3da);
      uVar18 = ((int)(uint)*(ushort *)(param_1 + 0x3d8) >> ((int)sVar1 & 0x3fU) & 0xffffU) - 4;
      if (sVar11 < 0) {
        sVar11 = -sVar11;
        sVar12 = 8;
      }
      else if (sVar11 < 1) {
        sVar11 = 0;
        sVar12 = 8;
      }
      else {
        sVar12 = 8 - sVar11;
        sVar11 = 0;
      }
      if (sVar5 < 0) {
        sVar5 = -sVar5;
        sVar6 = 8;
      }
      else if (sVar5 < 1) {
        sVar5 = 0;
        sVar6 = 8;
      }
      else {
        sVar6 = 8 - sVar5;
        sVar5 = 0;
      }
      cVar13 = _GetTimePassed__10ControllerFv();
      for (sVar16 = 0; sVar16 < 8; sVar16 = sVar16 + 1) {
        uVar18 = uVar18 & 7;
        local_5e = sVar14;
        uVar19 = ((int)(uint)uVar3 >> ((int)sVar1 & 0x3fU) & 0xffffU) - 6;
        for (sVar17 = 0; sVar17 < 8; sVar17 = sVar17 + 1) {
          uVar19 = uVar19 & 7;
          if (local_60 < 0) {
LAB_1008479c:
            if ((((*(char *)(param_1 + 0x3d2) != '\0') || (sVar16 < sVar11)) || (sVar12 <= sVar16))
               || ((sVar17 < sVar5 || (sVar6 <= sVar17)))) {
              sVar2 = **(short **)(param_1 + 0x118);
              iVar9 = 1 << ((int)sVar2 & 0x3fU);
              _PixMapCopy8((*(short **)(param_1 + 0x118))[2],uVar7,iVar9,iVar9,
                           *(undefined4 *)(param_1 + 0x3ca),
                           (ulonglong)(uVar19 << (sVar2 * 2 + 3U & 0x3f)) +
                           (ulonglong)*(uint *)(param_1 + 0x3c6) +
                           (ulonglong)(uVar18 << ((int)sVar2 & 0x3fU)));
            }
          }
          else {
            if (iVar4 <= local_60) goto LAB_1008479c;
            if (local_5e < 0) goto LAB_1008479c;
            if (iVar4 <= local_5e) goto LAB_1008479c;
            iVar15 = (local_60 * 2 + *(int *)(param_1 + 0x2c6) * (local_5e * 2 + 1) + 1) * 0x14;
            iVar9 = *(int *)(param_1 + 0x2c2) + iVar15;
            if (*(char *)(iVar9 + 0x10) != '\0') {
              if (*(char *)(iVar9 + 0x13) < '\x01') {
                *(undefined1 *)(iVar9 + 0x13) =
                     *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0x12);
                _Get__14Collection_gdcFlPl
                          (*(undefined4 *)(param_1 + 0x12e),*(char *)(iVar9 + 0x10),&local_58);
                if (local_58 != 0) {
                  iVar9 = *(int *)(param_1 + 0x2c2) + iVar15;
                  if (*(char *)(iVar9 + 0xf) == '\0') {
                    uVar8 = _NextFrameNumber__10MultiWorldFs(local_58,*(undefined1 *)(iVar9 + 0x11))
                    ;
                  }
                  else {
                    uVar8 = _PreviousFrameNumber__10MultiWorldFs
                                      (local_58,*(undefined1 *)(iVar9 + 0x11));
                  }
                  _GetAnimWorldFromFrame__10MultiWorldFs(local_58,uVar8);
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
                  uVar10 = FUN_100a3200();
                  *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar15 + 4) = uVar10;
                  *(char *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0x11) = (char)uVar8;
                  *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0xc) = 1;
                }
              }
              *(char *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0x13) =
                   *(char *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0x13) - cVar13;
            }
            if (((*(char *)(param_1 + 0x3d2) != '\0') ||
                (*(char *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0xc) != '\0')) ||
               ((sVar16 < sVar11 || (((sVar12 <= sVar16 || (sVar17 < sVar5)) || (sVar6 <= sVar17))))
               )) {
              sVar2 = **(short **)(param_1 + 0x118);
              iVar9 = 1 << ((int)sVar2 & 0x3fU);
              _PixMapCopy8((*(short **)(param_1 + 0x118))[2],
                           *(undefined4 *)(*(int *)(param_1 + 0x2c2) + iVar15 + 4),iVar9,iVar9,
                           *(undefined4 *)(param_1 + 0x3ca),
                           (ulonglong)(uVar19 << (sVar2 * 2 + 3U & 0x3f)) +
                           (ulonglong)*(uint *)(param_1 + 0x3c6) +
                           (ulonglong)(uVar18 << ((int)sVar2 & 0x3fU)));
              *(undefined1 *)(*(int *)(param_1 + 0x2c2) + iVar15 + 0xc) = 0;
            }
          }
          uVar19 = uVar19 + 1;
          local_5e = local_5e + 1;
        }
        local_60 = local_60 + 1;
        uVar18 = uVar18 + 1;
      }
      *(undefined1 *)(param_1 + 0x3d2) = 0;
    }
  }
  return;
}


// ==== .AddToScene__9FastBoardFP6Camera @ 100848d0 ====

void .debug::_AddToScene__9FastBoardFP6Camera(int param_1,longlong param_2)

{
  longlong lVar1;
  int iVar3;
  undefined8 uVar2;
  
  if (param_2 != 0) {
    _GetPosition__5ThingFP5RwV3d(param_2,param_1 + 0x32c);
    _GetRotation__5ThingFP5RwV3d(param_2,param_1 + 0x338);
    _UpdateBoardBuffer__9FastBoardFP6Camera(param_1,param_2);
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
    lVar1 = FUN_100a3200(param_2);
    if (lVar1 != 0) {
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
      iVar3 = FUN_100a3200(lVar1,*(undefined2 *)(param_1 + 0xfc));
      if (iVar3 != 0) {
        uVar2 = _GetGrafPort__9OffScreenFv();
        _DrawBoardTilesBB(uVar2,param_1 + 0x32c,*(undefined4 *)(param_1 + 0x3d4),
                          *(undefined4 *)(param_1 + 0x3c6),10,*(undefined1 *)(param_1 + 0x2be));
      }
      _DrawMap__5BoardFP9HalfScene(param_1,lVar1);
    }
  }
  return;
}


// ==== .BuildRectangleOffsets__9FastBoardFv @ 100849e0 ====

void .debug::_BuildRectangleOffsets__9FastBoardFv(int param_1)

{
  longlong lVar1;
  ulonglong uVar2;
  uint uVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  ulonglong uVar8;
  
  _CreateClippingOffsetsBuffer__9FastBoardFv();
  lVar1 = 0;
  uVar3 = *(uint *)(param_1 + 0x3ca) >> 1;
  uVar2 = (ulonglong)uVar3 & 0xffff;
  if ((uVar3 & 0xffff) != 0) {
    uVar3 = (uint)uVar2;
    if (8 < uVar3) {
      uVar8 = (uVar2 - 1 & 0xffffffff) >> 3;
      lVar4 = uVar2 << 2;
      if (0 < (int)(uVar3 - 8)) {
        do {
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 - lVar1 & 0xffffffff) << 2) + -4)
               = 0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)lVar4) = 0x17a0000;
          *(undefined4 *)
           (*(int *)(param_1 + 0x3d4) + (int)((uVar2 - (lVar1 + 1) & 0xffffffff) << 2) + -4) =
               0x17a0000;
          lVar7 = lVar1 + 5;
          lVar5 = lVar1 + 6;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar1 + 1 & 0xffffffff) << 2))
               = 0x17a0000;
          lVar6 = lVar1 + 7;
          *(undefined4 *)
           (*(int *)(param_1 + 0x3d4) + (int)((uVar2 - (lVar1 + 2) & 0xffffffff) << 2) + -4) =
               0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar1 + 2 & 0xffffffff) << 2))
               = 0x17a0000;
          *(undefined4 *)
           (*(int *)(param_1 + 0x3d4) + (int)((uVar2 - (lVar1 + 3) & 0xffffffff) << 2) + -4) =
               0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar1 + 3 & 0xffffffff) << 2))
               = 0x17a0000;
          *(undefined4 *)
           (*(int *)(param_1 + 0x3d4) + (int)((uVar2 - (lVar1 + 4) & 0xffffffff) << 2) + -4) =
               0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar1 + 4 & 0xffffffff) << 2))
               = 0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 - lVar7 & 0xffffffff) << 2) + -4)
               = 0x17a0000;
          lVar4 = lVar4 + 0x20;
          lVar1 = lVar1 + 8;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar7 & 0xffffffff) << 2)) =
               0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 - lVar5 & 0xffffffff) << 2) + -4)
               = 0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar5 & 0xffffffff) << 2)) =
               0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 - lVar6 & 0xffffffff) << 2) + -4)
               = 0x17a0000;
          *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 + lVar6 & 0xffffffff) << 2)) =
               0x17a0000;
          uVar8 = uVar8 - 1;
        } while (uVar8 != 0);
      }
    }
    lVar4 = uVar2 - lVar1;
    lVar5 = (uVar2 + lVar1 & 0x3fffffff) << 2;
    if ((int)lVar1 < (int)uVar3) {
      do {
        *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)((uVar2 - lVar1 & 0xffffffff) << 2) + -4) =
             0x17a0000;
        lVar1 = lVar1 + 1;
        *(undefined4 *)(*(int *)(param_1 + 0x3d4) + (int)lVar5) = 0x17a0000;
        lVar5 = lVar5 + 4;
        lVar4 = lVar4 + -1;
      } while (lVar4 != 0);
    }
  }
  return;
}


// ==== .CreateClippingOffsetsBuffer__9FastBoardFv @ 10084c20 ====

void .debug::_CreateClippingOffsetsBuffer__9FastBoardFv(int param_1)

{
  int iVar1;
  undefined2 uVar2;
  uint local_3c;
  
  if (*(int *)(param_1 + 0x3d4) == 0) {
    iVar1 = _NewPtrAlign(*(int *)(param_1 + 0x3ca) << 2);
    *(int *)(param_1 + 0x3d4) = iVar1;
    if (iVar1 == 0) {
      uVar2 = .glue::MemError();
      _ErrorTerminate(uVar2,(ulonglong)local_3c + 0x2722);
    }
  }
  return;
}


// ==== .IsLocationVisible__9FastBoardFff @ 10084cd0 ====

undefined8 .debug::_IsLocationVisible__9FastBoardFff(double param_1,double param_2,int param_3)

{
  float fVar1;
  short sVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  undefined8 uVar9;
  double dVar10;
  
  uVar9 = 0;
  fVar1 = (float)((double)*(float *)(param_3 + 0x334) - param_2);
  if (*(float *)PTR_DAT_100ab3cc <= fVar1) {
    dVar10 = (double)(fVar1 / DAT_100b774c);
    iVar7 = .glue::X2Fix((double)((float)((double)*(float *)(param_3 + 0x32c) - param_1) /
                                 DAT_100b774c));
    iVar8 = .glue::X2Fix(dVar10);
    sVar2 = **(short **)(param_3 + 0x118);
    iVar3 = 2 << ((int)sVar2 & 0x3fU);
    uVar5 = iVar8 >> (0x10U - (int)sVar2 & 0x3f);
    if ((uVar5 < (uint)(*(int *)(param_3 + 0x3ce) + iVar3)) &&
       (uVar4 = iVar7 << ((int)sVar2 & 0x3fU), uVar6 = (int)uVar4 >> 0x1f,
       (int)(((uVar6 ^ uVar4) - uVar6) + 0x80000) <
       *(int *)(*(int *)(param_3 + 0x3d4) + ((*(int *)(param_3 + 0x3ce) + uVar5) - iVar3) * 4))) {
      uVar9 = 1;
    }
  }
  return uVar9;
}
