// ==== .__ct__18IPListenConnectionFv @ 10023210 ====

int * .debug::___ct__18IPListenConnectionFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__20OTInternetConnectionFv();
  *param_1 = (int)(ppuVar1 + -0x9e0);
  *(undefined2 *)(param_1 + 1) = 0x76;
  param_1[2] = 0x4c53544e;
  *(undefined2 *)(param_1 + 0xa7) = 0xcac3;
  return param_1;
}


// ==== .__dt__18IPListenConnectionFv @ 100232a0 ====

undefined4 * .debug::___dt__18IPListenConnectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100afc50;
    ___dt__20OTInternetConnectionFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}
