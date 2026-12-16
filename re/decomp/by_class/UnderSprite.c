// ==== .__ct__11UnderSpriteFv @ 10085ac0 ====

int * .debug::___ct__11UnderSpriteFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__10Sprite_gdcFv();
  *param_1 = (int)(ppuVar1 + 0xa16);
  return param_1;
}


// ==== .__dt__11UnderSpriteFv @ 10085b30 ====

undefined4 * .debug::___dt__11UnderSpriteFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b4c28;
    ___dt__10Sprite_gdcFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .Project__11UnderSpriteFP6Camera @ 10085bc0 ====

void .debug::_Project__11UnderSpriteFP6Camera(int param_1)

{
  undefined4 *puVar1;
  undefined **ppuVar2;
  
  ppuVar2 = &_toc;
  _Project__10Sprite_gdcFP6Camera();
  puVar1 = (undefined4 *)ppuVar2[-0x1bfd];
  *(undefined4 *)(param_1 + 0x134) = *(undefined4 *)(param_1 + 0x84);
  *(undefined4 *)(param_1 + 0x84) = *puVar1;
  return;
}


// ==== .AddToScene__11UnderSpriteFP6Camera @ 10085c40 ====

void .debug::_AddToScene__11UnderSpriteFP6Camera(int param_1)

{
  *(undefined4 *)(param_1 + 0x84) = *(undefined4 *)(param_1 + 0x134);
  _AddToScene__10Sprite_gdcFP6Camera();
  return;
}


// ==== .MakeObject__11UnderSpriteFP9WorldItem @ 10085cb0 ====

longlong .debug::_MakeObject__11UnderSpriteFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x138);
  if (lVar1 != 0) {
    ___ct__11UnderSpriteFv();
  }
  return lVar1;
}
