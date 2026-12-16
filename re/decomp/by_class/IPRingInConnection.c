// ==== .__ct__18IPRingInConnectionFv @ 100236f0 ====

int * .debug::___ct__18IPRingInConnectionFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__20OTInternetConnectionFv();
  *param_1 = (int)(ppuVar1 + -0x999);
  *(undefined2 *)(param_1 + 1) = 0x77;
  param_1[2] = 0x20494e20;
  *(undefined2 *)(param_1 + 0xa7) = 0xcac4;
  return param_1;
}


// ==== .__dt__18IPRingInConnectionFv @ 10023780 ====

undefined4 * .debug::___dt__18IPRingInConnectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = s__There_was_an_error_opening_the_s_100afd18 + 0x54;
    ___dt__20OTInternetConnectionFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}
