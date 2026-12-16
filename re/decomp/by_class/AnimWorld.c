// ==== .__ct__9AnimWorldFv @ 10056e60 ====

int * .debug::___ct__9AnimWorldFv(int *param_1)

{
  int iVar1;
  int iVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab230;
  ppuVar4 = &_toc;
  ___ct__8OffWorldFv();
  iVar1 = *(int *)puVar3;
  *param_1 = (int)(ppuVar4 + 0x2c);
  iVar2 = *(int *)(puVar3 + 4);
  *(undefined2 *)(param_1 + 1) = 0x7f;
  *(undefined2 *)((int)param_1 + 0x96) = 0xffff;
  *(undefined2 *)(param_1 + 0x26) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x9a) = 0xffff;
  *(undefined2 *)(param_1 + 0x27) = 0xffff;
  *(undefined2 *)((int)param_1 + 0x9e) = 5;
  param_1[0x28] = iVar1;
  param_1[0x2a] = iVar2;
  .glue::SetPt(param_1 + 0x29,0,0);
  return param_1;
}


// ==== .__dt__9AnimWorldFv @ 10056f20 ====

undefined4 * .debug::___dt__9AnimWorldFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2480;
    ___dt__8OffWorldFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .IOffScreen__9AnimWorldFPcssUc @ 10056fb0 ====

undefined8
.debug::_IOffScreen__9AnimWorldFPcssUc
          (int param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5)

