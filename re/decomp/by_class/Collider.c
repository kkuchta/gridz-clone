// ==== .__ct__8ColliderFv @ 100086f0 ====

undefined4 * .debug::___ct__8ColliderFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__9GDCObjectFv();
  *param_1 = ppuVar1 + -0xda8;
  *(undefined2 *)(param_1 + 1) = 4;
  _ClearCollisions__8ColliderFv(param_1);
  return param_1;
}


// ==== .__dt__8ColliderFv @ 10008770 ====

undefined4 * .debug::___dt__8ColliderFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100aed30;
    ___dt__9GDCObjectFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .AddCollision__8ColliderFssPFP5ThingP5Thing_Uc @ 10008800 ====

void .debug::_AddCollision__8ColliderFssPFP5ThingP5Thing_Uc
               (int param_1,short param_2,short param_3,undefined4 param_4)

{
  *(undefined4 *)(param_1 + param_2 * 0x200 + param_3 * 4 + 0xc) = param_4;
  return;
}


// ==== .GetCollision__8ColliderFss @ 10008860 ====

undefined4 .debug::_GetCollision__8ColliderFss(int param_1,short param_2,short param_3)

{
  return *(undefined4 *)(param_1 + param_2 * 0x200 + param_3 * 4 + 0xc);
}


// ==== .Init__8ColliderFv @ 100088b0 ====

void .debug::_Init__8ColliderFv(undefined8 param_1)

{
  undefined *puVar1;
  longlong lVar2;
  
  puVar1 = PTR_PTR_100aa964;
  for (lVar2 = 1; (short)lVar2 < 0x80; lVar2 = lVar2 + 1) {
    _AddCollision__8ColliderFssPFP5ThingP5Thing_Uc(param_1,0xf,lVar2,puVar1);
  }
  return;
}


// ==== .ClearCollisions__8ColliderFv @ 10008940 ====

void .debug::_ClearCollisions__8ColliderFv(int param_1)

{
  int iVar1;
  short sVar2;
  short sVar3;
  
  for (sVar3 = 0; sVar3 < 0x80; sVar3 = sVar3 + 1) {
    iVar1 = param_1;
    for (sVar2 = 0; sVar2 < 0x80; sVar2 = sVar2 + 8) {
      *(undefined4 *)(iVar1 + 0xc) = 0;
      *(undefined4 *)(iVar1 + 0x10) = 0;
      *(undefined4 *)(iVar1 + 0x14) = 0;
      *(undefined4 *)(iVar1 + 0x18) = 0;
      *(undefined4 *)(iVar1 + 0x1c) = 0;
      *(undefined4 *)(iVar1 + 0x20) = 0;
      *(undefined4 *)(iVar1 + 0x24) = 0;
      *(undefined4 *)(iVar1 + 0x28) = 0;
      iVar1 = iVar1 + 0x20;
    }
    param_1 = param_1 + 0x200;
  }
  return;
}
