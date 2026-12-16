// ==== .__ct__16ButtonControllerFv @ 1006c280 ====

undefined4 * .debug::___ct__16ButtonControllerFv(undefined4 *param_1)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  ___ct__16FollowControllerFv();
  *param_1 = ppuVar1 + 0x36e;
  *(undefined2 *)(param_1 + 1) = 0x2d;
  return param_1;
}


// ==== .__dt__16ButtonControllerFv @ 1006c300 ====

undefined4 * .debug::___dt__16ButtonControllerFv(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &DAT_100b3188;
    ___dt__16FollowControllerFv(param_1,0);
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== .MakeObject__16ButtonControllerFP9WorldItem @ 1006c3a0 ====

longlong .debug::_MakeObject__16ButtonControllerFP9WorldItem(void)

{
  longlong lVar1;
  
  lVar1 = FUN_1009c350(0xa6);
  if (lVar1 != 0) {
    ___ct__16ButtonControllerFv();
  }
  return lVar1;
}


// ==== .DoMethod__16ButtonControllerFUlUl @ 1006c420 ====

void .debug::_DoMethod__16ButtonControllerFUlUl(int param_1)

{
  if (*(int *)(param_1 + 0x7e) != 0) {
                    /* VCALL slot 0x54: DoDistortedMove | DoMethod | GetField | HasConnectionFailed
                       | IsVisible | ReadyFrame | SetBackgroundOffset | SetTileLocation | StartDrag
                        */
    FUN_100a3200();
  }
  return;
}