{
  undefined4 uVar1;
  bool bVar2;
  undefined *puVar3;
  undefined **ppuVar5;
  uint uVar6;
  ulonglong uVar4;
  short *psVar8;
  short sVar10;
  undefined4 *puVar9;
  undefined8 uVar7;
  short unaff_r22;
  short unaff_r23;
  short unaff_r24;
  short unaff_r25;
  short unaff_r26;
  short unaff_r28;
  short unaff_r29;
  double in_f31;
  uint local_19c;
  undefined1 auStack_170 [368];
  
  puVar3 = PTR_DAT_100ab230;
  ppuVar5 = &_toc;
  psVar8 = (short *)0x0;
  bVar2 = false;
  FUN_100a0700(auStack_170,param_2);
  _c2pstr(auStack_170);
  _SavePort__9OffScreenFv();
  if (DAT_100b7c60 != 0) {
    psVar8 = (short *)_GetPatch__5QuiltFUlUlPUcUcPUl(DAT_100b7c60,0x23496d67,1000,auStack_170,0,0);
  }
  if (psVar8 == (short *)0x0) {
    sVar10 = _OpenImageFile__9OffScreenFPc(param_1,param_2);
    if (sVar10 == 0) {
      puVar9 = (undefined4 *).glue::GetResource(0x23496d67,1000);
      if (puVar9 != (undefined4 *)0x0) {
        bVar2 = true;
        .glue::HLock();
        uVar6 = local_19c;
        if (DAT_100b7c60 != 0) {
          _AddPatch__5QuiltFUlUlPUcPvUl(DAT_100b7c60,0x23496d67,1000,auStack_170,*puVar9,0x12);
        }
        psVar8 = (short *)*puVar9;
        unaff_r23 = psVar8[1];
        unaff_r22 = *psVar8;
        unaff_r24 = psVar8[2];
        unaff_r25 = psVar8[3];
        unaff_r26 = psVar8[4];
        unaff_r28 = psVar8[7];
        unaff_r29 = psVar8[8];
        in_f31 = (double)((float)((double)CONCAT44(0x43300000,
                                                   (int)*(uint *)(psVar8 + 5) >> 0x10 ^ 0x80000000)
                                 - **(double **)(uVar6 - 0x71a8)) +
                         (float)((double)CONCAT44(0x43300000,
                                                  *(uint *)(psVar8 + 5) & 0xffff ^ 0x80000000) -
                                **(double **)(uVar6 - 0x71a8)) / *(float *)(puVar3 + 8));
        if ((1 < unaff_r23) && (DAT_100b87b0 != '\0')) {
          param_5 = 1;
          in_f31 = (double)(float)(in_f31 * (double)*(float *)(puVar3 + 0xc));
        }
        .glue::HPurge(puVar9);
        .glue::HUnlock(puVar9);
        .glue::ReleaseResource(puVar9);
      }
      _CloseImageFile__9OffScreenFv(param_1);
    }
  }
  else {
    bVar2 = true;
    unaff_r23 = psVar8[1];
    unaff_r22 = *psVar8;
    unaff_r24 = psVar8[2];
    unaff_r25 = psVar8[3];
    unaff_r26 = psVar8[4];
    unaff_r28 = psVar8[7];
    unaff_r29 = psVar8[8];
    in_f31 = (double)((float)((double)CONCAT44(0x43300000,
                                               (int)*(uint *)(psVar8 + 5) >> 0x10 ^ 0x80000000) -
                             *(double *)ppuVar5[-0x1c6a]) +
                     (float)((double)CONCAT44(0x43300000,*(uint *)(psVar8 + 5) & 0xffff ^ 0x80000000
                                             ) - *(double *)ppuVar5[-0x1c6a]) /
                     *(float *)(puVar3 + 8));
    if ((1 < unaff_r23) && (DAT_100b87b0 != '\0')) {
      param_5 = 1;
      in_f31 = (double)(float)(in_f31 * (double)*(float *)(puVar3 + 0xc));
    }
    _ReleasePatch__5QuiltFPv(DAT_100b7c60,psVar8);
  }
  uVar7 = FUN_100a3200(param_1,param_2,param_3,param_4,param_5);
  uVar4 = (ulonglong)local_19c;
  if (bVar2) {
    if ((short)param_4 == 0) {
      *(short *)(param_1 + 0x96) = unaff_r22;
      *(short *)(param_1 + 0x98) = unaff_r23;
      *(short *)(param_1 + 0x9a) = unaff_r24;
      *(short *)(param_1 + 0x9c) = unaff_r25;
      *(short *)(param_1 + 0x9e) = unaff_r26;
      *(short *)(param_1 + 0xa4) = unaff_r28;
      *(short *)(param_1 + 0xa6) = unaff_r29;
      *(float *)(param_1 + 0xa0) = (float)in_f31;
      if ((int)*(short *)(param_1 + 0x5c) != (int)unaff_r25 * (int)unaff_r22 * (int)unaff_r24) {
        _ErrorTerminate(0,uVar4 + 0x108);
        local_19c = (uint)uVar4;
      }
      *(float *)(param_1 + 0xa8) =
           *(float *)(puVar3 + 4) /
           (float)((double)CONCAT44(0x43300000,(int)*(short *)(param_1 + 0x98) ^ 0x80000000) -
                  **(double **)(local_19c - 0x71a8));
    }
    else {
      uVar1 = *(undefined4 *)(puVar3 + 4);
      *(undefined2 *)(param_1 + 0x96) = 1;
      *(undefined2 *)(param_1 + 0x98) = 1;
      *(undefined2 *)(param_1 + 0x9a) = 1;
      *(short *)(param_1 + 0x9c) = (short)param_4;
      *(short *)(param_1 + 0x9e) = unaff_r26;
      *(short *)(param_1 + 0xa4) = unaff_r28;
      *(short *)(param_1 + 0xa6) = unaff_r29;
      *(float *)(param_1 + 0xa0) = (float)in_f31;
      *(undefined4 *)(param_1 + 0xa8) = uVar1;
    }
  }
  _RestorePort__9OffScreenFv();
  return uVar7;
}


// ==== .GetAnimWorld__9AnimWorldFPc @ 10057360 ====

