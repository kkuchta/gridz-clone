// ==== .__ct__4AreaFv @ 100886c0 ====

undefined4 * .debug::___ct__4AreaFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  
  puVar2 = PTR_DAT_100ab404;
  ppuVar3 = &_toc;
  ___ct__9GDCObjectFv();
  uVar1 = *(undefined4 *)puVar2;
  *param_1 = ppuVar3 + 0xab9;
  param_1[3] = 0;
  param_1[4] = uVar1;
  param_1[5] = uVar1;
  param_1[6] = uVar1;
  param_1[7] = uVar1;
  *(undefined2 *)(param_1 + 8) = 0;
  return param_1;
}


// ==== .__dt__4AreaFv @ 10088750 ====

undefined4 * .debug::___dt__4AreaFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4eb4;
    _DisposeAreas__4AreaFv();
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeAreas__4AreaFffffs @ 100887e0 ====

void .debug::_MakeAreas__4AreaFffffs
               (double param_1,double param_2,double param_3,double param_4,int param_5)

{
  double *pdVar1;
  undefined **ppuVar2;
  ulonglong uVar3;
  short in_r8;
  int iVar4;
  double dVar5;
  double dVar6;
  
  ppuVar2 = &_toc;
  dVar6 = (double)(float)(param_2 - param_1);
  if ((((double)*(float *)(param_5 + 0x10) != dVar6) ||
      (*(float *)(param_5 + 0x14) != (float)(param_4 - param_3))) ||
     (*(short *)(param_5 + 0x20) != in_r8)) {
    _DisposeAreas__4AreaFv(param_5);
    if (in_r8 < 1) {
      _ErrorTerminate(0,&DAT_100b4ef3);
    }
    else {
      _CreateAreaCollection__4AreaFl(param_5,(longlong)(int)in_r8 * (longlong)(int)in_r8);
      if (*(int *)(param_5 + 0xc) != 0) {
        pdVar1 = (double *)ppuVar2[-0x1bf5];
        *(short *)(param_5 + 0x20) = in_r8;
        dVar5 = *pdVar1;
        *(float *)(param_5 + 0x10) = (float)dVar6;
        *(float *)(param_5 + 0x14) = (float)(param_4 - param_3);
        *(float *)(param_5 + 0x18) =
             (float)(dVar6 / (double)(float)((double)CONCAT44(0x43300000,(int)in_r8 ^ 0x80000000) -
                                            dVar5));
        *(float *)(param_5 + 0x1c) =
             *(float *)(param_5 + 0x14) /
             (float)((double)CONCAT44(0x43300000,(int)*(short *)(param_5 + 0x20) ^ 0x80000000) -
                    dVar5);
        for (iVar4 = 0; iVar4 < (int)*(short *)(param_5 + 0x20) * (int)*(short *)(param_5 + 0x20);
            iVar4 = iVar4 + 1) {
          uVar3 = FUN_1009c350(0x1c);
          if (uVar3 != 0) {
            ___ct__14Collection_gdcFv();
          }
          if ((uVar3 & 0xffffffff) == 0) {
            _ErrorTerminate(0,&DAT_100b4ec8);
          }
          else {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
            FUN_100a3200(uVar3,0x19);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
            FUN_100a3200(*(undefined4 *)(param_5 + 0xc),uVar3);
          }
        }
      }
    }
  }
  return;
}


// ==== .DisposeAreas__4AreaFv @ 100889d0 ====

void .debug::_DisposeAreas__4AreaFv(int param_1)

{
  if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
    FUN_100a3200(*(int *)(param_1 + 0xc),PTR_PTR_100aa8e0,0);
    if (*(int *)(param_1 + 0xc) != 0) {
                    /* VCALL slot 0x8: __dt */
      FUN_100a3200(*(int *)(param_1 + 0xc),1);
    }
    *(undefined4 *)(param_1 + 0xc) = 0;
  }
  return;
}


// ==== .RemoveThing__4AreaFP5Thing @ 10088a70 ====

void .debug::_RemoveThing__4AreaFP5Thing(int param_1,undefined8 param_2)

{
  undefined **ppuVar1;
  int iVar2;
  int local_20;
  uint local_1c;
  undefined4 local_18 [6];
  
  ppuVar1 = &_toc;
  if (*(int *)(param_1 + 0xc) != 0) {
    _GetAreaIndex__5ThingFPlPl(param_2,&local_20,&local_1c);
    if (local_20 != -1) {
      _Get__14Collection_gdcFlPl
                (*(undefined4 *)(param_1 + 0xc),
                 (ulonglong)local_1c +
                 (longlong)local_20 * (longlong)(int)*(short *)(param_1 + 0x20),local_18);
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
      iVar2 = FUN_100a3200(local_18[0],ppuVar1[-0x1e49],param_2);
      if (iVar2 != -1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200();
      }
      _SetAreaIndex__5ThingFll(param_2,0xffffffffffffffff,0xffffffffffffffff);
    }
  }
  return;
}


// ==== .ChangeAreas__4AreaFP5Thing @ 10088b70 ====

void .debug::_ChangeAreas__4AreaFP5Thing(int param_1,undefined8 param_2)

