// ==== .__ct__14PostControllerFv @ 1005fc20 ====

undefined4 * .debug::___ct__14PostControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10ControllerFv();
  *param_1 = ppuVar1 + 0x15c;
  *(undefined2 *)(param_1 + 1) = 0x24;
  *(undefined4 *)((int)param_1 + 0x76) = 0x708;
  return param_1;
}


// ==== .__dt__14PostControllerFv @ 1005fca0 ====

undefined4 * .debug::___dt__14PostControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2940;
    ___dt__10ControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__14PostControllerFP5Thing @ 1005fd30 ====

undefined8 .debug::_PrivateChange__14PostControllerFP5Thing(int param_1,undefined8 param_2)

{
  bool bVar1;
  int iVar2;
  longlong lVar3;
  undefined **ppuVar4;
  short sVar6;
  char cVar7;
  undefined8 uVar5;
  undefined2 local_20;
  undefined2 local_1e;
  undefined1 auStack_1c [28];
  
  iVar2 = DAT_100b77c4;
  ppuVar4 = &_toc;
  bVar1 = true;
  if (DAT_100b77c4 != 0) {
    ppuVar4 = &_toc;
    sVar6 = _GetOwner__11PieceSpriteFv(param_2);
    if (sVar6 != 1) {
      bVar1 = false;
    }
  }
  if (bVar1) {
    cVar7 = _IsPostActive__10PostSpriteFv(param_2);
    if (cVar7 == '\0') {
      lVar3 = (ulonglong)*(uint *)(param_1 + 0x76) - ZEXT48(ppuVar4[0x19a3]);
      *(int *)(param_1 + 0x76) = (int)lVar3;
      if (lVar3 < 1) {
        if (iVar2 != 0) {
          uVar5 = _GetObjectID__9GDCObjectFv(param_2);
          _SendDamagePostMessage__12GridzNetGameFss(iVar2,uVar5,0xfffffffffffffffe);
        }
        _GetPosition__5ThingFP5RwV3d(param_2,auStack_1c);
        _World2Tile(auStack_1c,&local_20,&local_1e);
        _DestroyPost__5BoardFssUc(ppuVar4[0x19bb],local_20,local_1e,1);
      }
    }
  }
  return 0;
}


// ==== .MakeObject__14PostControllerFP9WorldItem @ 1005fe80 ====

longlong .debug::_MakeObject__14PostControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x7a);
  if (lVar1 != 0) {
    ___ct__14PostControllerFv();
  }
  return lVar1;
}