ulonglong .debug::_GetAnimWorld__9AnimWorldFPc(undefined8 param_1)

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
  
  sStack_14a = (short)*(undefined8 *)PTR_DAT_100ab224;
  sStack_14c = (short)((ulonglong)*(undefined8 *)PTR_DAT_100ab224 >> 0x10);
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
      _ErrorTerminate(0,&DAT_100b2511);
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
    uVar3 = FUN_100a06e0(&DAT_100b2506);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
    FUN_100a3200(DAT_100b7d90,&DAT_100b2506,uVar3,local_150,1);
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
      uVar3 = FUN_100a06e0(s_Bad_Frame_Count_In_Image_FileLoa_100b24d9 + 0x1d);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
      FUN_100a3200(DAT_100b7d90,s_Bad_Frame_Count_In_Image_FileLoa_100b24d9 + 0x1d,uVar3,local_150,1
                  );
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
      FUN_100a3200();
      _RestorePort__9OffScreenFv();
    }
    uVar2 = FUN_1009c350(0xac);
    if (uVar2 != 0) {
      ___ct__9AnimWorldFv();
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
        FUN_100a0700(auStack_130,s_I_think_we_are_short_on_memoryFi_100b2512 + 0x1e);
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
    uVar3 = FUN_100a06e0(s_Found__100b24ff);
                    /* VCALL slot 0xac: GetTileTypeFromPosition | SetInitialSoundSet | TextBox */
    FUN_100a3200(DAT_100b7d90,s_Found__100b24ff,uVar3,local_150,1);
                    /* VCALL slot 0x7c: BuildCurrentViewMatrix | DrawAGLTexture | RestoreColors |
                       ScanBoard | UpdateNetwork */
    FUN_100a3200();
    _RestorePort__9OffScreenFv();
  }
  return uVar2;
}


// ==== .ChangeFrame__9AnimWorldFPsfsPUcPUc @ 10057830 ====

void .debug::_ChangeFrame__9AnimWorldFPsfsPUcPUc
               (double param_1,int param_2,short *param_3,undefined8 param_4,short param_5,
               undefined1 *param_6,undefined1 *param_7)

{
  short sVar1;
  short sVar2;
  longlong lVar3;
  short sVar4;
  int iVar5;
  
  if (*(short *)(param_2 + 0x5c) == 1) {
    *param_3 = 0;
  }
  else {
    sVar4 = (short)(int)(*(float *)(PTR_DAT_100ab230 + 0x10) +
                        (float)(param_1 / (double)*(float *)(param_2 + 0xa8)));
    lVar3 = (longlong)sVar4;
    if (lVar3 < 0) {
      if (sVar4 < 0) {
        lVar3 = -lVar3;
      }
      sVar2 = *(short *)(param_2 + 0x98);
      sVar4 = (sVar2 - ((short)lVar3 - (short)((int)lVar3 / (int)sVar2) * sVar2)) + -1;
    }
    else {
      sVar2 = *(short *)(param_2 + 0x98);
      if (sVar2 <= sVar4) {
        sVar4 = sVar4 - (sVar4 / sVar2) * sVar2;
      }
    }
    if (param_5 < 0) {
      iVar5 = (int)param_5;
      if (param_5 < 0) {
        iVar5 = -(int)param_5;
      }
      sVar1 = *(short *)(param_2 + 0x9a);
      param_5 = (sVar1 - ((short)iVar5 - (short)(iVar5 / (int)sVar1) * sVar1)) + -1;
    }
    else {
      sVar1 = *(short *)(param_2 + 0x9a);
      if (sVar1 <= param_5) {
        param_5 = param_5 - (param_5 / sVar1) * sVar1;
      }
    }
    sVar1 = *(short *)(param_2 + 0x96);
    if ((int)sVar1 < (int)sVar2) {
      iVar5 = (sVar1 + -1) * 2;
      if (sVar2 == iVar5) {
        if (sVar4 < sVar1) {
          *param_6 = 0;
        }
        else {
          sVar4 = sVar2 - sVar4;
          *param_6 = 1;
        }
      }
      else if ((int)sVar4 < (sVar1 + -1) * 3) {
        if (sVar4 < iVar5) {
          if ((int)sVar1 <= (int)sVar4) {
            sVar4 = (short)((int)(((longlong)sVar2 & 0xffffffffU) >> 0x1f) + (int)sVar2 >> 1) -
                    sVar4;
            *param_6 = 1;
          }
        }
        else {
          sVar4 = sVar4 - (short)iVar5;
        }
      }
      else {
        sVar4 = sVar2 - sVar4;
        *param_6 = 1;
      }
    }
    *param_7 = 0;
    *param_3 = sVar4 + param_5 * *(short *)(param_2 + 0x96) +
                       *(short *)(param_2 + 0x9a) * *param_3 * *(short *)(param_2 + 0x96);
  }
  return;
}


// ==== .ChangeFrame__9AnimWorldFPsfsPUcPUcUl @ 10057a40 ====

void .debug::_ChangeFrame__9AnimWorldFPsfsPUcPUcUl(int param_1,short *param_2)

