// ==== .__ct__23EndlessBounceControllerFv @ 10077250 ====

undefined4 * .debug::___ct__23EndlessBounceControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x684;
  *(undefined2 *)(param_1 + 1) = 0x36;
  return param_1;
}


// ==== .__dt__23EndlessBounceControllerFv @ 100772d0 ====

undefined4 * .debug::___dt__23EndlessBounceControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3de0;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__23EndlessBounceControllerFP5Thing @ 10077370 ====

undefined8 .debug::_PrivateChange__23EndlessBounceControllerFP5Thing(int param_1,ulonglong param_2)

{
  float fVar1;
  undefined *puVar2;
  double dVar3;
  float local_30;
  float local_2c;
  float local_28;
  float local_24;
  float local_20;
  float local_1c;
  
  puVar2 = PTR_DAT_100ab368;
  _PrivateChange__16FollowControllerFP5Thing();
  if (*(char *)(param_1 + 0xa0) != '\0') {
    *(undefined1 *)(param_1 + 0xa0) = 0;
  }
  if (*(char *)(param_1 + 0xa4) != '\0') {
    *(undefined1 *)(param_1 + 0xa4) = 0;
  }
  if (*(char *)(param_1 + 0xa1) != '\0') {
    *(undefined1 *)(param_1 + 0xa1) = 0;
  }
  if ((param_2 & 0xffffffff) != 0) {
                    /* VCALL slot 0x24: AdvertiseService | ApplyGravity | CycleIndexes | GetBaseAddr
                       | Insert | IsLight | PauseSoundSystem | ReadDataFork | RenderBackground |
                       Setup */
    FUN_100a3200(param_1);
    _GetPosition__5ThingFP5RwV3d(param_2,&local_30);
    fVar1 = *(float *)puVar2;
    if ((double)local_2c < (double)fVar1) {
      _MoveTo__5ThingFfff((double)local_30,(double)fVar1,(double)local_28,param_2);
      _GetVelocity__5ThingFP5RwV3d(param_2,&local_24);
      local_2c = fVar1;
      if (local_20 < *(float *)puVar2) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200(DAT_100b7724,0x4664);
        _ImpetusTo__5ThingFfffUc((double)local_24,(double)-local_20,(double)local_1c,param_2);
      }
    }
    if (*(float *)(puVar2 + 4) < local_2c) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
      FUN_100a3200(DAT_100b7724,0x46a0);
      _MoveTo__5ThingFfff((double)local_30,(double)*(float *)(puVar2 + 4),(double)local_28,param_2);
      dVar3 = (double)*(float *)puVar2;
      _ImpetusTo__5ThingFfffUc(dVar3,dVar3,dVar3,param_2);
    }
  }
  return 0;
}


// ==== .MakeObject__23EndlessBounceControllerFP9WorldItem @ 10077560 ====

longlong .debug::_MakeObject__23EndlessBounceControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__23EndlessBounceControllerFv();
  }
  return lVar1;
}
