// ==== .__ct__16AbacusControllerFv @ 1007a010 ====

undefined4 * .debug::___ct__16AbacusControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  
  puVar2 = PTR_DAT_100ab394;
  ppuVar3 = &_toc;
  ___ct__10ControllerFv();
  uVar1 = *(undefined4 *)puVar2;
  *param_1 = ppuVar3 + 0x756;
  *(undefined4 *)((int)param_1 + 0x76) = 0;
  *(undefined4 *)((int)param_1 + 0x7a) = 0;
  *(undefined4 *)((int)param_1 + 0x7e) = 0;
  *(undefined4 *)((int)param_1 + 0x82) = uVar1;
  *(undefined4 *)((int)param_1 + 0x86) = uVar1;
  *(undefined4 *)((int)param_1 + 0x8a) = uVar1;
  *(undefined4 *)((int)param_1 + 0x8e) = uVar1;
  *(undefined2 *)((int)param_1 + 0x9e) = 0;
  *(undefined2 *)(param_1 + 0x28) = 0;
  *(undefined2 *)((int)param_1 + 0xa2) = 0;
  *(undefined2 *)(param_1 + 0x29) = 0;
  return param_1;
}


// ==== .__dt__16AbacusControllerFv @ 1007a0c0 ====

undefined4 * .debug::___dt__16AbacusControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4128;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddToken__16AbacusControllerFP5Thing @ 1007a160 ====

void .debug::_AddToken__16AbacusControllerFP5Thing(int param_1,ulonglong param_2)

{
  short sVar1;
  int local_4c;
  
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x7a,10);
  _CreateCollection__14Collection_gdcFPP14Collection_gdcl(param_1 + 0x76,10);
  if ((*(int *)(param_1 + 0x7a) != 0) && ((param_2 & 0xffffffff) != 0)) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
    FUN_100a3200(*(int *)(param_1 + 0x7a),param_2);
    _MoveTo__5ThingFfff((double)*(float *)(param_1 + 0x82),
                        (double)(*(float *)(param_1 + 0x86) -
                                *(float *)(param_1 + 0x8e) *
                                (float)((double)CONCAT44(0x43300000,
                                                         (int)*(short *)(param_1 + 0x9e) ^
                                                         0x80000000) -
                                       **(double **)(local_4c + -0x7040))),
                        (double)*(float *)(*(int *)(local_4c + -0x703c) + 4),param_2);
    _BuildCollisionBox__5ThingFv(param_2);
    sVar1 = *(short *)(param_1 + 0x9e) + 1;
    *(short *)(param_1 + 0x9e) = sVar1;
    *(short *)(param_1 + 0xa6) = sVar1;
    *(short *)(param_1 + 0xa8) = sVar1;
  }
  return;
}


// ==== .ChangeTokenCount__16AbacusControllerFs @ 1007a280 ====

void .debug::_ChangeTokenCount__16AbacusControllerFs(int param_1,short param_2)

{
  if (param_2 < 1) {
    *(short *)(param_1 + 0xa4) = *(short *)(param_1 + 0xa4) - param_2;
    return;
  }
  *(short *)(param_1 + 0xa2) = *(short *)(param_1 + 0xa2) + param_2;
  return;
}


// ==== .PrivateChange__16AbacusControllerFP5Thing @ 1007a2f0 ====

void .debug::_PrivateChange__16AbacusControllerFP5Thing(int param_1,undefined8 param_2)