{
  short sVar1;
  uint in_r9;
  
  sVar1 = *(short *)(param_1 + 0x9c);
  if (sVar1 < 2) {
    *param_2 = 0;
  }
  else {
    in_r9 = in_r9 >> ((int)*(short *)(param_1 + 0x9e) & 0x3fU);
    *param_2 = (short)in_r9 - (short)(in_r9 / (uint)(int)sVar1) * sVar1;
  }
  _ChangeFrame__9AnimWorldFPsfsPUcPUc();
  return;
}


// ==== .DrawFrame__9AnimWorldFP11SpriteScenessfsUcUcs5PointP4Rect @ 10057ad0 ====

/* WARNING: Removing unreachable block (ram,0x10057c3c) */

void .debug::_DrawFrame__9AnimWorldFP11SpriteScenessfsUcUcs5PointP4Rect
               (double param_1,int param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5,
               undefined8 param_6,undefined8 param_7,char param_8)

{
  int iVar1;
  int iVar2;
  ushort uVar3;
  ushort uVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  ushort in_stack_0000003a;
  short sStack0000003c;
  short sStack0000003e;
  short *in_stack_00000040;
  int local_ac;
  
  dVar7 = (double)(float)(param_1 / (double)*(float *)(param_2 + 0xa0));
  sStack0000003e =
       sStack0000003e +
       (short)(int)((double)(float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(param_2 + 0xa6) ^ 0x80000000) -
                                   *(double *)PTR_DAT_100ab228) / dVar7);
  sStack0000003c =
       sStack0000003c +
       (short)(int)((double)(float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(param_2 + 0xa4) ^ 0x80000000) -
                                   *(double *)PTR_DAT_100ab228) / dVar7);
  FUN_100a3200(param_2,param_7,in_stack_00000040);
  uVar4 = in_stack_0000003a & 3;
  iVar1 = (int)((double)(float)((double)CONCAT44(0x43300000,
                                                 (int)in_stack_00000040[3] -
                                                 (int)in_stack_00000040[1] ^ 0x80000000) -
                               **(double **)(local_ac + -0x71a8)) / dVar7);
  uVar3 = (ushort)(iVar1 >> 0x1f);
  iVar2 = (int)((double)(float)((double)CONCAT44(0x43300000,
                                                 (int)in_stack_00000040[2] - (int)*in_stack_00000040
                                                 ^ 0x80000000) - **(double **)(local_ac + -0x71a8))
               / dVar7);
  sVar5 = (uVar3 ^ (ushort)iVar1) - uVar3;
  uVar3 = (ushort)(iVar2 >> 0x1f);
  sVar6 = (uVar3 ^ (ushort)iVar2) - uVar3;
  if (uVar4 == 1) {
    in_stack_00000040[1] =
         sStack0000003e - (short)((int)(((longlong)sVar5 & 0xffffffffU) >> 0x1f) + (int)sVar5 >> 1);
  }
  else if (uVar4 == 0) {
    in_stack_00000040[1] = sStack0000003e;
  }
  else if (uVar4 < 3) {
    in_stack_00000040[1] = sStack0000003e - sVar5;
  }
  in_stack_0000003a = in_stack_0000003a & 0x30;
  in_stack_00000040[3] = in_stack_00000040[1] + sVar5;
  if (in_stack_0000003a == 0x10) {
    *in_stack_00000040 =
         sStack0000003c - (short)((int)(((longlong)sVar6 & 0xffffffffU) >> 0x1f) + (int)sVar6 >> 1);
  }
  else if (in_stack_0000003a < 0x10) {
    if (in_stack_0000003a == 0) {
      *in_stack_00000040 = sStack0000003c;
    }
  }
  else if (in_stack_0000003a == 0x20) {
    *in_stack_00000040 = sStack0000003c - sVar6;
  }
  in_stack_00000040[2] = *in_stack_00000040 + sVar6;
  if (param_8 != '\0') {
    sVar5 = in_stack_00000040[3];
    in_stack_00000040[3] = in_stack_00000040[1];
    in_stack_00000040[1] = sVar5;
  }
  FUN_100a3200(param_3,param_2,param_5,param_7,param_4,in_stack_00000040,0);
  return;
}


