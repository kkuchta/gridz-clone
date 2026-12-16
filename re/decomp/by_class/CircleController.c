// ==== .__ct__16CircleControllerFv @ 10069df0 ====

undefined4 * .debug::___ct__16CircleControllerFv(undefined4 *param_1)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined **ppuVar3;
  
  ppuVar3 = &_toc;
  ___ct__14SpinControllerFv();
  puVar2 = (undefined4 *)ppuVar3[-0x1c4d];
  *param_1 = ppuVar3 + 0x2b2;
  uVar1 = *puVar2;
  *(undefined2 *)(param_1 + 1) = 0x28;
  *(undefined4 *)((int)param_1 + 0x7e) = uVar1;
  return param_1;
}


// ==== .__dt__16CircleControllerFv @ 10069e70 ====

undefined4 * .debug::___dt__16CircleControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b2e98;
    ___dt__14SpinControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .PrivateChange__16CircleControllerFP5Thing @ 10069f10 ====

undefined8 .debug::_PrivateChange__16CircleControllerFP5Thing(int param_1,undefined8 param_2)

{
  undefined *puVar1;
  undefined8 uVar2;
  
  puVar1 = PTR_DAT_100ab29c;
  uVar2 = _PrivateChange__14SpinControllerFP5Thing();
  _ImpetusTo__5ThingFfffUc
            ((double)*(float *)(puVar1 + 4),(double)*(float *)(puVar1 + 4),
             -(double)*(float *)(param_1 + 0x7e),param_2);
  return uVar2;
}


// ==== .MakeObject__16CircleControllerFP9WorldItem @ 10069fc0 ====

longlong .debug::_MakeObject__16CircleControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0x82);
  if (lVar1 != 0) {
    ___ct__16CircleControllerFv();
  }
  return lVar1;
}
