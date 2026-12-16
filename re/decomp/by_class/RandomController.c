// ==== .__ct__16RandomControllerFv @ 1006d8f0 ====

int * .debug::___ct__16RandomControllerFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = (int)(ppuVar1 + 0x3fe);
  return param_1;
}


// ==== .__dt__16RandomControllerFv @ 1006d960 ====

undefined4 * .debug::___dt__16RandomControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b33c8;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16RandomControllerFP5Thing @ 1006da00 ====

undefined8 .debug::_PrivateChange__16RandomControllerFP5Thing(undefined8 param_1,longlong param_2)

{
  double dVar1;
  undefined *puVar2;
  uint uVar3;
  short sVar4;
  double dVar5;
  int local_9c;
  float local_70;
  float local_6c;
  float local_68;
  float local_64 [2];
  float local_5c;
  float local_58 [2];
  float local_50;
  float local_4c [2];
  float local_44;
  float local_40 [2];
  float local_38;
  
  puVar2 = PTR_DAT_100ab2cc;
  if (param_2 != 0) {
    sVar4 = .glue::Random();
    uVar3 = sVar4 * 5;
    dVar1 = (double)CONCAT44(0x43300000,
                             ((int)uVar3 >> 0x10) + (uint)((int)uVar3 < 0 && (uVar3 & 0xffff) != 0)
                             ^ 0x80000000);
    dVar5 = (double)((float)(dVar1 - **(double **)(local_9c + -0x7108)) * *(float *)puVar2);
    _GetPosition__5ThingFP5RwV3d(dVar1,**(double **)(local_9c + -0x7108),param_2,&local_70);
    _SetPriorPosition__5ThingFP5RwV3d(param_2,&local_70);
    _RotateBy__5ThingFfff
              ((double)*(float *)(puVar2 + 4),dVar5,(double)*(float *)(puVar2 + 4),param_2);
    _MoveBy__5ThingFfffUc
              ((double)*(float *)(puVar2 + 4),(double)*(float *)(puVar2 + 4),
               (double)*(float *)(puVar2 + 8),param_2);
    _GetLimits__10Sprite_gdcFP5RwV3dP5RwV3d(param_2,local_64,local_58);
                    /* VCALL slot 0x80: InitFromFile | LoadArtPieces | ResetLimits | SaveColors |
                       SetCollisionBox | SetTargetPriority | ShowChatMessage */
    FUN_100a3200(param_2);
    _GetPosition__5ThingFP5RwV3d(param_2,&local_70);
    _BuildCollisionBox__5ThingFv(param_2);
    _GetBoundingBox__5ThingFP5RwV3dP5RwV3d(param_2,local_4c,local_40);
    if (local_4c[0] < local_64[0]) {
      local_70 = local_70 + (local_64[0] - local_4c[0]);
    }
    if (local_58[0] < local_40[0]) {
      local_70 = local_70 - (local_40[0] - local_58[0]);
    }
    if (local_44 < local_5c) {
      local_68 = local_68 + (local_5c - local_44);
    }
    if (local_50 < local_38) {
      local_68 = local_68 - (local_38 - local_50);
    }
    _MoveTo__5ThingFfff((double)local_70,(double)local_6c,(double)local_68,param_2);
  }
  return 1;
}


// ==== .MakeObject__16RandomControllerFP9WorldItem @ 1006dc10 ====

longlong .debug::_MakeObject__16RandomControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x76);
  if (lVar1 != 0) {
    ___ct__16RandomControllerFv();
  }
  return lVar1;
}