// ==== .CopyFrame__9AnimWorldFP9OffScreensfsUcUcs5PointP4Rect @ 10057d90 ====

/* WARNING: Removing unreachable block (ram,0x10057ef8) */

void .debug::_CopyFrame__9AnimWorldFP9OffScreensfsUcUcs5PointP4Rect
               (double param_1,int param_2,undefined8 param_3,undefined8 param_4,undefined8 param_5,
               undefined8 param_6,char param_7,undefined8 param_8,uint param_9)

{
  int iVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  short sStack00000038;
  short sStack0000003a;
  short *in_stack_0000003c;
  int local_ac;
  
  dVar7 = (double)(float)(param_1 / (double)*(float *)(param_2 + 0xa0));
  sStack0000003a =
       sStack0000003a +
       (short)(int)((double)(float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(param_2 + 0xa6) ^ 0x80000000) -
                                   *(double *)PTR_DAT_100ab228) / dVar7);
  sStack00000038 =
       sStack00000038 +
       (short)(int)((double)(float)((double)CONCAT44(0x43300000,
                                                     (int)*(short *)(param_2 + 0xa4) ^ 0x80000000) -
                                   *(double *)PTR_DAT_100ab228) / dVar7);
  FUN_100a3200(param_2,param_6,in_stack_0000003c);
  iVar1 = (int)((double)(float)((double)CONCAT44(0x43300000,
                                                 (int)in_stack_0000003c[3] -
                                                 (int)in_stack_0000003c[1] ^ 0x80000000) -
                               **(double **)(local_ac + -0x71a8)) / dVar7);
  uVar3 = (ushort)(iVar1 >> 0x1f);
  iVar2 = (int)((double)(float)((double)CONCAT44(0x43300000,
                                                 (int)in_stack_0000003c[2] - (int)*in_stack_0000003c
                                                 ^ 0x80000000) - **(double **)(local_ac + -0x71a8))
               / dVar7);
  sVar5 = (uVar3 ^ (ushort)iVar1) - uVar3;
  uVar3 = (ushort)(iVar2 >> 0x1f);
  sVar6 = (uVar3 ^ (ushort)iVar2) - uVar3;
  if ((param_9 & 3) == 1) {
    in_stack_0000003c[1] =
         sStack0000003a - (short)((int)(((longlong)sVar5 & 0xffffffffU) >> 0x1f) + (int)sVar5 >> 1);
  }
  else if ((param_9 & 3) == 0) {
    in_stack_0000003c[1] = sStack0000003a;
  }
  else if ((param_9 & 3) < 3) {
    in_stack_0000003c[1] = sStack0000003a - sVar5;
  }
  uVar4 = param_9 & 0x30;
  in_stack_0000003c[3] = in_stack_0000003c[1] + sVar5;
  if (uVar4 == 0x10) {
    *in_stack_0000003c =
         sStack00000038 - (short)((int)(((longlong)sVar6 & 0xffffffffU) >> 0x1f) + (int)sVar6 >> 1);
  }
  else if (uVar4 < 0x10) {
    if ((param_9 & 0x30) == 0) {
      *in_stack_0000003c = sStack00000038;
    }
  }
  else if (uVar4 == 0x20) {
    *in_stack_0000003c = sStack00000038 - sVar6;
  }
  in_stack_0000003c[2] = *in_stack_0000003c + sVar6;
  if (param_7 != '\0') {
    sVar5 = in_stack_0000003c[3];
    in_stack_0000003c[3] = in_stack_0000003c[1];
    in_stack_0000003c[1] = sVar5;
  }
  _CopyTo__9OffScreenFP9OffScreensP4RectsUcP9OffScreen
            (param_2,param_3,param_4,in_stack_0000003c,param_6,0,param_3);
  return;
}


// ==== .DrawFrame__9AnimWorldFP9OffScreensfsUcUcs5PointP4Rect @ 10058040 ====

/* WARNING: Removing unreachable block (ram,0x100581ac) */

void .debug::_DrawFrame__9AnimWorldFP9OffScreensfsUcUcs5PointP4Rect
               (double param_1,int param_2,longlong param_3,undefined8 param_4,undefined8 param_5,
               undefined8 param_6,char param_7,undefined8 param_8,uint param_9)

