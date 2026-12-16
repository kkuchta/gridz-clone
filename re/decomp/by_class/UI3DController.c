// ==== .__ct__14UI3DControllerFv @ 10073540 ====

undefined4 * .debug::___ct__14UI3DControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined *puVar3;
  undefined **ppuVar4;
  
  puVar3 = PTR_DAT_100ab338;
  ppuVar4 = &_toc;
  ___ct__16UISpinControllerFv();
  uVar1 = *(undefined4 *)puVar3;
  *param_1 = ppuVar4 + 0x5e2;
  uVar2 = *(undefined4 *)(puVar3 + 4);
  *(undefined2 *)(param_1 + 1) = 100;
  *(undefined1 *)((int)param_1 + 0x76) = 0;
  *(undefined1 *)((int)param_1 + 0x77) = 0;
  *(undefined1 *)(param_1 + 0x1e) = 0;
  *(undefined4 *)((int)param_1 + 0x7a) = uVar1;
  *(undefined4 *)((int)param_1 + 0x7e) = uVar2;
  *(undefined4 *)((int)param_1 + 0x82) = uVar1;
  *(undefined1 *)((int)param_1 + 0x86) = 0;
  *(undefined1 *)((int)param_1 + 0x87) = 0;
  *(undefined1 *)(param_1 + 0x22) = 0;
  return param_1;
}


// ==== .__dt__14UI3DControllerFv @ 100735f0 ====

undefined4 * .debug::___dt__14UI3DControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3b58;
    ___dt__16UISpinControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__14UI3DControllerFP5Thing @ 10073680 ====

undefined8 .debug::_PrivateChange__14UI3DControllerFP5Thing(undefined8 param_1,undefined8 param_2)

{
  float local_20;
  float local_1c;
  float local_18 [6];
  
  _PrivateChange__16UISpinControllerFP5Thing();
  FUN_100a3200(param_1,param_2,&local_20,&local_1c,local_18);
  _MoveBy__5ThingFfffUc((double)local_20,(double)local_1c,(double)local_18[0],param_2);
  return 1;
}


// ==== .ComputeMoveRates__14UI3DControllerFP5ThingPfPfPf @ 10073740 ====

void .debug::_ComputeMoveRates__14UI3DControllerFP5ThingPfPfPf
               (int param_1,undefined8 param_2,float *param_3,float *param_4,float *param_5)

{
  float fVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  undefined *puVar5;
  char *pcVar6;
  
  puVar5 = PTR_DAT_100ab338;
  pcVar6 = (char *)_GetCurrentKeyboardSnapShot();
  fVar1 = *(float *)(puVar5 + 8);
  *param_3 = fVar1;
  *param_4 = fVar1;
  *param_5 = fVar1;
  fVar1 = *(float *)(param_1 + 0x7a);
  fVar2 = *(float *)(param_1 + 0x7e);
  fVar3 = *(float *)(param_1 + 0x82);
  if ((pcVar6[7] & 1U) != 0) {
    fVar4 = *(float *)(puVar5 + 0xc);
    fVar1 = fVar1 * fVar4;
    fVar2 = fVar2 * fVar4;
    fVar3 = fVar3 * fVar4;
  }
  if (((byte)pcVar6[7] >> 1 & 1) != 0) {
    fVar4 = *(float *)(puVar5 + 0xc);
    fVar1 = fVar1 * fVar4;
    fVar2 = fVar2 * fVar4;
    fVar3 = fVar3 * fVar4;
  }
  if (((int)(uint)(byte)pcVar6[(int)(uint)bRam100b77a6 >> 3] >> (bRam100b77a6 & 7) & 1U) == 0) {
    if (((int)(uint)(byte)pcVar6[(int)(uint)bRam100b77a2 >> 3] >> (bRam100b77a2 & 7) & 1U) != 0) {
      *param_3 = -fVar1;
    }
  }
  else {
    *param_3 = fVar1;
  }
  if (*(char *)(param_1 + 0x87) != '\0') {
    if (((byte)pcVar6[1] >> 4 & 1) == 0) {
      if (*pcVar6 < '\0') {
        *param_4 = -fVar2;
      }
    }
    else {
      *param_4 = fVar2;
    }
  }
  if (((int)(uint)(byte)pcVar6[(int)(uint)bRam100b77a4 >> 3] >> (bRam100b77a4 & 7) & 1U) == 0) {
    if (((int)(uint)(byte)pcVar6[(int)(uint)bRam100b77a3 >> 3] >> (bRam100b77a3 & 7) & 1U) != 0) {
      *param_5 = -fVar3;
    }
  }
  else {
    *param_5 = fVar3;
  }
  fVar1 = *(float *)(puVar5 + 0x10);
  *param_3 = *param_3 * fVar1;
  *param_4 = *param_4 * fVar1;
  *param_5 = *param_5 * fVar1;
                    /* VCALL slot 0x44: CheckButtonDoor | CheckFiring | CheckState | DoClick |
                       DrawFrame | GetNativeWindowPtr | GetRegistrationPoint | SetFollowPosition |
                       WriteData */
  FUN_100a3200(param_1,param_2);
  return;
}


// ==== .CheckFiring__14UI3DControllerFP5ThingPUc @ 10073930 ====

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulonglong .debug::_CheckFiring__14UI3DControllerFP5ThingPUc
                    (int param_1,undefined8 param_2,int param_3)

{
  undefined **ppuVar1;
  short sVar3;
  int iVar2;
  ulonglong uVar4;
  short local_2c;
  short local_2a;
  
  ppuVar1 = &_toc;
  uVar4 = 0;
  sVar3 = _GetBulletCount__5ThingFv(*(undefined4 *)(param_1 + 0xc));
  if (((0 < sVar3) || (sVar3 == -1)) &&
     (((int)(uint)*(byte *)(param_3 + ((int)(uint)*(byte *)((int)ppuVar1 + 0x53d9) >> 3)) >>
       (*(byte *)((int)ppuVar1 + 0x53d9) & 7) & 1U) != 0)) {
    uVar4 = _FireBullet__12BulletSpriteFP5Thingf
                      ((double)*(float *)(ppuVar1[-0x1c26] + 0x14),param_2);
    if (uVar4 != 0) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x36ce);
      _ChangeBulletCount__5ThingFs(*(undefined4 *)(param_1 + 0xc),0xffffffffffffffff);
    }
  }
  sVar3 = _GetMissileCount__5ThingFv(*(undefined4 *)(param_1 + 0xc));
  if ((0 < sVar3) || (sVar3 == -1)) {
    _GetLastClickLoc__4GameFv(&local_2c,DAT_100b7720);
    iVar2 = _GetCurrentThing__4GameFv(DAT_100b7720);
    if (((local_2a != -1) && ((local_2c != -1 && (iVar2 != 0)))) &&
       (uVar4 = _FireMissile__12BulletSpriteFP5ThingP5Thing(param_2), uVar4 != 0)) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,14000);
      _ChangeMissileCount__5ThingFs(*(undefined4 *)(param_1 + 0xc),0xffffffffffffffff);
    }
  }
  return ((-uVar4 | uVar4) & 0xffffffff) >> 0x1f;
}


// ==== .MakeObject__14UI3DControllerFP9WorldItem @ 10073af0 ====

longlong .debug::_MakeObject__14UI3DControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x8a);
  if (lVar1 != 0) {
    ___ct__14UI3DControllerFv();
  }
  return lVar1;
}
