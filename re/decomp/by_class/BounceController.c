// ==== .__ct__16BounceControllerFv @ 10070b90 ====

undefined4 * .debug::___ct__16BounceControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0x52a;
  *(undefined2 *)(param_1 + 1) = 0xb;
  return param_1;
}


// ==== .__dt__16BounceControllerFv @ 10070c10 ====

undefined4 * .debug::___dt__16BounceControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3878;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16BounceControllerFP5Thing @ 10070cb0 ====

undefined8 .debug::_PrivateChange__16BounceControllerFP5Thing(undefined8 param_1,longlong param_2)

{
  float fVar1;
  undefined *puVar2;
  undefined **ppuVar3;
  double dVar4;
  float local_40;
  float local_3c;
  float local_38;
  undefined1 auStack_34 [4];
  float local_30;
  float local_28;
  float local_24;
  float local_20;
  undefined1 auStack_1c [4];
  float local_18;
  
  puVar2 = PTR_DAT_100ab318;
  ppuVar3 = &_toc;
  if (param_2 != 0) {
    _GetPosition__5ThingFP5RwV3d(param_2,&local_40);
    fVar1 = *(float *)puVar2;
    dVar4 = (double)fVar1;
    if ((double)local_3c < dVar4) {
      _MoveTo__5ThingFfff((double)local_40,dVar4,(double)local_38,param_2);
      _GetVelocity__5ThingFP5RwV3d(param_2,&local_28);
      if (local_24 < *(float *)puVar2) {
                    /* VCALL slot 0x20: CloseDataFork | CloseSocket | CycleAllColors |
                       DisplayStartGameMessage | GetPixelValue | GetScene | IsClump | Refresh |
                       Remove | SetControlledThing | StartSoundEffect */
        FUN_100a3200(ppuVar3[0x14d5],0x3aa1);
        _GetPriorPosition__5ThingFP5RwV3d(param_2,auStack_34);
        _GetPriorVelocity__5ThingFP5RwV3d(param_2,auStack_1c);
        fVar1 = local_30 + fVar1;
        if (fVar1 <= *(float *)puVar2) {
          dVar4 = -(double)local_24;
        }
        else {
          dVar4 = (double)(float)(-(double)local_18 +
                                 (double)((local_30 * (float)((double)local_24 - (double)local_18))
                                         / fVar1));
        }
        _ImpetusTo__5ThingFfffUc((double)local_28,dVar4,(double)local_20,param_2);
      }
    }
  }
  return 0;
}


// ==== .MakeObject__16BounceControllerFP9WorldItem @ 10070e10 ====

longlong .debug::_MakeObject__16BounceControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x76);
  if (lVar1 != 0) {
    ___ct__16BounceControllerFv();
  }
  return lVar1;
}