{
  int iVar1;
  int iVar2;
  ushort uVar3;
  uint uVar4;
  short sVar5;
  short sVar6;
  double dVar7;
  short sStack00000038;
  short sStack0000003a;
  short *in_stack_0000003c;
  int local_ac;
  
  if (param_3 != 0) {
    dVar7 = (double)(float)(param_1 / (double)*(float *)(param_2 + 0xa0));
    sStack0000003a =
         sStack0000003a +
         (short)(int)((double)(float)((double)CONCAT44(0x43300000,
                                                       (int)*(short *)(param_2 + 0xa6) ^ 0x80000000)
                                     - *(double *)PTR_DAT_100ab228) / dVar7);
    sStack00000038 =
         sStack00000038 +
         (short)(int)((double)(float)((double)CONCAT44(0x43300000,
                                                       (int)*(short *)(param_2 + 0xa4) ^ 0x80000000)
                                     - *(double *)PTR_DAT_100ab228) / dVar7);
    FUN_100a3200(param_2,param_6,in_stack_0000003c);
    iVar1 = (int)((double)(float)((double)CONCAT44(0x43300000,
                                                   (int)in_stack_0000003c[3] -
                                                   (int)in_stack_0000003c[1] ^ 0x80000000) -
                                 **(double **)(local_ac + -0x71a8)) / dVar7);
    uVar3 = (ushort)(iVar1 >> 0x1f);
    iVar2 = (int)((double)(float)((double)CONCAT44(0x43300000,
                                                   (int)in_stack_0000003c[2] -
                                                   (int)*in_stack_0000003c ^ 0x80000000) -
                                 **(double **)(local_ac + -0x71a8)) / dVar7);
    sVar5 = (uVar3 ^ (ushort)iVar1) - uVar3;
    uVar3 = (ushort)(iVar2 >> 0x1f);
    sVar6 = (uVar3 ^ (ushort)iVar2) - uVar3;
    if ((param_9 & 3) == 1) {
      in_stack_0000003c[1] =
           sStack0000003a -
           (short)((int)(((longlong)sVar5 & 0xffffffffU) >> 0x1f) + (int)sVar5 >> 1);
    }
    else if ((param_9 & 3) == 0) {
      in_stack_0000003c[1] = sStack0000003a;
    }
    else if ((param_9 & 3) < 3) {
      in_stack_0000003c[1] = sStack0000003a - sVar5;
    }
    uVar4 = param_9 & 0x30;
    in_stack_0000003c[3] = in_stack_0000003c[1] + sVar5;
    if (uVar4 == 0x10) {
      *in_stack_0000003c =
           sStack00000038 -
           (short)((int)(((longlong)sVar6 & 0xffffffffU) >> 0x1f) + (int)sVar6 >> 1);
    }
    else if (uVar4 < 0x10) {
      if ((param_9 & 0x30) == 0) {
        *in_stack_0000003c = sStack00000038;
      }
    }
    else if (uVar4 == 0x20) {
      *in_stack_0000003c = sStack00000038 - sVar6;
    }
    in_stack_0000003c[2] = *in_stack_0000003c + sVar6;
    if (param_7 != '\0') {
      sVar5 = in_stack_0000003c[3];
      in_stack_0000003c[3] = in_stack_0000003c[1];
      in_stack_0000003c[1] = sVar5;
    }
    _CopyTo__9OffScreenFP9OffScreensP4Rects(param_2,param_3,param_4,in_stack_0000003c,param_6);
  }
  return;
}


// ==== .TrimPICTs__9AnimWorldFP6FSSpec @ 100582e0 ====

undefined8 .debug::_TrimPICTs__9AnimWorldFP6FSSpec(int param_1,undefined8 param_2)

