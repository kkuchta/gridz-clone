// ==== .__ct__19IPRingOutConnectionFv @ 10023820 ====

int * .debug::___ct__19IPRingOutConnectionFv(int *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__20OTInternetConnectionFv();
  *param_1 = (int)(ppuVar1 + -0x980);
  *(undefined2 *)(param_1 + 1) = 0x78;
  param_1[2] = 0x204f5554;
  *(undefined2 *)(param_1 + 0xa7) = 0xcac5;
  return param_1;
}


// ==== .__dt__19IPRingOutConnectionFv @ 100238b0 ====

undefined4 * .debug::___dt__19IPRingOutConnectionFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100afdd0;
    ___dt__20OTInternetConnectionFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .RequestConnectionTo__19IPRingOutConnectionFPUcP7NetNode @ 10023950 ====

undefined8
.debug::_RequestConnectionTo__19IPRingOutConnectionFPUcP7NetNode
          (longlong param_1,undefined8 param_2,undefined8 param_3)

{
  undefined8 uVar1;
  
  uVar1 = _GetIPNodeAddress__6IPNodeFv(param_3);
  .glue::OTInitInetAddress(param_1 + 0x26c,0xcac4,uVar1);
  .glue::OTInitInetAddress(param_1 + 0x27c,0xcac4,uVar1);
  _SetConnectionOpen__13NetConnectionFUc(param_1,1);
  return 0;
}