{
  uint uVar1;
  uint uVar2;
  float fVar3;
  short sVar4;
  undefined *puVar5;
  undefined **ppuVar6;
  int iVar7;
  longlong lVar8;
  longlong lVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  undefined1 local_50 [4];
  int local_4c;
  uint local_48;
  float local_44 [2];
  float local_3c;
  
  puVar5 = PTR_DAT_100ab404;
  ppuVar6 = &_toc;
  _GetPosition__5ThingFP5RwV3d(param_2,local_44);
  uVar1 = (uint)(local_44[0] / *(float *)(param_1 + 0x18));
  uVar2 = (uint)(local_3c / *(float *)(param_1 + 0x1c));
  uVar10 = (ulonglong)uVar1;
  uVar11 = (ulonglong)uVar2;
  if ((int)uVar1 < 0) {
    uVar10 = 0;
  }
  if ((int)uVar2 < 0) {
    uVar11 = 0;
  }
  sVar4 = *(short *)(param_1 + 0x20);
  if ((int)sVar4 <= (int)uVar10) {
    uVar10 = (longlong)sVar4 - 1;
  }
  if ((int)sVar4 <= (int)uVar11) {
    uVar11 = (longlong)sVar4 - 1;
  }
  lVar9 = uVar11 + (longlong)(int)uVar10 * (longlong)(int)sVar4;
  _GetAreaIndex__5ThingFPlPl(param_2,&local_4c,&local_48);
  if (local_4c == -1) {
    fVar3 = *(float *)puVar5;
    if ((fVar3 != local_44[0]) || (fVar3 != local_3c)) {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xc),lVar9,local_50);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
      FUN_100a3200(0,param_2);
      _SetAreaIndex__5ThingFll(param_2,uVar10,uVar11);
    }
  }
  else {
    lVar8 = (ulonglong)local_48 + (longlong)local_4c * (longlong)(int)*(short *)(param_1 + 0x20);
    if ((int)lVar8 != (int)lVar9) {
      _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xc),lVar8,local_50);
                    /* VCALL slot 0x34: BuildCourse | DrawString | FindIndex | MakeOffScreen |
                       Project | RenderImage | Shutdown | SoundDistance */
      iVar7 = FUN_100a3200(0,ppuVar6[-0x1e49],param_2);
      if (iVar7 != -1) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200();
      }
      fVar3 = *(float *)puVar5;
      if ((fVar3 != local_44[0]) || (fVar3 != local_3c)) {
        _Get__14Collection_gdcFlPl(*(undefined4 *)(param_1 + 0xc),lVar9,local_50);
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(0,param_2);
        _SetAreaIndex__5ThingFll(param_2,uVar10,uVar11);
      }
    }
  }
  return;
}


// ==== .CheckCollisions__4AreaFP5Thing @ 10088da0 ====

void .debug::_CheckCollisions__4AreaFP5Thing(int param_1,undefined8 param_2)

{
  short sVar1;
  undefined *puVar2;
  longlong lVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint local_30;
  uint local_2c;
  undefined1 local_28 [40];
  
  puVar2 = PTR_PTR_100aa8f4;
  if (*(int *)(param_1 + 0xc) != 0) {
    _GetAreaIndex__5ThingFPlPl(param_2,&local_30,&local_2c);
    if (local_30 != 0xffffffff) {
      lVar3 = (ulonglong)local_30 - 1;
      iVar6 = local_30 + 1;
      uVar5 = local_2c - 1;
      iVar4 = local_2c + 1;
      if (lVar3 < 0) {
        lVar3 = 0;
      }
      if ((int)uVar5 < 0) {
        uVar5 = 0;
      }
      sVar1 = *(short *)(param_1 + 0x20);
      if (sVar1 <= iVar6) {
        iVar6 = sVar1 + -1;
      }
      if (sVar1 <= iVar4) {
        iVar4 = sVar1 + -1;
      }
      for (local_30 = (uint)lVar3; (int)local_30 <= iVar6; local_30 = local_30 + 1) {
        for (local_2c = uVar5; (int)local_2c <= iVar4; local_2c = local_2c + 1) {
          if (DAT_100b771c == 0) {
            return;
          }
          _Get__14Collection_gdcFlPl
                    (*(undefined4 *)(param_1 + 0xc),
                     (ulonglong)local_2c +
                     (longlong)(int)local_30 * (longlong)(int)*(short *)(param_1 + 0x20),local_28);
                    /* VCALL slot 0x2c: AddToScene | ApplyDamage | BuildBeacons | Do |
                       DrawNumberAsString | EndRenderFrame | FlattenPort | OpenResourceFork |
                       StartListening */
          FUN_100a3200(0,puVar2,param_2);
        }
      }
    }
  }
  return;
}


// ==== .CreateAreaCollection__4AreaFl @ 10088f10 ====

void .debug::_CreateAreaCollection__4AreaFl(int param_1,undefined8 param_2)

{
  ulonglong uVar1;
  
  uVar1 = FUN_1009c350(0x1c);
  if (uVar1 != 0) {
    ___ct__14Collection_gdcFv();
  }
  *(int *)(param_1 + 0xc) = (int)uVar1;
  if ((uVar1 & 0xffffffff) != 0) {
                    /* VCALL slot 0x14: BuildSelfNode | CloseFile | CreateNewFile | GetPortRect |
                       ICollection | IGame | IScene | IWindow | Init | JoinGame | PrivateChange |
                       StartSoundSystem */
    FUN_100a3200(uVar1,param_2);
  }
  return;
}