{
  short sVar1;
  short sVar2;
  undefined2 *puVar3;
  undefined8 uVar4;
  undefined4 *puVar8;
  undefined2 uVar9;
  undefined8 uVar5;
  undefined8 uVar6;
  longlong lVar7;
  short sVar10;
  short sVar11;
  undefined2 *puVar12;
  short sVar13;
  undefined1 local_70 [8];
  undefined1 local_68 [8];
  undefined1 local_60 [8];
  undefined1 local_58 [88];
  
  if ((0 < *(short *)(param_1 + 0x5c)) &&
     (uVar4 = .glue::FSpOpenResFile(param_2,3), (short)uVar4 != -1)) {
    puVar8 = (undefined4 *)
             .glue::NewHandle(((longlong)*(short *)(param_1 + 0x5c) + 1U & 0x3fffffff) << 2);
    if (puVar8 == (undefined4 *)0x0) {
      uVar9 = .glue::MemError();
      _ErrorTerminate(uVar9,&DAT_100b253f);
    }
    .glue::HLock(puVar8);
    puVar3 = (undefined2 *)*puVar8;
    for (sVar10 = 0; sVar10 < *(short *)(param_1 + 0x5c); sVar10 = sVar10 + 1) {
      puVar3[1] = 0;
      *puVar3 = 0;
    }
                    /* VCALL slot 0xa0: SetTexture | TestBullets | Use */
    FUN_100a3200();
    sVar10 = *(short *)(param_1 + 0x62);
    sVar11 = 0;
    sVar1 = *(short *)(param_1 + 100);
    sVar2 = *(short *)(param_1 + 0x66);
    puVar3[*(short *)(param_1 + 0x5c) * 2 + 1] = *(short *)(param_1 + 0x68) - sVar1;
    puVar3[*(short *)(param_1 + 0x5c) * 2] = sVar2 - sVar10;
    puVar12 = puVar3;
    for (sVar13 = 0; sVar13 < *(short *)(param_1 + 0x5c); sVar13 = sVar13 + 1) {
      _FindMinRect__8OffWorldFP4Rect(param_1,local_68);
      if (sVar11 < sVar2) {
        sVar11 = sVar2;
      }
      .glue::OffsetRect(local_68,sVar1,sVar10);
      puVar12[1] = 0;
      *puVar12 = 0;
      .glue::OffsetRect(local_60,-sVar1,-sVar10);
      uVar5 = .glue::OpenCPicture(local_58);
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
      FUN_100a3200();
      uVar6 = .glue::GetWindowPort();
      _RecordPictrure__9AnimWorldFP13OpaqueGrafPtrsP4RectP4Rect(param_1,uVar6,0,local_60,local_68);
      .glue::ClosePicture();
      lVar7 = .glue::GetResource(0x50494354,sVar13 + 1000);
      if (lVar7 != 0) {
        .glue::HUnlock();
        .glue::HPurge(lVar7);
        .glue::RemoveResource(lVar7);
      }
      .glue::AddResource(uVar5,0x50494354,sVar13 + 1000,
                         s_Point_List_Cannot_Be_Allocated_100b2540 + 0x1e);
      .glue::OffsetRect(local_70,0,sVar2 - sVar10);
      puVar12 = puVar12 + 2;
    }
    puVar3[*(short *)(param_1 + 0x5c) * 2] = sVar11;
    lVar7 = .glue::GetResource(0x504e5423,1000);
    if (lVar7 != 0) {
      .glue::HUnlock();
      .glue::HPurge(lVar7);
      .glue::RemoveResource(lVar7);
    }
    .glue::AddResource(puVar8,0x504e5423,1000,&DAT_100b255f);
    .glue::CloseResFile(uVar4);
  }
  return 0;
}


// ==== .NewAnimWorld__9AnimWorldFPcssUc @ 100586a0 ====

ulonglong .debug::_NewAnimWorld__9AnimWorldFPcssUc
                    (undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong uVar1;
  short sVar2;
  undefined2 uVar3;
  undefined1 auStack_120 [288];
  
  uVar1 = FUN_1009c350(0xac);
  if (uVar1 != 0) {
    ___ct__9AnimWorldFv();
  }
  if ((uVar1 & 0xffffffff) == 0) {
    uVar3 = .glue::MemError();
    _ErrorTerminate(uVar3,s_Offsets_AnimWorld_Could_Not_Be_A_100b2560 + 7);
  }
  else {
    sVar2 = _IOffScreen__9AnimWorldFPcssUc(uVar1,param_1,param_2,param_3,param_4);
    if (sVar2 != 0) {
      FUN_100a0700(auStack_120,s_I_think_we_are_short_on_memoryFi_100b2512 + 0x1e);
      FUN_100a0770(auStack_120,param_1);
      _c2pstr(auStack_120);
      _ErrorTerminate(sVar2,auStack_120);
      if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
        FUN_100a3200(uVar1,1);
      }
      uVar1 = 0;
    }
  }
  return uVar1;
}


