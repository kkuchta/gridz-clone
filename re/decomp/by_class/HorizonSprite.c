// ==== .__ct__13HorizonSpriteFv @ 10094360 ====

undefined4 * .debug::___ct__13HorizonSpriteFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__10BackgroundFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1bdc];
  *param_1 = ppuVar3 + 0xd30;
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 1) = 0x9b;
  *(undefined1 *)(param_1 + 10) = 1;
  *(undefined2 *)((int)param_1 + 0x12) = 2;
  *(undefined2 *)((int)param_1 + 0x10a) = 0x21;
  *(undefined2 *)(param_1 + 0x3f) = 9;
  param_1[0x46] = uVar1;
  return param_1;
}


// ==== .__dt__13HorizonSpriteFv @ 10094400 ====

undefined4 * .debug::___dt__13HorizonSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b5890;
    ___dt__10BackgroundFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToScene__13HorizonSpriteFP6Camera @ 10094490 ====

void .debug::_AddToScene__13HorizonSpriteFP6Camera(int param_1,undefined8 param_2)

{
  float fVar1;
  float fVar2;
  uint uVar3;
  short sVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  int local_7c;
  short local_50;
  short local_4e;
  short local_48;
  short local_46;
  short local_44;
  short local_42;
  undefined1 local_40 [64];
  
  if (*(int *)(param_1 + 0xf2) != 0) {
                    /* VCALL slot 0x70: AddObstacleThing | BeginUpdate | ComputeNeeds | GetScene |
                       HandleOptionMenu | SetAnimation */
    uVar5 = FUN_100a3200(param_2);
                    /* VCALL slot 0x48: ChangePointValue | CheckEnergy | CopyFrame | GlobalToLocal |
                       ReadData | SelectPort | SurfaceCheck | ZProcessCommand */
    uVar6 = FUN_100a3200(uVar5,*(undefined2 *)(param_1 + 0xfc));
    *(int *)(param_1 + 0xf8) = (int)uVar6;
    if ((uVar6 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
      FUN_100a3200(uVar6,&local_48);
      fVar1 = *(float *)(param_1 + 0x7c);
      fVar2 = *(float *)(param_1 + 0x80);
      FUN_100a3200(*(undefined4 *)(param_1 + 0xf2),0,&local_50);
      uVar3 = ((int)local_44 - (int)local_48) / 2;
      sVar4 = local_50 + (short)uVar3 +
              (short)(int)(*(float *)(param_1 + 0x118) *
                          (float)((double)CONCAT44(0x43300000,uVar3 ^ 0x80000000) -
                                 **(double **)(local_7c + -0x6f74)));
      if (0 < sVar4) {
        .glue::OffsetRect(&local_50,
                          (*(short *)(param_1 + 0x114) + (short)(int)fVar1) -
                          (short)(((int)(short)(local_4e + (local_42 - local_46)) - (int)local_4e) /
                                 2),(short)(int)fVar2 - (sVar4 - local_50));
        .glue::OffsetRect(local_40,-local_4e,-local_50);
        _CopyTo__9OffScreenFP9OffScreensP4RectP4Rect
                  (*(undefined4 *)(param_1 + 0xf2),*(undefined4 *)(param_1 + 0xf8),
                   *(undefined2 *)(param_1 + 0xf6),local_40,&local_50);
      }
    }
  }
  return;
}


// ==== .Project__13HorizonSpriteFP6Camera @ 100946b0 ====

void .debug::_Project__13HorizonSpriteFP6Camera(int param_1)

{
  float fVar1;
  float fVar2;
  undefined *puVar3;
  int iVar4;
  int iVar5;
  undefined1 auStack_20 [2];
  short local_1e;
  short local_1a;
  
  puVar3 = PTR_DAT_100ab460;
  *(undefined4 *)(param_1 + 0x7c) = *(undefined4 *)(param_1 + 100);
  *(undefined4 *)(param_1 + 0x80) = *(undefined4 *)(param_1 + 0x68);
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x6c);
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
  FUN_100a3200(*(undefined4 *)(param_1 + 0xf2),auStack_20);
  fVar1 = *(float *)(puVar3 + 4);
  iVar5 = (int)local_1a - (int)local_1e;
  iVar4 = iVar5 / 5 + (iVar5 >> 0x1f);
  iVar4 = (0x168 - (int)*(float *)(param_1 + 0x74)) * (iVar5 - (iVar4 - (iVar4 >> 0x1f)));
  *(short *)(param_1 + 0x114) =
       (short)((ulonglong)((longlong)iVar4 * 0xb60b60b7) >> 0x28) -
       ((short)(char)((char)(iVar4 / 0x1680000) + (char)(iVar4 >> 0x1f)) >> 0xf);
  fVar2 = *(float *)(param_1 + 0x70);
  if (fVar2 <= fVar1) {
    if (fVar2 < *(float *)(puVar3 + 8)) {
      fVar2 = *(float *)(puVar3 + 8);
    }
  }
  else {
    fVar2 = fVar1;
  }
  *(float *)(param_1 + 0x118) = fVar2 / *(float *)(puVar3 + 4);
  return;
}


// ==== .BuildAnimationSequence__13HorizonSpriteFs @ 100947e0 ====

void .debug::_BuildAnimationSequence__13HorizonSpriteFs(int param_1)

{
  if (*(int *)(param_1 + 0xf2) != 0) {
    _SetOffScreenType__9OffScreenFUcUcUcUc(*(int *)(param_1 + 0xf2),0,0,1,0);
  }
  return;
}


// ==== .DrawDebugInfo__13HorizonSpriteFP6Window @ 10094860 ====

void .debug::_DrawDebugInfo__13HorizonSpriteFP6Window(int param_1,undefined8 param_2)

{
  undefined4 local_12c;
  undefined1 auStack_110 [272];
  
  _DrawDebugString__6WindowFPc(param_2,s_Horizon_Info__100b5910);
  local_12c = (undefined4)((ulonglong)(double)*(float *)(param_1 + 0x74) >> 0x20);
  FUN_100a05e0(auStack_110,0x100b591e,s_Y_Rotation_100b592a,local_12c,
               (ulonglong)(double)*(float *)(param_1 + 0x74) & 0xffffffff);
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  FUN_100a05e0(auStack_110,s__s____d_100b5935,s_Scroll_Index_100b593d,
               *(undefined2 *)(param_1 + 0x114));
  _DrawDebugString__6WindowFPc(param_2,auStack_110);
  return;
}