{
  float fVar1;
  double *pdVar2;
  float fVar3;
  undefined *puVar4;
  undefined **ppuVar5;
  int iVar6;
  int local_6c;
  float local_40;
  float local_3c;
  float local_38;
  
  puVar4 = PTR_DAT_100ab394;
  ppuVar5 = &_toc;
  iVar6 = *(int *)(param_1 + 0x7e);
  if (iVar6 == 0) {
    if (0 < *(short *)(param_1 + 0xa2)) {
      _Get__14Collection_gdcFlPl
                (*(undefined4 *)(param_1 + 0x76),(longlong)*(short *)(param_1 + 0xa0) + -1,
                 param_1 + 0x7e);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x76),(longlong)*(short *)(param_1 + 0xa0) + -1);
      if (*(int *)(param_1 + 0x7e) != 0) {
        *(short *)(param_1 + 0xa0) = *(short *)(param_1 + 0xa0) + -1;
        *(short *)(param_1 + 0xa2) = *(short *)(param_1 + 0xa2) + -1;
        iVar6 = local_6c;
        _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x7e),&local_40);
        pdVar2 = *(double **)(iVar6 + -0x7040);
        *(float *)(param_1 + 0x9a) = local_3c;
        fVar1 = *(float *)(puVar4 + 8);
        fVar3 = *(float *)(param_1 + 0x86) -
                *(float *)(param_1 + 0x8e) *
                (float)((double)CONCAT44(0x43300000,(int)*(short *)(param_1 + 0x9e) ^ 0x80000000) -
                       *pdVar2);
        *(float *)(param_1 + 0x96) = fVar3;
        *(float *)(param_1 + 0x92) = (fVar3 - *(float *)(param_1 + 0x9a)) / fVar1;
      }
    }
    if ((*(int *)(param_1 + 0x7e) == 0) && (0 < *(short *)(param_1 + 0xa4))) {
      _Get__14Collection_gdcFlPl
                (*(undefined4 *)(param_1 + 0x7a),(longlong)*(short *)(param_1 + 0x9e) + -1,
                 param_1 + 0x7e);
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(*(undefined4 *)(param_1 + 0x7a),(longlong)*(short *)(param_1 + 0x9e) + -1);
      if (*(int *)(param_1 + 0x7e) != 0) {
        *(short *)(param_1 + 0x9e) = *(short *)(param_1 + 0x9e) + -1;
        *(short *)(param_1 + 0xa4) = *(short *)(param_1 + 0xa4) + -1;
        _GetPosition__5ThingFP5RwV3d(*(undefined4 *)(param_1 + 0x7e),&local_40);
        pdVar2 = *(double **)(local_6c + -0x7040);
        *(float *)(param_1 + 0x9a) = local_3c;
        fVar1 = *(float *)(puVar4 + 8);
        fVar3 = *(float *)(param_1 + 0x8a) +
                *(float *)(param_1 + 0x8e) *
                (float)((double)CONCAT44(0x43300000,(int)*(short *)(param_1 + 0xa0) ^ 0x80000000) -
                       *pdVar2);
        *(float *)(param_1 + 0x96) = fVar3;
        *(float *)(param_1 + 0x92) = (fVar3 - *(float *)(param_1 + 0x9a)) / fVar1;
      }
    }
  }
  else {
    _GetPosition__5ThingFP5RwV3d(iVar6,&local_40);
    local_3c = local_3c +
               (float)((double)CONCAT44(0x43300000,ppuVar5[0x19a3]) -
                      *(double *)(ppuVar5[-0x1c10] + 8)) * *(float *)(param_1 + 0x92);
    if (*(float *)puVar4 <= *(float *)(param_1 + 0x92)) {
      fVar1 = *(float *)(param_1 + 0x96);
      if (fVar1 <= local_3c) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x7a),iVar6);
        *(short *)(param_1 + 0x9e) = *(short *)(param_1 + 0x9e) + 1;
        *(undefined4 *)(param_1 + 0x7e) = 0;
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200(DAT_100b7724,0x6983);
        local_3c = fVar1;
        if (*(short *)(param_1 + 0xa8) < *(short *)(param_1 + 0x9e)) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(iVar6,0x7d2);
        }
        else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(iVar6,0x7d1);
        }
      }
    }
    else {
      fVar1 = *(float *)(param_1 + 0x96);
      if (local_3c <= fVar1) {
                    /* VCALL slot 0x18: Add | CheckClumpClick | CreateNewDataFile | DrawDebugInfo |
                       GetFrameRect | InitMessageHandlers | Invalidate | OpenSocket | Render | Reset
                       | SendAddPlayer | StopSoundEffects | WriteSavedGameData */
        FUN_100a3200(*(undefined4 *)(param_1 + 0x76),iVar6);
        *(short *)(param_1 + 0xa0) = *(short *)(param_1 + 0xa0) + 1;
        *(undefined4 *)(param_1 + 0x7e) = 0;
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200(DAT_100b7724,0x6983);
        local_3c = fVar1;
        if (*(short *)(param_1 + 0xa8) < *(short *)(param_1 + 0xa0)) {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(iVar6,0x7d2);
        }
        else {
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
          FUN_100a3200(iVar6,0x7d1);
        }
      }
    }
    _MoveTo__5ThingFfff((double)local_40,(double)local_3c,(double)local_38,iVar6);
  }
  _PrivateChange__10ControllerFP5Thing(param_1,param_2);
  return;
}


// ==== .SetAbacusPosition__16AbacusControllerFfff @ 1007a6d0 ====

void .debug::_SetAbacusPosition__16AbacusControllerFfff
               (double param_1,double param_2,double param_3,int param_4)

{
  *(float *)(param_4 + 0x82) = (float)param_1;
  *(float *)(param_4 + 0x86) = (float)param_2;
  *(float *)(param_4 + 0x8a) = (float)(param_2 - param_3);
  return;
}


// ==== .SetTokenHeight__16AbacusControllerFf @ 1007a720 ====

void .debug::_SetTokenHeight__16AbacusControllerFf(double param_1,int param_2)

{
  *(float *)(param_2 + 0x8e) = (float)param_1;
  return;
}


// ==== .MakeObject__16AbacusControllerFP9WorldItem @ 1007a760 ====

longlong .debug::_MakeObject__16AbacusControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xaa);
  if (lVar1 != 0) {
    ___ct__16AbacusControllerFv();
  }
  return lVar1;
}


// ==== .SetActiveTokens__16AbacusControllerFs @ 1007a7e0 ====

void .debug::_SetActiveTokens__16AbacusControllerFs(int param_1,undefined2 param_2)

{
  *(undefined2 *)(param_1 + 0xa8) = param_2;
  return;
}