// ==== .RecordPictrure__9AnimWorldFP13OpaqueGrafPtrsP4RectP4Rect @ 100587d0 ====

void .debug::_RecordPictrure__9AnimWorldFP13OpaqueGrafPtrsP4RectP4Rect
               (int param_1,undefined8 param_2,ulonglong param_3,short *param_4)

{
  undefined4 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  undefined1 local_50 [8];
  undefined1 local_48 [8];
  undefined1 auStack_40 [8];
  undefined1 auStack_38 [8];
  undefined1 local_30 [8];
  undefined1 local_28 [40];
  
  uVar1 = *(undefined4 *)(param_1 + 0xc);
  if ((param_4[3] != param_4[1]) && (param_4[2] != *param_4)) {
    .glue::GetBackColor(auStack_40);
    .glue::GetForeColor(auStack_38);
    .glue::RGBBackColor(local_30);
    .glue::RGBForeColor(local_28);
    uVar2 = .glue::GetPortBitMapForCopyBits(param_2);
    uVar3 = .glue::GetPortBitMapForCopyBits(uVar1);
    .glue::CopyBits(uVar3,uVar2,local_50,local_48,param_3 & 0x7f,0);
    .glue::RGBBackColor(auStack_40);
    .glue::RGBForeColor(auStack_38);
  }
  return;
}


// ==== .PrivateIOffScreen__9AnimWorldFPcssUc @ 10058970 ====

void .debug::_PrivateIOffScreen__9AnimWorldFPcssUc(void)

{
  _IOffScreen__9OffScreenFPcssUc();
  return;
}


// ==== .IOffScreen__9AnimWorldFP4Rect @ 100589d0 ====

void .debug::_IOffScreen__9AnimWorldFP4Rect(int param_1,undefined2 *param_2)

{
  short sVar1;
  
  sVar1 = _IOffScreen__9OffScreenFP4Rect();
  if (sVar1 == 0) {
    *(undefined2 *)(param_1 + 0x62) = *param_2;
    *(undefined2 *)(param_1 + 100) = param_2[1];
    *(undefined2 *)(param_1 + 0x66) = param_2[2];
    *(undefined2 *)(param_1 + 0x68) = param_2[3];
    *(undefined2 *)(param_1 + 0x6a) = *param_2;
    *(undefined2 *)(param_1 + 0x6c) = param_2[1];
    *(undefined2 *)(param_1 + 0x6e) = param_2[2];
    *(undefined2 *)(param_1 + 0x70) = param_2[3];
    *(undefined2 *)(param_1 + 0x9c) = 1;
    *(undefined2 *)(param_1 + 0x98) = 1;
    *(undefined2 *)(param_1 + 0x9a) = 1;
    *(undefined2 *)(param_1 + 0x96) = 1;
  }
  return;
}


// ==== .RemoveAnimWorld__9AnimWorldFPc @ 10058aa0 ====

void .debug::_RemoveAnimWorld__9AnimWorldFPc(undefined8 param_1)

{
  undefined *puVar1;
  ulonglong uVar2;
  undefined8 uVar3;
  
  puVar1 = PTR_PTR_100aada8;
                    /* VCALL slot 0x30: BuildCheckPoints | ChangeFrame | CloseResourceFork |
                       DrawString | EraseToColor | Find | StopListening | UseWindow |
                       WriteController */
  uVar2 = FUN_100a3200(DAT_100b884c,PTR_PTR_100aada8,param_1);
  if (uVar2 != 0) {
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
    uVar3 = FUN_100a3200(DAT_100b884c,puVar1,param_1);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
    FUN_100a3200(DAT_100b884c,uVar3);
    if ((uVar2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(uVar2,1);
    }
  }
  return;
}


// ==== .ReadyFrame__9AnimWorldFs @ 10058ba0 ====

undefined8 .debug::_ReadyFrame__9AnimWorldFs(void)

{
  return 0;
}


// ==== .GetAnimRate__9AnimWorldFv @ 10058be0 ====

undefined2 .debug::_GetAnimRate__9AnimWorldFv(int param_1)

{
  return *(undefined2 *)(param_1 + 0x9e);
}
