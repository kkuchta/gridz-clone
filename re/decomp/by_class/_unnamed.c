// ==== FUN_10000000 @ 10000000 ====

void FUN_10000000(void)

{
  return;
}


// ==== FUN_10098bdc @ 10098bdc ====

void FUN_10098bdc(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                 ushort *param_7,int param_8)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  uint *puVar5;
  int iVar6;
  ulonglong uVar7;
  uint uVar8;
  longlong lVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  longlong lVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  longlong lVar16;
  longlong lVar17;
  uint uVar20;
  longlong lVar18;
  longlong lVar19;
  uint uVar22;
  longlong lVar21;
  int iVar23;
  int iVar24;
  uint uVar25;
  ulonglong uVar26;
  uint uVar27;
  ulonglong uVar28;
  undefined1 *puVar29;
  
  if (((param_1 != 0) && (param_7 != (ushort *)0x0)) && (0 < param_3)) {
    uVar11 = (uint)(((ulonglong)((longlong)param_5 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_5 * 0x5555) >> 0x10) & 0xffff;
    uVar12 = (uint)(((ulonglong)((longlong)param_6 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_6 * 0x5555) >> 0x10) & 0xffff;
    uVar10 = (uint)(((ulonglong)((longlong)param_3 * -0xc00000) >> 0x20) << 0x10) |
             param_3 * -0xc0 & 0xffffU;
    uVar2 = *param_7;
    uVar3 = param_7[1];
    uVar26 = (ulonglong)(uint)(1 << (uVar2 & 0x3f)) - 1;
    uVar27 = (1 << (uVar3 & 0x3f)) - 1;
    puVar5 = (uint *)**(int **)(param_1 + 2);
    uVar4 = *(ushort *)(puVar5 + 1);
    uVar7 = ((ulonglong)*(ushort *)(puVar5 + 3) - (ulonglong)*(ushort *)(puVar5 + 2) & 0xffffffff)
            >> 1;
    uVar20 = (uint)*(ushort *)((int)puVar5 + 10) - (uint)*(ushort *)((int)puVar5 + 6);
    lVar9 = (ulonglong)*puVar5 +
            (longlong)(int)uVar20 * (longlong)(int)((ulonglong)uVar4 & 0x3fff) + uVar7;
    iVar23 = (uVar20 >> 1) + 1;
    while (1 < iVar23) {
      lVar9 = lVar9 - ((ulonglong)uVar4 & 0x3fff);
      iVar24 = iVar23 * 4;
      iVar23 = iVar23 + -1;
      uVar22 = (uint)(((ulonglong)
                       ((longlong)(int)uVar10 * (longlong)*(int *)(&UNK_10098fa8 + iVar24)) >> 0x20)
                     << 0x10) |
               (uint)((ulonglong)
                      ((longlong)(int)uVar10 * (longlong)*(int *)(&UNK_10098fa8 + iVar24)) >> 0x10)
               & 0xffff;
      uVar20 = (uint)((((longlong)(int)uVar22 & 0x3ffffffffffU) >> 10) << 0x10) |
               uVar22 * 0x40 & 0xffff;
      uVar22 = (uint)(((ulonglong)((longlong)(int)uVar22 * -0x5555) >> 0x20) << 0x10) |
               (uint)((ulonglong)((longlong)(int)uVar22 * -0x5555) >> 0x10) & 0xffff;
      uVar14 = ((ulonglong)((longlong)(int)uVar22 * (longlong)(int)uVar12) >> 0x20 & 0xffff) << 0x10
               | ((longlong)(int)uVar22 * (longlong)(int)uVar12 & 0xffffffffU) >> 0x10;
      uVar15 = ((ulonglong)((longlong)(int)uVar22 * (longlong)(int)uVar11) >> 0x20 & 0xffff) << 0x10
               | ((longlong)(int)uVar22 * (longlong)(int)uVar11 & 0xffffffffU) >> 0x10;
      lVar16 = (((ulonglong)((longlong)(int)uVar20 * (longlong)(int)uVar11) >> 0x20 & 0xffff) <<
                0x10 | ((longlong)(int)uVar20 * (longlong)(int)uVar11 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_2 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_2 * 0x155555 & 0xffffffffU) >> 0x10);
      lVar18 = (((ulonglong)((longlong)(int)uVar20 * (longlong)(int)uVar12) >> 0x20 & 0xffff) <<
                0x10 | ((longlong)(int)uVar20 * (longlong)(int)uVar12 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_4 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_4 * 0x155555 & 0xffffffffU) >> 0x10);
      iVar24 = 0;
      lVar13 = lVar9;
      lVar17 = lVar16;
      lVar19 = lVar18;
      lVar21 = lVar9;
      do {
        uVar20 = (int)lVar17 >> 0x10;
        uVar22 = (int)lVar19 >> 0x10;
        uVar28 = (ulonglong)(int)uVar22;
        uVar25 = (uint)uVar2;
        cVar1 = *(char *)(param_7 + (((uVar22 >> (uVar2 & 0x3f) & uVar27) << (uVar3 & 0x3f)) +
                                    (uVar20 >> (uVar25 & 0x3f) & uVar27)) * 4 + 3 + 2);
        iVar6 = *(int *)(param_7 +
                        (((uVar22 >> (uVar2 & 0x3f) & uVar27) << (uVar3 & 0x3f)) +
                        (uVar20 >> (uVar25 & 0x3f) & uVar27)) * 4 + 3);
        uVar22 = (uint)uVar26;
        if (cVar1 == '\0') {
          puVar29 = (undefined1 *)
                    (iVar6 + *(int *)(param_8 + (int)((uVar28 & uVar26 & 0xffffffff) << 2)) +
                    (uVar20 & uVar22));
LAB_10098e80:
          *(undefined1 *)lVar21 = *puVar29;
        }
        else {
          if (cVar1 == '\x01') {
            puVar29 = (undefined1 *)
                      (iVar6 + *(int *)(param_8 + (int)((uVar28 & uVar26 & 0xffffffff) << 2)) +
                      (uVar22 - (uVar20 & uVar22)));
            goto LAB_10098e80;
          }
          if (cVar1 == '\x02') {
            puVar29 = (undefined1 *)
                      (iVar6 + *(int *)(param_8 +
                                       (int)((uVar26 - (uVar28 & uVar26) & 0xffffffff) << 2)) +
                      (uVar20 & uVar22));
            goto LAB_10098e80;
          }
          if (cVar1 == '\x03') {
            puVar29 = (undefined1 *)
                      (iVar6 + *(int *)(param_8 +
                                       (int)((uVar26 - (uVar28 & uVar26) & 0xffffffff) << 2)) +
                      (uVar22 - (uVar20 & uVar22)));
            goto LAB_10098e80;
          }
        }
        lVar21 = lVar21 + 1;
        lVar17 = lVar17 + uVar14;
        lVar19 = lVar19 - uVar15;
        lVar16 = lVar16 - uVar14;
        lVar18 = lVar18 + uVar15;
        uVar20 = (int)lVar16 >> 0x10;
        uVar8 = (int)lVar18 >> 0x10;
        uVar28 = (ulonglong)(int)uVar8;
        cVar1 = *(char *)(param_7 + (((uVar8 >> (uVar25 & 0x3f) & uVar27) << (uVar3 & 0x3f)) +
                                    (uVar20 >> (uVar25 & 0x3f) & uVar27)) * 4 + 3 + 2);
        iVar6 = *(int *)(param_7 +
                        (((uVar8 >> (uVar25 & 0x3f) & uVar27) << (uVar3 & 0x3f)) +
                        (uVar20 >> (uVar25 & 0x3f) & uVar27)) * 4 + 3);
        if (cVar1 == '\0') {
          puVar29 = (undefined1 *)
                    (iVar6 + *(int *)(param_8 + (int)((uVar28 & uVar26 & 0xffffffff) << 2)) +
                    (uVar20 & uVar22));
LAB_10098f80:
          *(undefined1 *)((int)lVar13 + -1) = *puVar29;
        }
        else {
          if (cVar1 == '\x01') {
            puVar29 = (undefined1 *)
                      (iVar6 + *(int *)(param_8 + (int)((uVar28 & uVar26 & 0xffffffff) << 2)) +
                      (uVar22 - (uVar20 & uVar22)));
            goto LAB_10098f80;
          }
          if (cVar1 == '\x02') {
            puVar29 = (undefined1 *)
                      (iVar6 + *(int *)(param_8 +
                                       (int)((uVar26 - (uVar28 & uVar26) & 0xffffffff) << 2)) +
                      (uVar20 & uVar22));
            goto LAB_10098f80;
          }
          if (cVar1 == '\x03') {
            puVar29 = (undefined1 *)
                      (iVar6 + *(int *)(param_8 +
                                       (int)((uVar26 - (uVar28 & uVar26) & 0xffffffff) << 2)) +
                      (uVar22 - (uVar20 & uVar22)));
            goto LAB_10098f80;
          }
        }
        lVar13 = lVar13 + -1;
        iVar24 = iVar24 + 1;
      } while (iVar24 < (int)uVar7);
    }
  }
  return;
}


// ==== FUN_10099778 @ 10099778 ====

void FUN_10099778(int param_1,int param_2,int param_3,int param_4,int param_5,int param_6,
                 ushort *param_7,undefined4 *param_8)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  int *piVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  undefined4 *puVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  undefined1 *puVar15;
  undefined4 uVar16;
  longlong lVar17;
  ulonglong uVar18;
  int iVar20;
  longlong lVar19;
  longlong lVar21;
  uint uVar23;
  longlong lVar22;
  uint uVar24;
  uint uVar25;
  undefined4 *puVar26;
  int iVar27;
  uint uVar28;
  undefined1 *puVar29;
  ulonglong uVar30;
  uint uVar31;
  ulonglong uVar32;
  undefined1 *puVar33;
  undefined1 *puVar34;
  ulonglong uVar35;
  
  if (((param_1 != 0) && (param_7 != (ushort *)0x0)) && (0 < param_3)) {
    uVar13 = (uint)(((ulonglong)((longlong)param_5 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_5 * 0x5555) >> 0x10) & 0xffff;
    uVar14 = (uint)(((ulonglong)((longlong)param_6 * 0x5555) >> 0x20) << 0x10) |
             (uint)((ulonglong)((longlong)param_6 * 0x5555) >> 0x10) & 0xffff;
    uVar12 = (uint)(((ulonglong)((longlong)param_3 * -0xc00000) >> 0x20) << 0x10) |
             param_3 * -0xc0 & 0xffffU;
    piVar6 = (int *)**(int **)(param_1 + 2);
    uVar28 = *(ushort *)(piVar6 + 1) & 0x3fff;
    uVar2 = *(ushort *)(piVar6 + 3);
    uVar3 = *(ushort *)(piVar6 + 2);
    iVar10 = (int)((((ulonglong)uVar2 - (ulonglong)uVar3 & 0xffffffff) >> 1) << 0x10);
    uVar24 = ((uint)*(ushort *)((int)piVar6 + 10) - (uint)*(ushort *)((int)piVar6 + 6)) - 1;
    puVar11 = (undefined4 *)((*piVar6 + 0x1fU & 0xffffffe0) + uVar24 * uVar28);
    uVar4 = *param_7;
    uVar5 = param_7[1];
    uVar30 = (ulonglong)(uint)(1 << (uVar4 & 0x3f)) - 1;
    uVar31 = (1 << (uVar5 & 0x3f)) - 1;
    puVar29 = (undefined1 *)*param_8;
    uVar7 = param_8[1];
    iVar8 = param_8[2];
    iVar27 = (uVar24 >> 1) + 1;
    while (1 < iVar27) {
      puVar11 = (undefined4 *)((int)puVar11 + uVar28 * -2);
      puVar29 = puVar29 + (uVar7 & 0x7fffffff) * -2;
      iVar20 = iVar27 * 4;
      iVar27 = iVar27 + -2;
      uVar24 = (uint)(((ulonglong)
                       ((longlong)(int)uVar12 * (longlong)*(int *)(&UNK_10099bb8 + iVar20)) >> 0x20)
                     << 0x10) |
               (uint)((ulonglong)
                      ((longlong)(int)uVar12 * (longlong)*(int *)(&UNK_10099bb8 + iVar20)) >> 0x10)
               & 0xffff;
      uVar23 = (uint)((((longlong)(int)uVar24 & 0x3ffffffffffU) >> 10) << 0x10) |
               uVar24 * 0x40 & 0xffff;
      uVar25 = (uint)(((ulonglong)((longlong)(int)uVar24 * -0x5555) >> 0x20) << 0x10) |
               (uint)((ulonglong)((longlong)(int)uVar24 * -0x5555) >> 0x10) & 0xffff;
      uVar32 = (longlong)(int)uVar25 * (longlong)(int)uVar14 & 0xffffffff;
      uVar35 = ((ulonglong)((longlong)(int)uVar25 * (longlong)(int)uVar14) >> 0x20) << 0x10;
      uVar24 = (uint)uVar35 | (uint)(uVar32 >> 0x10);
      uVar18 = -(((ulonglong)((longlong)(int)uVar25 * (longlong)(int)uVar13) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar25 * (longlong)(int)uVar13 & 0xffffffffU) >> 0x10);
      lVar21 = ((((ulonglong)((longlong)(int)uVar23 * (longlong)(int)uVar13) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar23 * (longlong)(int)uVar13 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_2 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_2 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)(int)uVar24 * (longlong)iVar10) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)(int)uVar24 * (longlong)iVar10 & 0xffffffffU) >> 0x10);
      iVar20 = (int)uVar18;
      lVar22 = ((((ulonglong)((longlong)(int)uVar23 * (longlong)(int)uVar14) >> 0x20 & 0xffff) <<
                 0x10 | ((longlong)(int)uVar23 * (longlong)(int)uVar14 & 0xffffffffU) >> 0x10) +
               (((ulonglong)((longlong)param_4 * 0x155555) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)param_4 * 0x155555 & 0xffffffffU) >> 0x10)) -
               (((ulonglong)((longlong)iVar20 * (longlong)iVar10) >> 0x20 & 0xffff) << 0x10 |
               ((longlong)iVar20 * (longlong)iVar10 & 0xffffffffU) >> 0x10);
      lVar17 = (uVar35 & 0x7fff0000 | uVar32 >> 0x10) * 2;
      lVar19 = (uVar18 & 0x7fffffff) * 2;
      uVar35 = ((ulonglong)uVar2 - (ulonglong)uVar3 & 0xffffffff) >> 2;
      puVar26 = puVar11;
      puVar15 = puVar29;
      do {
        uVar24 = (int)lVar21 >> 0x10;
        uVar23 = (int)lVar22 >> 0x10;
        uVar32 = (ulonglong)(int)uVar23;
        uVar25 = (uint)uVar4;
        cVar1 = *(char *)(param_7 + (((uVar23 >> (uVar4 & 0x3f) & uVar31) << (uVar5 & 0x3f)) +
                                    (uVar24 >> (uVar25 & 0x3f) & uVar31)) * 4 + 3 + 2);
        iVar20 = *(int *)(param_7 +
                         (((uVar23 >> (uVar4 & 0x3f) & uVar31) << (uVar5 & 0x3f)) +
                         (uVar24 >> (uVar25 & 0x3f) & uVar31)) * 4 + 3);
        uVar23 = (uint)uVar30;
        if (cVar1 == '\0') {
          puVar33 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar32 & uVar30 & 0xffffffff) << 2)) +
                    (uVar24 & uVar23));
        }
        else if (cVar1 == '\x01') {
          puVar33 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar32 & uVar30 & 0xffffffff) << 2)) +
                    (uVar23 - (uVar24 & uVar23)));
        }
        else if (cVar1 == '\x02') {
          puVar33 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar30 - (uVar32 & uVar30) & 0xffffffff) << 2)
                                      ) + (uVar24 & uVar23));
        }
        else {
          puVar33 = puVar15;
          if (cVar1 == '\x03') {
            puVar33 = (undefined1 *)
                      (iVar20 + *(int *)(iVar8 + (int)((uVar30 - (uVar32 & uVar30) & 0xffffffff) <<
                                                      2)) + (uVar23 - (uVar24 & uVar23)));
          }
        }
        puVar34 = puVar15 + 2;
        lVar21 = lVar21 + lVar17;
        lVar22 = lVar22 + lVar19;
        uVar24 = (int)lVar21 >> 0x10;
        uVar9 = (int)lVar22 >> 0x10;
        uVar32 = (ulonglong)(int)uVar9;
        cVar1 = *(char *)(param_7 + (((uVar9 >> (uVar25 & 0x3f) & uVar31) << (uVar5 & 0x3f)) +
                                    (uVar24 >> (uVar25 & 0x3f) & uVar31)) * 4 + 3 + 2);
        iVar20 = *(int *)(param_7 +
                         (((uVar9 >> (uVar25 & 0x3f) & uVar31) << (uVar5 & 0x3f)) +
                         (uVar24 >> (uVar25 & 0x3f) & uVar31)) * 4 + 3);
        if (cVar1 == '\0') {
          puVar34 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar32 & uVar30 & 0xffffffff) << 2)) +
                    (uVar24 & uVar23));
        }
        else if (cVar1 == '\x01') {
          puVar34 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar32 & uVar30 & 0xffffffff) << 2)) +
                    (uVar23 - (uVar24 & uVar23)));
        }
        else if (cVar1 == '\x02') {
          puVar34 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar30 - (uVar32 & uVar30) & 0xffffffff) << 2)
                                      ) + (uVar24 & uVar23));
        }
        else if (cVar1 == '\x03') {
          puVar34 = (undefined1 *)
                    (iVar20 + *(int *)(iVar8 + (int)((uVar30 - (uVar32 & uVar30) & 0xffffffff) << 2)
                                      ) + (uVar23 - (uVar24 & uVar23)));
        }
        puVar15 = puVar15 + 4;
        lVar21 = lVar21 + lVar17;
        lVar22 = lVar22 + lVar19;
        uVar16 = CONCAT31(CONCAT21(CONCAT11(*puVar33,*puVar33),*puVar34),*puVar34);
        *puVar26 = uVar16;
        *(undefined4 *)((int)puVar26 - uVar28) = uVar16;
        puVar26 = puVar26 + 1;
        uVar35 = uVar35 - 1;
      } while (uVar35 != 0);
    }
  }
  return;
}


// ==== FUN_1009a390 @ 1009a390 ====

longlong FUN_1009a390(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                     undefined4 param_5,undefined4 param_6,undefined4 param_7)

{
  undefined4 *puVar1;
  undefined **ppuVar2;
  short sVar4;
  undefined4 *puVar3;
  undefined4 *puVar5;
  longlong lVar6;
  longlong lVar7;
  undefined **local_6c;
  uint local_40 [16];
  
  ppuVar2 = &_toc;
  if ((((DAT_100ab57d == '\0') && (DAT_100ab57d = '\x01', .TVect::Gestalt != (undefined *)0x0)) &&
      (sVar4 = .glue::Gestalt(0x70706366,local_40), ppuVar2 = local_6c, sVar4 == 0)) &&
     ((local_40[0] & 0x10) != 0)) {
    *(undefined1 *)(local_6c + -0x1b95) = 1;
  }
  lVar6 = 0;
  puVar3 = (undefined4 *)ppuVar2[-0x1b93];
  puVar5 = (undefined4 *)0x0;
  while (puVar1 = puVar3, puVar1 != (undefined4 *)0x0) {
    lVar7 = 0x20;
    puVar3 = puVar1;
    do {
      if (puVar3[2] == 0) {
        puVar3[2] = param_1;
        puVar3[3] = param_2;
        puVar3[4] = param_3;
        puVar3[5] = param_4;
        *puVar3 = param_5;
        puVar3[1] = param_6;
        puVar3[6] = param_7;
        return lVar6;
      }
      puVar3 = puVar3 + 7;
      lVar6 = lVar6 + 1;
      lVar7 = lVar7 + -1;
    } while (lVar7 != 0);
    puVar5 = puVar1;
    puVar3 = (undefined4 *)puVar1[0xe0];
  }
  if ((ppuVar2[-0x1f01] == (undefined *)0x0) ||
     (puVar3 = (undefined4 *).glue::NewPtrClear(900), puVar3 == (undefined4 *)0x0)) {
    return -1;
  }
  if (puVar5 == (undefined4 *)0x0) {
    local_6c[-0x1b93] = (undefined *)puVar3;
  }
  else {
    puVar5[0xe0] = puVar3;
  }
  puVar3[2] = param_1;
  puVar3[3] = param_2;
  puVar3[4] = param_3;
  puVar3[5] = param_4;
  *puVar3 = param_5;
  puVar3[1] = param_6;
  puVar3[6] = param_7;
  return lVar6;
}


// ==== FUN_1009a4f0 @ 1009a4f0 ====

int FUN_1009a4f0(uint param_1)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  
  if (((DAT_100ab580 != 0) && (*(uint *)(DAT_100ab580 + 8) <= param_1)) &&
     (param_1 < *(uint *)(DAT_100ab580 + 0xc))) {
    return DAT_100ab580;
  }
  iVar1 = DAT_100ab584;
  do {
    if (iVar1 == 0) {
      return 0;
    }
    lVar3 = 8;
    iVar2 = iVar1;
    do {
      if (((*(uint *)(iVar2 + 8) != 0) && (*(uint *)(iVar2 + 8) <= param_1)) &&
         (param_1 < *(uint *)(iVar2 + 0xc))) {
        DAT_100ab580 = iVar2;
        return iVar2;
      }
      if (((*(uint *)(iVar2 + 0x24) != 0) && (*(uint *)(iVar2 + 0x24) <= param_1)) &&
         (param_1 < *(uint *)(iVar2 + 0x28))) {
        DAT_100ab580 = iVar2 + 0x1c;
        return iVar2 + 0x1c;
      }
      if (((*(uint *)(iVar2 + 0x40) != 0) && (*(uint *)(iVar2 + 0x40) <= param_1)) &&
         (param_1 < *(uint *)(iVar2 + 0x44))) {
        DAT_100ab580 = iVar2 + 0x38;
        return iVar2 + 0x38;
      }
      if (((*(uint *)(iVar2 + 0x5c) != 0) && (*(uint *)(iVar2 + 0x5c) <= param_1)) &&
         (param_1 < *(uint *)(iVar2 + 0x60))) {
        DAT_100ab580 = iVar2 + 0x54;
        return iVar2 + 0x54;
      }
      iVar2 = iVar2 + 0x70;
      lVar3 = lVar3 + -1;
    } while (lVar3 != 0);
    iVar1 = *(int *)(iVar1 + 0x380);
  } while( true );
}


// ==== FUN_1009a620 @ 1009a620 ====

void FUN_1009a620(int param_1,undefined4 *param_2)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int *piVar5;
  ushort *puVar6;
  uint *puVar7;
  int iVar8;
  uint *puVar9;
  
  *param_2 = 0;
  param_2[2] = 0;
  piVar5 = (int *)FUN_1009a4f0();
  if (piVar5 != (int *)0x0) {
    iVar8 = 0;
    param_2[3] = piVar5[2];
    param_2[4] = piVar5[4];
    param_2[5] = piVar5[6];
    iVar3 = piVar5[1] - *piVar5;
    uVar4 = param_1 - piVar5[2];
    iVar3 = iVar3 / 0xc + (iVar3 >> 0x1f);
    iVar3 = iVar3 - (iVar3 >> 0x1f);
    while (iVar8 <= iVar3) {
      iVar2 = (iVar8 + iVar3) / 2;
      puVar9 = (uint *)(*piVar5 + iVar2 * 0xc);
      uVar1 = *puVar9;
      if (uVar4 < uVar1) {
        iVar3 = iVar2 + -1;
      }
      else {
        if (uVar4 <= uVar1 + (puVar9[1] & 0x7fffffff)) {
          param_2[1] = piVar5[2] + uVar1;
          if (*(char *)(puVar9 + 1) < '\0') {
            puVar7 = puVar9 + 2;
          }
          else {
            puVar7 = (uint *)(piVar5[4] + puVar9[2]);
          }
          *param_2 = puVar7;
          uVar4 = uVar4 - *puVar9;
          if ((*(byte *)((int)puVar7 + 1) >> 3 & 1) != 0) {
            puVar9 = puVar7 + 1;
            while( true ) {
              uVar1 = *puVar9;
              if (uVar1 == 0) {
                return;
              }
              if ((uVar1 <= uVar4) && (uVar4 <= uVar1 + (uint)*(ushort *)(puVar9 + 1) * 4)) break;
              puVar9 = puVar9 + 2;
            }
            param_2[2] = (int)puVar7 + (uint)*(ushort *)((int)puVar9 + 6);
            return;
          }
          if ((*(byte *)((int)puVar7 + 1) >> 2 & 1) == 0) {
            puVar6 = (ushort *)((int)puVar7 + 2);
            while( true ) {
              if (*puVar6 == 0) {
                return;
              }
              if ((*puVar6 <= uVar4) && (uVar4 <= puVar6[1])) break;
              puVar6 = puVar6 + 3;
            }
            param_2[2] = (int)puVar7 + (uint)puVar6[2];
            return;
          }
          puVar9 = puVar7 + 1;
          while( true ) {
            if (*(ushort *)puVar9 == 0) {
              return;
            }
            if ((*(ushort *)puVar9 <= uVar4) && (uVar4 <= (ushort)*puVar9)) break;
            puVar9 = (uint *)((int)puVar9 + 6);
          }
          param_2[2] = (int)puVar7 + (uint)*(ushort *)(puVar9 + 1);
          return;
        }
        iVar8 = iVar2 + 1;
      }
    }
  }
  return;
}


// ==== FUN_1009a830 @ 1009a830 ====

undefined4 FUN_1009a830(int param_1,undefined4 *param_2)

{
  param_1 = param_1 - (*(ushort *)*param_2 >> 3 & 0xf8);
  if ((*(ushort *)*param_2 >> 6 & 1) != 0) {
    param_1 = param_1 + -8;
  }
  return *(undefined4 *)(param_1 + -4);
}


// ==== FUN_1009a860 @ 1009a860 ====

byte FUN_1009a860(int param_1)

{
  if (*(byte **)(param_1 + 8) == (byte *)0x0) {
    return 0;
  }
  return **(byte **)(param_1 + 8) & 0x7f;
}


// ==== FUN_1009a880 @ 1009a880 ====

ulonglong FUN_1009a880(int *param_1)

{
  byte bVar1;
  int iVar2;
  int iVar4;
  ulonglong uVar3;
  byte *pbVar5;
  
  uVar3 = ZEXT48(&_toc);
  do {
    if (((byte *)param_1[2] != (byte *)0x0) && (bVar1 = *(byte *)param_1[2], (bVar1 & 0x80) == 0)) {
      if (bVar1 < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x1009a944. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        uVar3 = (**(code **)((int)uVar3 + 0x399c + (uint)bVar1 * 4))();
        return uVar3;
      }
      FUN_1009c0b0();
      break;
    }
    iVar2 = *(int *)param_1[6];
    if (*(byte *)*param_1 >> 3 != 0) {
      iVar4 = FUN_1009a830(iVar2,param_1);
      param_1[8] = iVar4;
    }
    FUN_1009a620(*(undefined4 *)(iVar2 + 8),param_1);
    if (*param_1 == 0) {
      FUN_1009c0b0();
    }
    param_1[6] = iVar2;
    if ((*(byte *)(*param_1 + 1) >> 4 & 1) == 0) {
      iVar2 = param_1[6];
    }
    else {
      iVar2 = param_1[8];
    }
    param_1[7] = iVar2;
  } while (param_1[2] == 0);
  uVar3 = (ulonglong)*(byte *)param_1[2] & 0x7f;
  if (uVar3 == 1) {
    pbVar5 = (byte *)(*param_1 + (uint)*(ushort *)((byte *)param_1[2] + 2));
    param_1[2] = (int)pbVar5;
    uVar3 = (ulonglong)*pbVar5 & 0x7f;
  }
  return uVar3;
}


// ==== FUN_1009aa40 @ 1009aa40 ====

undefined4 FUN_1009aa40(longlong param_1,int *param_2)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  ushort uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  longlong lVar9;
  ulonglong uVar10;
  undefined8 *puVar12;
  longlong lVar11;
  undefined4 *puVar13;
  undefined4 *puVar14;
  longlong lVar15;
  
  iVar3 = (int)param_1;
  uVar2 = **(uint **)(iVar3 + 0x39c);
  uVar6 = *(ushort *)*param_2 >> 6;
  uVar7 = 0x20 - ((ulonglong)uVar6 & 0x1f);
  lVar15 = (ulonglong)uVar2 - ((ulonglong)(*(ushort *)*param_2 >> 3) & 0xf8);
  uVar8 = 0x20 - uVar7;
  lVar9 = param_1 + (uVar7 & 0x1fffffff) * 8;
  if ((int)uVar7 < 0x20) {
    uVar7 = (uVar8 & 0xffffffff) >> 3;
    lVar11 = lVar15;
    if (uVar7 != 0) {
      do {
        puVar12 = (undefined8 *)lVar11;
        iVar4 = (int)lVar9;
        *(undefined8 *)(iVar4 + 0x218) = *puVar12;
        *(undefined8 *)(iVar4 + 0x220) = puVar12[1];
        *(undefined8 *)(iVar4 + 0x228) = puVar12[2];
        *(undefined8 *)(iVar4 + 0x230) = puVar12[3];
        *(undefined8 *)(iVar4 + 0x238) = puVar12[4];
        *(undefined8 *)(iVar4 + 0x240) = puVar12[5];
        *(undefined8 *)(iVar4 + 0x248) = puVar12[6];
        lVar11 = lVar11 + 0x40;
        *(undefined8 *)(iVar4 + 0x250) = puVar12[7];
        lVar9 = lVar9 + 0x40;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
      uVar8 = uVar8 & 7;
      if (uVar8 == 0) goto LAB_1009aaf4;
    }
    do {
      puVar12 = (undefined8 *)lVar11;
      lVar11 = lVar11 + 8;
      *(undefined8 *)((int)lVar9 + 0x218) = *puVar12;
      lVar9 = lVar9 + 8;
      uVar8 = uVar8 - 1;
    } while (uVar8 != 0);
  }
LAB_1009aaf4:
  if ((uVar6 & 1) != 0) {
    lVar15 = lVar15 + -8;
  }
  uVar7 = 0x20 - (ulonglong)(*(byte *)*param_2 >> 3);
  lVar15 = lVar15 + (ulonglong)(*(byte *)*param_2 >> 3) * -4;
  uVar8 = 0x20 - uVar7;
  lVar9 = param_1 + (uVar7 & 0x3fffffff) * 4;
  if ((int)uVar7 < 0x20) {
    uVar7 = (uVar8 & 0xffffffff) >> 3;
    lVar11 = lVar15;
    if (uVar7 != 0) {
      do {
        puVar13 = (undefined4 *)lVar11;
        iVar4 = (int)lVar9;
        *(undefined4 *)(iVar4 + 0x318) = *puVar13;
        *(undefined4 *)(iVar4 + 0x31c) = puVar13[1];
        *(undefined4 *)(iVar4 + 800) = puVar13[2];
        *(undefined4 *)(iVar4 + 0x324) = puVar13[3];
        *(undefined4 *)(iVar4 + 0x328) = puVar13[4];
        *(undefined4 *)(iVar4 + 0x32c) = puVar13[5];
        *(undefined4 *)(iVar4 + 0x330) = puVar13[6];
        lVar11 = lVar11 + 0x20;
        *(undefined4 *)(iVar4 + 0x334) = puVar13[7];
        lVar9 = lVar9 + 0x20;
        uVar7 = uVar7 - 1;
      } while (uVar7 != 0);
      uVar8 = uVar8 & 7;
      if (uVar8 == 0) goto LAB_1009abac;
    }
    do {
      puVar13 = (undefined4 *)lVar11;
      lVar11 = lVar11 + 4;
      *(undefined4 *)((int)lVar9 + 0x318) = *puVar13;
      lVar9 = lVar9 + 4;
      uVar8 = uVar8 - 1;
    } while (uVar8 != 0);
  }
LAB_1009abac:
  if ((*(byte *)(*param_2 + 1) >> 2 & 1) != 0) {
    bVar1 = *(byte *)(*param_2 + 2);
    uVar5 = bVar1 >> 2 & 1;
    uVar10 = 0x20 - (ulonglong)(bVar1 >> 3);
    uVar7 = lVar15 + ((longlong)((int)(-uVar5 | uVar5) >> 0x1f) & 4U) * -0x10 +
            ((ulonglong)bVar1 & 0xf8) * -2 & 0xfffffff0;
    uVar8 = 0x20 - uVar10;
    param_1 = param_1 + (uVar10 & 0xfffffff) * 0x10;
    if ((int)uVar10 < 0x20) {
      uVar10 = (uVar8 & 0xffffffff) >> 2;
      if (uVar10 != 0) {
        do {
          puVar14 = (undefined4 *)uVar7;
          puVar13 = (undefined4 *)param_1;
          *puVar13 = *puVar14;
          puVar13[1] = puVar14[1];
          puVar13[2] = puVar14[2];
          puVar13[3] = puVar14[3];
          puVar13[4] = puVar14[4];
          puVar13[5] = puVar14[5];
          puVar13[6] = puVar14[6];
          puVar13[7] = puVar14[7];
          puVar13[8] = puVar14[8];
          puVar13[9] = puVar14[9];
          puVar13[10] = puVar14[10];
          puVar13[0xb] = puVar14[0xb];
          puVar13[0xc] = puVar14[0xc];
          puVar13[0xd] = puVar14[0xd];
          puVar13[0xe] = puVar14[0xe];
          uVar7 = uVar7 + 0x40;
          puVar13[0xf] = puVar14[0xf];
          param_1 = param_1 + 0x40;
          uVar10 = uVar10 - 1;
        } while (uVar10 != 0);
        uVar8 = uVar8 & 3;
        if (uVar8 == 0) goto LAB_1009acd8;
      }
      do {
        puVar14 = (undefined4 *)uVar7;
        puVar13 = (undefined4 *)param_1;
        *puVar13 = *puVar14;
        puVar13[1] = puVar14[1];
        puVar13[2] = puVar14[2];
        uVar7 = uVar7 + 0x10;
        puVar13[3] = puVar14[3];
        param_1 = param_1 + 0x10;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
    }
  }
LAB_1009acd8:
  if ((*(byte *)(*param_2 + 1) >> 5 & 1) != 0) {
    *(undefined4 *)(iVar3 + 0x398) = *(undefined4 *)(uVar2 + 4);
  }
  *(uint *)(iVar3 + 0x39c) = uVar2;
  return *(undefined4 *)(uVar2 + 8);
}


// ==== FUN_1009ad00 @ 1009ad00 ====

void FUN_1009ad00(int param_1,int *param_2)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  ulonglong uVar4;
  undefined8 uVar5;
  
  uVar4 = ZEXT48(&_toc);
  while( true ) {
    while ((byte *)param_2[2] == (byte *)0x0) {
      uVar5 = FUN_1009aa40(param_1,param_2);
      FUN_1009a620(uVar5,param_2);
      if (*param_2 == 0) {
        FUN_1009c0b0();
      }
      if ((*(byte *)(*param_2 + 1) >> 4 & 1) == 0) {
        uVar3 = *(undefined4 *)(param_1 + 0x39c);
      }
      else {
        uVar3 = *(undefined4 *)(param_1 + 0x394);
      }
      *(undefined4 *)(param_1 + 0x3a0) = uVar3;
    }
    bVar1 = *(byte *)param_2[2];
    uVar2 = bVar1 & 0x7f;
    if (uVar2 < 0x1c) break;
    FUN_1009c0b0();
    if ((bVar1 & 0x80) != 0) {
      param_2[2] = 0;
    }
  }
                    /* WARNING: Could not recover jumptable at 0x1009ad94. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)((int)uVar4 + 0x39dc + uVar2 * 4))();
  return;
}


// ==== FUN_1009b610 @ 1009b610 ====

undefined8 FUN_1009b610(undefined8 param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  undefined1 auStack_20 [32];
  
  iVar2 = 0;
  iVar3 = param_2;
  while( true ) {
    if ((int)(uint)*(ushort *)(param_2 + 2) <= iVar2) {
      return 0;
    }
    cVar1 = FUN_1009c110(param_1,*(undefined4 *)(iVar3 + 0xc),auStack_20);
    if (cVar1 != '\0') break;
    iVar3 = iVar3 + 4;
    iVar2 = iVar2 + 1;
  }
  return 1;
}


// ==== FUN_1009b6a0 @ 1009b6a0 ====

void FUN_1009b6a0(void)

{
  undefined1 *local_80 [23];
  undefined1 **local_24;
  
  local_24 = local_80;
  local_80[0] = (undefined1 *)register0x0000000c;
  FUN_1009c0e0();
  FUN_1009c0b0();
  return;
}


// ==== FUN_1009b790 @ 1009b790 ====

undefined4 * FUN_1009b790(undefined4 *param_1,short param_2)

{
  if ((param_1 != (undefined4 *)0x0) && (*param_1 = &PTR_PTR_100b5e90, 0 < param_2)) {
    FUN_1009c3e0();
  }
  return param_1;
}


// ==== FUN_1009b7e0 @ 1009b7e0 ====

undefined4 * FUN_1009b7e0(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_PTR_100b5e80;
    *param_1 = &PTR_PTR_100b5e90;
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== FUN_1009ba00 @ 1009ba00 ====

/* WARNING: Removing unreachable block (ram,0x1009badc) */

void FUN_1009ba00(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  ulonglong uVar3;
  int iVar4;
  byte bVar6;
  uint uVar5;
  undefined4 *puVar7;
  int local_60;
  int local_58;
  uint local_54;
  int local_50;
  undefined4 local_44;
  undefined1 local_40 [64];
  
  uVar3 = ZEXT48(&_toc);
  FUN_1009a620(*(undefined4 *)(param_1 + 0x3a8),&local_58);
  if (local_58 == 0) {
    FUN_1009c0b0();
  }
  iVar4 = (int)uVar3;
  if ((*(byte *)(local_58 + 1) >> 4 & 1) == 0) {
    uVar2 = *(undefined4 *)(param_1 + 0x39c);
  }
  else {
    uVar2 = *(undefined4 *)(param_1 + 0x394);
  }
  *(undefined4 *)(param_1 + 0x3a0) = uVar2;
  if (*(int *)(param_1 + 0x3ac) == 0) {
    iVar1 = *(int *)(param_1 + 0x3a0);
    bVar6 = FUN_1009a860(local_40);
    while( true ) {
      iVar4 = (int)uVar3;
      if (bVar6 == 0xd) break;
      if (bVar6 < 0xd) {
        if (bVar6 == 1) goto LAB_1009bae8;
      }
      else if (bVar6 != 0xf) {
LAB_1009bae8:
        FUN_1009c0b0();
        break;
      }
      bVar6 = FUN_1009a880(local_40);
    }
    puVar7 = (undefined4 *)(iVar1 + *(short *)(local_50 + 2));
    *(undefined4 *)(param_1 + 0x3ac) = puVar7[1];
    *(undefined4 *)(param_1 + 0x3b0) = *puVar7;
    *(undefined4 *)(param_1 + 0x3b4) = 0;
    *(undefined4 **)(param_1 + 0x3b8) = puVar7;
  }
  else {
    *(undefined4 *)(param_1 + 0x3b8) = 0;
  }
  uVar5 = FUN_1009a860(local_40);
  if ((uVar5 & 0xff) < 0x10) {
                    /* WARNING: Could not recover jumptable at 0x1009bbac. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(iVar4 + 0x3a4c + (uVar5 & 0xff) * 4))();
    return;
  }
  FUN_1009c0b0();
  FUN_1009ad00(param_1,&local_58,local_50);
  puVar7 = (undefined4 *)(*(int *)(param_1 + 0x3a0) + (int)*(short *)(local_50 + 8));
  *puVar7 = *(undefined4 *)(param_1 + 0x3b0);
  puVar7[1] = *(undefined4 *)(param_1 + 0x3ac);
  puVar7[2] = *(undefined4 *)(param_1 + 0x3b4);
  if (**(char **)(param_1 + 0x3ac) == '*') {
    puVar7[3] = puVar7 + 4;
    puVar7[4] = **(int **)(param_1 + 0x3b0) + local_60;
  }
  else {
    puVar7[3] = *(int *)(param_1 + 0x3b0) + local_60;
  }
  switchD_1009b884::caseD_1009b840
            (param_1,local_44,(ulonglong)local_54 + (ulonglong)*(ushort *)(local_50 + 6),
             *(undefined1 *)(iVar4 + -0x6e54));
  return;
}


// ==== FUN_1009bcd0 @ 1009bcd0 ====

void FUN_1009bcd0(void)

{
  if (DAT_100ab57c == '\0') {
    switchD_1009bd7c::caseD_1009bea0();
  }
  else {
    switchD_1009bd7c::caseD_1009bd10();
  }
  return;
}


// ==== FUN_1009bf80 @ 1009bf80 ====

void FUN_1009bf80(int *param_1)

{
  if ((*param_1 != 0) && (param_1[2] != 0)) {
    FUN_100a3200(*param_1,0xffffffffffffffff);
  }
  return;
}


// ==== FUN_1009bfd0 @ 1009bfd0 ====

char * FUN_1009bfd0(void)

{
  return s_bad_exception_100b5ea0;
}


// ==== FUN_1009bfe0 @ 1009bfe0 ====

char * FUN_1009bfe0(void)

{
  return s_exception_100b5eb0;
}


// ==== FUN_1009bff0 @ 1009bff0 ====

void FUN_1009bff0(void)

{
  undefined4 *puVar1;
  
  while( true ) {
    if (DAT_100b8b18 == (undefined4 *)0x0) break;
    puVar1 = DAT_100b8b18 + 2;
    DAT_100b8b18 = (undefined4 *)*DAT_100b8b18;
    FUN_100a3200(*puVar1,0xffffffffffffffff);
  }
  return;
}


// ==== FUN_1009c050 @ 1009c050 ====

void FUN_1009c050(void)

{
  FUN_1009c850();
  return;
}


// ==== FUN_1009c080 @ 1009c080 ====

void FUN_1009c080(void)

{
  FUN_1009c0b0();
  return;
}


// ==== FUN_1009c0b0 @ 1009c0b0 ====

void FUN_1009c0b0(void)

{
  FUN_100a3200();
  return;
}


// ==== FUN_1009c0e0 @ 1009c0e0 ====

void FUN_1009c0e0(void)

{
  FUN_100a3200();
  return;
}


// ==== FUN_1009c110 @ 1009c110 ====

undefined8 FUN_1009c110(char *param_1,char *param_2,int *param_3)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  
  *param_3 = 0;
  if (param_2 == (char *)0x0) {
    return 1;
  }
  if (*param_2 == 'P') {
    pcVar3 = param_2 + 1;
    if (*pcVar3 == 'C') {
      pcVar3 = param_2 + 2;
    }
    if (*pcVar3 == 'V') {
      pcVar3 = pcVar3 + 1;
    }
    if ((*pcVar3 == 'v') && ((*param_1 == 'P' || (*param_1 == '*')))) {
      return 1;
    }
  }
  cVar1 = *param_1;
  if ((cVar1 == '*') || ((cVar1 < '*' && (cVar1 == '!')))) {
    pcVar3 = param_1 + 1;
    pcVar4 = param_2 + 1;
    if (*param_1 != *param_2) {
      return 0;
    }
    while( true ) {
      while( true ) {
        cVar1 = *pcVar4;
        pcVar4 = pcVar4 + 1;
        cVar2 = *pcVar3;
        if (cVar2 != cVar1) break;
        pcVar3 = pcVar3 + 1;
        if (cVar2 == '!') {
          iVar5 = 0;
          for (; *pcVar3 != '!'; pcVar3 = pcVar3 + 1) {
            iVar5 = (int)*pcVar3 + iVar5 * 10 + -0x30;
          }
          *param_3 = iVar5;
          return 1;
        }
      }
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '!');
      do {
        cVar1 = *pcVar3;
        pcVar3 = pcVar3 + 1;
      } while (cVar1 != '!');
      if (*pcVar3 == '\0') break;
      pcVar4 = param_2 + 1;
    }
    return 0;
  }
  while( true ) {
    cVar1 = *param_1;
    if (((cVar1 != 'P') && (cVar1 != 'R')) || (cVar1 != *param_2)) {
      while( true ) {
        if (*param_1 != *param_2) {
          return 0;
        }
        if (*param_1 == '\0') break;
        param_1 = param_1 + 1;
        param_2 = param_2 + 1;
      }
      return 1;
    }
    pcVar3 = param_2 + 1;
    pcVar4 = param_1 + 1;
    if (*pcVar3 == 'C') {
      if (*pcVar4 == 'C') {
        pcVar4 = param_1 + 2;
      }
      pcVar3 = param_2 + 2;
    }
    if (*pcVar4 == 'C') break;
    param_1 = pcVar4;
    param_2 = pcVar3;
    if (*pcVar3 == 'V') {
      if (*pcVar4 == 'V') {
        pcVar4 = pcVar4 + 1;
      }
      param_2 = pcVar3 + 1;
      param_1 = pcVar4;
    }
    if (*param_1 == 'V') {
      return 0;
    }
  }
  return 0;
}


// ==== FUN_1009c350 @ 1009c350 ====

longlong FUN_1009c350(longlong param_1)

{
  longlong lVar1;
  
  if (param_1 == 0) {
    param_1 = 4;
  }
  while( true ) {
    lVar1 = FUN_1009d790(param_1);
    if (lVar1 != 0) {
      return lVar1;
    }
    if (DAT_100b8b1c == 0) break;
    FUN_100a3200();
  }
  FUN_1009c430();
  return 0;
}


// ==== FUN_1009c3e0 @ 1009c3e0 ====

void FUN_1009c3e0(int param_1)

{
  if (param_1 != 0) {
    FUN_1009d7d0();
  }
  return;
}


// ==== FUN_1009c430 @ 1009c430 ====

void FUN_1009c430(void)

{
  undefined1 local_8 [8];
  
  if (DAT_100b5eba != '\0') {
    FUN_1009bcd0(PTR_s__std_exception__std_bad_alloc__100ab49c,local_8,PTR_PTR_100ab01c);
  }
  return;
}


// ==== FUN_1009c480 @ 1009c480 ====

undefined4 * FUN_1009c480(undefined4 *param_1,short param_2)

{
  if (param_1 != (undefined4 *)0x0) {
    *param_1 = &PTR_PTR_100b5ee0;
    *param_1 = &PTR_PTR_100b5e90;
    if (0 < param_2) {
      FUN_1009c3e0(param_1);
    }
  }
  return param_1;
}


// ==== FUN_1009c4e0 @ 1009c4e0 ====

char * FUN_1009c4e0(void)

{
  return s_bad_alloc_100b5ef0;
}


// ==== FUN_1009c4f0 @ 1009c4f0 ====

void FUN_1009c4f0(void)

{
  return;
}


// ==== FUN_1009c500 @ 1009c500 ====

undefined ** FUN_1009c500(void)

{
  return &_toc;
}


// ==== FUN_1009c590 @ 1009c590 ====

ulonglong FUN_1009c590(double param_1)

{
  bool bVar1;
  double dVar2;
  
  dVar2 = *(double *)(PTR_DAT_100ab4a0 + 0x10);
  if (param_1 < *(double *)PTR_DAT_100ab4a0) {
    return 0;
  }
  if (*(double *)(PTR_DAT_100ab4a0 + 8) <= param_1) {
    return 0xffffffffffffffff;
  }
  bVar1 = dVar2 <= param_1;
  if (bVar1) {
    param_1 = param_1 - dVar2;
  }
  if (bVar1) {
    return (ulonglong)(uint)(int)param_1 - 0x80000000;
  }
  return (ulonglong)(uint)(int)param_1;
}


// ==== FUN_1009c604 @ 1009c604 ====

void FUN_1009c604(void)

{
  return;
}


// ==== FUN_1009c60c @ 1009c60c ====

void FUN_1009c60c(void)

{
  return;
}


// ==== FUN_1009c610 @ 1009c610 ====

void FUN_1009c610(void)

{
  return;
}


// ==== FUN_1009c618 @ 1009c618 ====

void FUN_1009c618(void)

{
  return;
}


// ==== FUN_1009c654 @ 1009c654 ====

void FUN_1009c654(void)

{
  return;
}


// ==== FUN_1009c65c @ 1009c65c ====

void FUN_1009c65c(void)

{
  return;
}


// ==== FUN_1009c660 @ 1009c660 ====

void FUN_1009c660(void)

{
  return;
}


// ==== FUN_1009c668 @ 1009c668 ====

void FUN_1009c668(void)

{
  return;
}


// ==== FUN_1009c680 @ 1009c680 ====

longlong FUN_1009c680(uint param_1,uint param_2,ulonglong param_3,ulonglong param_4)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  longlong lVar10;
  uint uVar12;
  ulonglong uVar11;
  bool bVar13;
  bool bVar14;
  
  lVar2 = LZCOUNT(param_1);
  if (param_1 == 0) {
    lVar2 = LZCOUNT(param_2) + 0x20;
  }
  lVar10 = LZCOUNT((int)param_3);
  if ((int)param_3 == 0) {
    lVar10 = LZCOUNT((int)param_4) + 0x20;
  }
  if ((uint)lVar10 < (uint)lVar2) {
    return 0;
  }
  lVar10 = 0x40 - (lVar10 + 1);
  uVar3 = (uint)lVar2 + (int)lVar10;
  lVar10 = (0x40 - lVar2) - lVar10;
  uVar12 = (uint)lVar10;
  if ((int)uVar12 < 0x20) {
    uVar1 = param_2 >> (uVar12 & 0x3f) | param_1 << (0x20 - uVar12 & 0x3f);
    uVar6 = (ulonglong)(param_1 >> (uVar12 & 0x3f));
  }
  else {
    uVar1 = param_1 >> (uVar12 - 0x20 & 0x3f);
    uVar6 = 0;
  }
  uVar8 = (ulonglong)uVar1;
  if ((int)uVar3 < 0x20) {
    uVar12 = param_1 << (uVar3 & 0x3f) | param_2 >> (0x20 - uVar3 & 0x3f);
    uVar5 = (ulonglong)(param_2 << (uVar3 & 0x3f));
  }
  else {
    uVar12 = param_2 << (uVar3 - 0x20 & 0x3f);
    uVar5 = 0;
  }
  uVar4 = (ulonglong)uVar12;
  bVar13 = false;
  do {
    bVar14 = CARRY8(uVar5,(ulonglong)bVar13) || CARRY8(uVar5,uVar5 + bVar13);
    uVar5 = uVar5 * 2 + (ulonglong)bVar13;
    uVar7 = (ulonglong)bVar14;
    bVar13 = CARRY8(uVar4,uVar7) || CARRY8(uVar4,uVar4 + uVar7);
    uVar4 = uVar4 * 2 + (ulonglong)bVar14;
    uVar7 = (ulonglong)bVar13;
    uVar9 = uVar8 * 2 + (ulonglong)bVar13;
    uVar7 = uVar6 * 2 + (ulonglong)(CARRY8(uVar8,uVar7) || CARRY8(uVar8,uVar8 + uVar7));
    uVar11 = uVar7 - (param_3 + (uVar9 < param_4));
    uVar6 = uVar7;
    uVar8 = uVar9;
    if (-1 < (longlong)uVar11) {
      uVar6 = uVar11;
      uVar8 = uVar9 - param_4;
    }
    bVar13 = -1 < (longlong)uVar11 ||
             param_3 <= uVar7 && (ulonglong)(uVar9 < param_4) <= uVar7 - param_3;
    lVar10 = lVar10 + -1;
  } while (lVar10 != 0);
  return uVar4 * 2 + (ulonglong)(CARRY8(uVar5,(ulonglong)bVar13) || CARRY8(uVar5,uVar5 + bVar13));
}


// ==== FUN_1009c770 @ 1009c770 ====

ulonglong FUN_1009c770(ulonglong param_1,uint param_2,ulonglong param_3,ulonglong param_4)

{
  uint uVar1;
  longlong lVar2;
  uint uVar3;
  uint uVar5;
  ulonglong uVar4;
  ulonglong uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  ulonglong uVar10;
  longlong lVar11;
  uint uVar13;
  ulonglong uVar12;
  bool bVar14;
  bool bVar15;
  
  uVar5 = (uint)param_1;
  lVar2 = LZCOUNT(uVar5);
  if (uVar5 == 0) {
    lVar2 = LZCOUNT(param_2) + 0x20;
  }
  lVar11 = LZCOUNT((int)param_3);
  if ((int)param_3 == 0) {
    lVar11 = LZCOUNT((int)param_4) + 0x20;
  }
  if ((uint)lVar11 < (uint)lVar2) {
    return param_1;
  }
  lVar11 = 0x40 - (lVar11 + 1);
  uVar3 = (uint)lVar2 + (int)lVar11;
  lVar11 = (0x40 - lVar2) - lVar11;
  uVar13 = (uint)lVar11;
  if ((int)uVar13 < 0x20) {
    uVar1 = param_2 >> (uVar13 & 0x3f) | uVar5 << (0x20 - uVar13 & 0x3f);
    uVar7 = (ulonglong)(uVar5 >> (uVar13 & 0x3f));
  }
  else {
    uVar1 = uVar5 >> (uVar13 - 0x20 & 0x3f);
    uVar7 = 0;
  }
  uVar9 = (ulonglong)uVar1;
  if ((int)uVar3 < 0x20) {
    uVar5 = uVar5 << (uVar3 & 0x3f) | param_2 >> (0x20 - uVar3 & 0x3f);
    uVar6 = (ulonglong)(param_2 << (uVar3 & 0x3f));
  }
  else {
    uVar5 = param_2 << (uVar3 - 0x20 & 0x3f);
    uVar6 = 0;
  }
  uVar4 = (ulonglong)uVar5;
  bVar14 = false;
  do {
    bVar15 = CARRY8(uVar6,(ulonglong)bVar14) || CARRY8(uVar6,uVar6 + bVar14);
    uVar6 = uVar6 * 2 + (ulonglong)bVar14;
    uVar8 = (ulonglong)bVar15;
    bVar14 = CARRY8(uVar4,uVar8) || CARRY8(uVar4,uVar4 + uVar8);
    uVar4 = uVar4 * 2 + (ulonglong)bVar15;
    uVar8 = (ulonglong)bVar14;
    uVar10 = uVar9 * 2 + (ulonglong)bVar14;
    uVar8 = uVar7 * 2 + (ulonglong)(CARRY8(uVar9,uVar8) || CARRY8(uVar9,uVar9 + uVar8));
    uVar12 = uVar8 - (param_3 + (uVar10 < param_4));
    uVar7 = uVar8;
    uVar9 = uVar10;
    if (-1 < (longlong)uVar12) {
      uVar7 = uVar12;
      uVar9 = uVar10 - param_4;
    }
    bVar14 = -1 < (longlong)uVar12 ||
             param_3 <= uVar8 && (ulonglong)(uVar10 < param_4) <= uVar8 - param_3;
    lVar11 = lVar11 + -1;
  } while (lVar11 != 0);
  return uVar7;
}


// ==== FUN_1009c850 @ 1009c850 ====

void FUN_1009c850(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  FUN_100a0630(1);
  ppuVar1[0x1a16] = (undefined *)0x1;
  FUN_1009c890(1);
  return;
}


// ==== FUN_1009c890 @ 1009c890 ====

void FUN_1009c890(undefined8 param_1)

{
  if ((DAT_100b8c28 == 0) && (FUN_1009bff0(), DAT_100b8c24 != 0)) {
    FUN_100a3200();
    DAT_100b8c24 = 0;
  }
  FUN_1009c910(param_1);
  return;
}


// ==== FUN_1009c910 @ 1009c910 ====

void FUN_1009c910(void)

{
  undefined **ppuVar1;
  undefined **local_2c;
  
  ppuVar1 = &_toc;
  while (0 < (int)ppuVar1[-0x1b8f]) {
    ppuVar1[-0x1b8f] = ppuVar1[-0x1b8f] + -1;
    FUN_100a3200();
    ppuVar1 = local_2c;
  }
  if (DAT_100b8c20 != 0) {
    FUN_100a3200();
    DAT_100b8c20 = 0;
  }
  .glue::ExitToShell();
  return;
}


// ==== FUN_1009c9a0 @ 1009c9a0 ====

void FUN_1009c9a0(int param_1,uint param_2)

{
  *(uint *)(param_1 + 0x14) = param_2 | 3;
  *(uint *)(param_1 + (param_2 - 8)) = param_2 | 3;
  FUN_1009cc70(param_1 + 0x18,param_2 - 0x20,param_1,0,0);
  *(uint *)(param_1 + 0x10) = param_2 - 0x20;
  *(undefined4 *)(param_1 + ((*(uint *)(param_1 + 0x14) & 0xfffffff0) - 4)) = 0;
  FUN_1009cb10(param_1,param_1 + 0x18);
  return;
}


// ==== FUN_1009ca30 @ 1009ca30 ====

uint * FUN_1009ca30(int param_1,uint param_2)

{
  uint *puVar1;
  uint uVar2;
  uint uVar3;
  uint *puVar4;
  
  puVar1 = *(uint **)(param_1 + ((*(uint *)(param_1 + 0x14) & 0xfffffff0) - 4));
  if (puVar1 == (uint *)0x0) {
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  else {
    uVar2 = *puVar1 & 0xfffffff0;
    puVar4 = puVar1;
    uVar3 = uVar2;
    do {
      if (param_2 <= uVar3) {
        if (0x5f < uVar3 - param_2) {
          FUN_1009ccc0(puVar4);
        }
        *(uint *)(param_1 + ((*(uint *)(param_1 + 0x14) & 0xfffffff0) - 4)) = puVar4[3];
        FUN_1009cbf0(param_1,puVar4);
        return puVar4;
      }
      puVar4 = (uint *)puVar4[3];
      uVar3 = *puVar4 & 0xfffffff0;
      if (uVar2 < uVar3) {
        uVar2 = uVar3;
      }
    } while (puVar4 != puVar1);
    *(uint *)(param_1 + 0x10) = uVar2;
  }
  return (uint *)0x0;
}


// ==== FUN_1009cb10 @ 1009cb10 ====

void FUN_1009cb10(int param_1,uint *param_2)

{
  uint *puVar2;
  undefined8 uVar1;
  uint uVar3;
  
  uVar3 = *param_2 & 0xfffffff0;
  *param_2 = *param_2 & 0xfffffffd;
  puVar2 = (uint *)((int)param_2 + uVar3);
  *puVar2 = *puVar2 & 0xfffffffb;
  puVar2[-1] = uVar3;
  puVar2 = (uint *)(param_1 + ((*(uint *)(param_1 + 0x14) & 0xfffffff0) - 4));
  if (*puVar2 == 0) {
    *puVar2 = (uint)param_2;
    param_2[2] = (uint)param_2;
    param_2[3] = (uint)param_2;
  }
  else {
    uVar3 = *(uint *)(*puVar2 + 8);
    param_2[2] = uVar3;
    *(uint **)(uVar3 + 0xc) = param_2;
    param_2[3] = *puVar2;
    *(uint **)(*puVar2 + 8) = param_2;
    *puVar2 = (uint)param_2;
    uVar1 = FUN_1009cd60(param_2,puVar2);
    *puVar2 = (uint)uVar1;
    FUN_1009cdf0(uVar1,puVar2);
  }
  if (*(uint *)(param_1 + 0x10) < (*(uint *)*puVar2 & 0xfffffff0)) {
    *(uint *)(param_1 + 0x10) = *(uint *)*puVar2 & 0xfffffff0;
  }
  return;
}


// ==== FUN_1009cbf0 @ 1009cbf0 ====

void FUN_1009cbf0(int param_1,uint *param_2)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = *param_2;
  *param_2 = uVar1 | 2;
  uVar1 = uVar1 & 0xfffffff0;
  *(uint *)((int)param_2 + uVar1) = *(uint *)((int)param_2 + uVar1) | 4;
  iVar2 = (*(uint *)(param_1 + 0x14) & 0xfffffff0) - 4;
  if (*(uint **)(param_1 + iVar2) == param_2) {
    *(uint *)(param_1 + iVar2) = param_2[3];
  }
  if (*(uint **)(param_1 + iVar2) == param_2) {
    *(undefined4 *)(param_1 + iVar2) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0;
    return;
  }
  *(uint *)(param_2[3] + 8) = param_2[2];
  *(uint *)(param_2[2] + 0xc) = param_2[3];
  return;
}


// ==== FUN_1009cc70 @ 1009cc70 ====

void FUN_1009cc70(uint *param_1,uint param_2,uint param_3,int param_4,int param_5)

{
  param_1[1] = param_3 | 1;
  *param_1 = param_2;
  if (param_4 != 0) {
    *param_1 = *param_1 | 4;
  }
  if (param_5 == 0) {
    *(uint *)((int)param_1 + (param_2 - 4)) = param_2;
    return;
  }
  *param_1 = *param_1 | 2;
  *(uint *)((int)param_1 + param_2) = *(uint *)((int)param_1 + param_2) | 4;
  return;
}


// ==== FUN_1009ccc0 @ 1009ccc0 ====

uint FUN_1009ccc0(uint *param_1,int param_2)

{
  uint uVar1;
  uint uVar2;
  bool bVar3;
  bool bVar4;
  uint uVar5;
  
  uVar5 = (int)param_1 + param_2;
  uVar1 = *param_1;
  uVar2 = param_1[1];
  bVar3 = (uVar1 & 2) == 0;
  bVar4 = !bVar3;
  FUN_1009cc70(param_1,param_2,uVar2 & 0xfffffffe,uVar1 & 4,bVar4);
  FUN_1009cc70(uVar5,(uVar1 & 0xfffffff0) - param_2,uVar2 & 0xfffffffe,bVar4,bVar4);
  if (bVar3) {
    uVar1 = param_1[3];
    *(uint *)(uVar5 + 0xc) = uVar1;
    *(uint *)(uVar1 + 8) = uVar5;
    *(uint **)(uVar5 + 8) = param_1;
    param_1[3] = uVar5;
  }
  return uVar5;
}


// ==== FUN_1009cd60 @ 1009cd60 ====

uint * FUN_1009cd60(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint *puVar5;
  
  if ((*param_1 & 4) != 0) {
    return param_1;
  }
  uVar1 = param_1[-1];
  if ((uVar1 & 2) != 0) {
    return param_1;
  }
  puVar5 = (uint *)((int)param_1 - uVar1);
  uVar2 = *puVar5;
  uVar3 = uVar2 & 0xf;
  *puVar5 = uVar3;
  *puVar5 = uVar1 + (*param_1 & 0xfffffff0) & 0xfffffff0 | uVar3;
  if ((uVar2 & 2) == 0) {
    iVar4 = uVar1 + (*param_1 & 0xfffffff0);
    *(int *)((int)puVar5 + iVar4 + -4) = iVar4;
  }
  if ((uint *)*param_2 == param_1) {
    *param_2 = ((uint *)*param_2)[3];
  }
  *(uint *)(param_1[3] + 8) = param_1[2];
  *(uint *)(*(int *)(param_1[3] + 8) + 0xc) = param_1[3];
  return puVar5;
}


// ==== FUN_1009cdf0 @ 1009cdf0 ====

void FUN_1009cdf0(uint *param_1,uint *param_2)

{
  uint uVar1;
  uint uVar2;
  uint *puVar3;
  
  uVar1 = *param_1;
  puVar3 = (uint *)((int)param_1 + (uVar1 & 0xfffffff0));
  if ((*puVar3 & 2) != 0) {
    return;
  }
  uVar2 = (uVar1 & 0xfffffff0) + (*puVar3 & 0xfffffff0);
  *param_1 = uVar2 | uVar1 & 0xf;
  if ((uVar1 & 2) == 0) {
    *(uint *)((int)param_1 + (uVar2 - 4)) = uVar2;
  }
  if ((*param_1 & 2) == 0) {
    *(uint *)((int)param_1 + uVar2) = *(uint *)((int)param_1 + uVar2) & 0xfffffffb;
  }
  else {
    *(uint *)((int)param_1 + uVar2) = *(uint *)((int)param_1 + uVar2) | 4;
  }
  if ((uint *)*param_2 == puVar3) {
    *param_2 = ((uint *)*param_2)[3];
  }
  if ((uint *)*param_2 == puVar3) {
    *param_2 = 0;
  }
  *(uint *)(puVar3[3] + 8) = puVar3[2];
  *(uint *)(puVar3[2] + 0xc) = puVar3[3];
  return;
}


// ==== FUN_1009cea0 @ 1009cea0 ====

void FUN_1009cea0(int *param_1,int *param_2)

{
  int iVar1;
  
  if ((int *)*param_1 == (int *)0x0) {
    *param_1 = (int)param_2;
    *param_2 = (int)param_2;
    param_2[1] = (int)param_2;
    return;
  }
  iVar1 = *(int *)*param_1;
  *param_2 = iVar1;
  *(int **)(iVar1 + 4) = param_2;
  param_2[1] = *param_1;
  *(int **)*param_1 = param_2;
  *param_1 = (int)param_2;
  return;
}


// ==== FUN_1009cee0 @ 1009cee0 ====

int * FUN_1009cee0(undefined4 *param_1,int *param_2)

{
  int iVar1;
  int *piVar2;
  
  piVar2 = (int *)param_2[1];
  if (piVar2 == param_2) {
    piVar2 = (int *)0x0;
  }
  if ((int *)*param_1 == param_2) {
    *param_1 = piVar2;
  }
  if (piVar2 != (int *)0x0) {
    iVar1 = *param_2;
    *piVar2 = iVar1;
    *(int **)(iVar1 + 4) = piVar2;
  }
  param_2[1] = 0;
  *param_2 = 0;
  return piVar2;
}


// ==== FUN_1009cf30 @ 1009cf30 ====

longlong FUN_1009cf30(undefined8 param_1,longlong param_2)

{
  longlong lVar1;
  ulonglong uVar2;
  
  uVar2 = param_2 + 0x2fU & 0xfffffff0;
  if (uVar2 < 0x10000) {
    uVar2 = 0x10000;
  }
  lVar1 = FUN_1009ddc0(uVar2);
  if (lVar1 == 0) {
    lVar1 = 0;
  }
  else {
    FUN_1009c9a0(lVar1,uVar2);
    FUN_1009cea0(param_1,lVar1);
  }
  return lVar1;
}


// ==== FUN_1009cfc0 @ 1009cfc0 ====

longlong FUN_1009cfc0(int *param_1,int param_2)

{
  int iVar3;
  longlong lVar1;
  ulonglong uVar2;
  uint uVar4;
  
  uVar4 = param_2 + 0x17U & 0xfffffff0;
  if (uVar4 < 0x60) {
    uVar4 = 0x60;
  }
  iVar3 = *param_1;
  if (iVar3 == 0) {
    iVar3 = FUN_1009cf30(param_1,uVar4);
  }
  if (iVar3 == 0) {
    lVar1 = 0;
  }
  else {
    do {
      if ((uVar4 <= *(uint *)(iVar3 + 0x10)) &&
         (uVar2 = FUN_1009ca30(iVar3,uVar4), (uVar2 & 0xffffffff) != 0)) {
        *param_1 = iVar3;
        goto LAB_1009d07c;
      }
      iVar3 = *(int *)(iVar3 + 4);
    } while (iVar3 != *param_1);
    uVar2 = FUN_1009cf30(param_1,uVar4);
    if ((uVar2 & 0xffffffff) == 0) {
      lVar1 = 0;
    }
    else {
      uVar2 = FUN_1009ca30(uVar2,uVar4);
LAB_1009d07c:
      lVar1 = uVar2 + 8;
    }
  }
  return lVar1;
}


// ==== FUN_1009d0a0 @ 1009d0a0 ====

longlong FUN_1009d0a0(int *param_1,int param_2,uint *param_3)

{
  uint uVar1;
  ulonglong uVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = param_2 + 0x17U & 0xfffffff0;
  if (uVar3 < 0x60) {
    uVar3 = 0x60;
  }
  *param_3 = 0;
  iVar4 = *param_1;
  if (iVar4 != 0) {
    do {
      if ((uVar3 <= *(uint *)(iVar4 + 0x10)) &&
         (uVar2 = FUN_1009ca30(iVar4,uVar3), (uVar2 & 0xffffffff) != 0)) {
        *param_1 = iVar4;
        return uVar2 + 8;
      }
      if ((8 < *(uint *)(iVar4 + 0x10)) && (uVar1 = *(uint *)(iVar4 + 0x10) - 8, *param_3 < uVar1))
      {
        *param_3 = uVar1;
      }
      iVar4 = *(int *)(iVar4 + 4);
    } while (iVar4 != *param_1);
  }
  return 0;
}


// ==== FUN_1009d180 @ 1009d180 ====

void FUN_1009d180(undefined8 param_1,int param_2)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = *(uint *)(param_2 + -4) & 0xfffffffe;
  FUN_1009cb10(uVar2);
  bVar1 = false;
  if (((*(uint *)(uVar2 + 0x18) & 2) == 0) &&
     ((*(uint *)(uVar2 + 0x18) & 0xfffffff0) == (*(uint *)(uVar2 + 0x14) & 0xfffffff0) - 0x20)) {
    bVar1 = true;
  }
  if (bVar1) {
    FUN_1009cee0(param_1,uVar2);
    FUN_1009ddf0(uVar2);
  }
  return;
}


// ==== FUN_1009d210 @ 1009d210 ====

void FUN_1009d210(int *param_1,int param_2,int *param_3,int param_4,int *param_5,ulonglong param_6)

{
  int iVar1;
  ulonglong uVar2;
  undefined *puVar3;
  int *piVar5;
  int *piVar6;
  longlong lVar4;
  ulonglong uVar7;
  ulonglong uVar8;
  uint uVar9;
  ulonglong uVar10;
  
  puVar3 = PTR_DAT_100ab4ac;
  *param_1 = param_2;
  iVar1 = *(int *)(puVar3 + param_4 * 4);
  param_1[1] = (int)param_3;
  uVar9 = iVar1 + 4;
  uVar8 = (param_6 & 0xffffffff) / (ulonglong)uVar9;
  *(int **)(param_2 + 4) = param_1;
  *param_3 = (int)param_1;
  param_1[2] = iVar1;
  uVar7 = 0;
  piVar6 = param_5;
  if ((uVar8 - 1 & 0xffffffff) != 0) {
    if (8 < (uVar8 - 1 & 0xffffffff)) {
      uVar10 = (uVar8 - 2 & 0xffffffff) >> 3;
      uVar2 = uVar8 - 9 & 0xffffffff;
      while (uVar2 != 0) {
        *piVar6 = (int)param_1;
        piVar5 = (int *)((int)piVar6 + uVar9);
        piVar6[1] = (int)piVar5;
        piVar6 = (int *)((int)piVar5 + uVar9);
        *piVar5 = (int)param_1;
        uVar7 = uVar7 + 8;
        piVar5[1] = (int)piVar6;
        piVar5 = (int *)((int)piVar6 + uVar9);
        *piVar6 = (int)param_1;
        piVar6[1] = (int)piVar5;
        piVar6 = (int *)((int)piVar5 + uVar9);
        *piVar5 = (int)param_1;
        piVar5[1] = (int)piVar6;
        piVar5 = (int *)((int)piVar6 + uVar9);
        *piVar6 = (int)param_1;
        piVar6[1] = (int)piVar5;
        piVar6 = (int *)((int)piVar5 + uVar9);
        *piVar5 = (int)param_1;
        piVar5[1] = (int)piVar6;
        piVar5 = (int *)((int)piVar6 + uVar9);
        *piVar6 = (int)param_1;
        piVar6[1] = (int)piVar5;
        piVar6 = (int *)((int)piVar5 + uVar9);
        *piVar5 = (int)param_1;
        piVar5[1] = (int)piVar6;
        uVar10 = uVar10 - 1;
        uVar2 = uVar10;
      }
    }
    lVar4 = (uVar8 - 1) - uVar7;
    piVar5 = piVar6;
    if ((uVar7 & 0xffffffff) < (uVar8 - 1 & 0xffffffff)) {
      do {
        *piVar5 = (int)param_1;
        piVar6 = (int *)((int)piVar5 + uVar9);
        piVar5[1] = (int)piVar6;
        lVar4 = lVar4 + -1;
        piVar5 = piVar6;
      } while (lVar4 != 0);
    }
  }
  *piVar6 = (int)param_1;
  piVar6[1] = 0;
  param_1[3] = (int)param_5;
  param_1[4] = 0;
  return;
}


// ==== FUN_1009d340 @ 1009d340 ====

void FUN_1009d340(undefined8 param_1)

{
  FUN_1009dc40(param_1,0,0x34);
  return;
}


// ==== FUN_1009d370 @ 1009d370 ====

undefined * FUN_1009d370(void)

{
  undefined **ppuVar1;
  
  ppuVar1 = &_toc;
  if (DAT_100ab598 == '\0') {
    FUN_1009d340(&DAT_100b8c30);
    *(undefined1 *)(ppuVar1 + -0x1b8e) = 1;
  }
  return &DAT_100b8c30;
}


// ==== FUN_1009d3c0 @ 1009d3c0 ====

int FUN_1009d3c0(int param_1,uint param_2)

{
  int *piVar1;
  undefined *puVar2;
  uint *puVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  int iVar6;
  int iVar7;
  int unaff_r31;
  uint local_28 [10];
  
  puVar2 = PTR_DAT_100ab4ac;
  iVar7 = 0;
  for (puVar3 = (uint *)PTR_DAT_100ab4ac; *puVar3 < param_2; puVar3 = puVar3 + 1) {
    iVar7 = iVar7 + 1;
  }
  piVar1 = (int *)(param_1 + iVar7 * 8 + 4);
  if ((piVar1[1] == 0) || (*(int *)(piVar1[1] + 0xc) == 0)) {
    iVar6 = iVar7 * 4;
    uVar5 = 0xfe4 / (ulonglong)(*(int *)(PTR_DAT_100ab4ac + iVar6) + 4);
    uVar4 = uVar5;
    if (0x100 < uVar5) {
      uVar5 = 0x100;
      uVar4 = uVar5;
    }
    while ((9 < uVar5 &&
           (unaff_r31 = FUN_1009d0a0(param_1,(longlong)(int)uVar5 *
                                             (longlong)(*(int *)(puVar2 + iVar6) + 4) + 0x1c,
                                     local_28), unaff_r31 == 0))) {
      if (local_28[0] < 0x1d) {
        uVar5 = 0;
      }
      else {
        uVar5 = (ulonglong)(local_28[0] - 0x1c) / (ulonglong)(*(int *)(puVar2 + iVar6) + 4);
      }
    }
    if (((unaff_r31 == 0) && (uVar5 < uVar4)) &&
       (unaff_r31 = FUN_1009cfc0(param_1,(longlong)(int)uVar4 *
                                         (longlong)(*(int *)(puVar2 + iVar6) + 4) + 0x1c),
       unaff_r31 == 0)) {
      return 0;
    }
    if ((*(uint *)(unaff_r31 + -4) & 1) == 0) {
      uVar4 = (ulonglong)*(uint *)(*(uint *)(unaff_r31 + -4) + 8);
    }
    else {
      uVar4 = ((ulonglong)*(uint *)(unaff_r31 + -8) & 0xfffffff0) - 8;
    }
    if (piVar1[1] == 0) {
      piVar1[1] = unaff_r31;
      *piVar1 = unaff_r31;
    }
    FUN_1009d210(unaff_r31,*piVar1,piVar1[1],iVar7,unaff_r31 + 0x1c,uVar4 - 0x1c);
    piVar1[1] = unaff_r31;
  }
  iVar7 = *(int *)(piVar1[1] + 0xc);
  *(undefined4 *)(piVar1[1] + 0xc) = *(undefined4 *)(iVar7 + 4);
  *(int *)(piVar1[1] + 0x10) = *(int *)(piVar1[1] + 0x10) + 1;
  if (*(int *)(piVar1[1] + 0xc) == 0) {
    piVar1[1] = *(int *)(piVar1[1] + 4);
    *piVar1 = *(int *)(*piVar1 + 4);
  }
  return iVar7 + 4;
}


// ==== FUN_1009d580 @ 1009d580 ====

void FUN_1009d580(int param_1,int *param_2,uint param_3)

{
  int *piVar1;
  int *piVar2;
  uint uVar3;
  int *piVar4;
  uint *puVar5;
  int iVar6;
  
  iVar6 = 0;
  for (puVar5 = (uint *)PTR_DAT_100ab4ac; *puVar5 < param_3; puVar5 = puVar5 + 1) {
    iVar6 = iVar6 + 1;
  }
  piVar1 = (int *)param_2[-1];
  piVar4 = (int *)(param_1 + iVar6 * 8 + 4);
  if (piVar1[3] == 0) {
    if ((int *)piVar4[1] != piVar1) {
      if ((int *)*piVar4 == piVar1) {
        piVar4[1] = *(int *)piVar4[1];
        *piVar4 = *(int *)*piVar4;
      }
      else {
        *(int *)(*piVar1 + 4) = piVar1[1];
        *(int *)piVar1[1] = *piVar1;
        piVar2 = (int *)piVar4[1];
        piVar1[1] = (int)piVar2;
        iVar6 = *piVar2;
        *piVar1 = iVar6;
        *(int **)(iVar6 + 4) = piVar1;
        *(int **)piVar1[1] = piVar1;
        piVar4[1] = (int)piVar1;
      }
    }
  }
  *param_2 = piVar1[3];
  piVar1[3] = (int)(param_2 + -1);
  uVar3 = piVar1[4];
  piVar1[4] = (int)((ulonglong)uVar3 - 1);
  if ((ulonglong)uVar3 - 1 == 0) {
    if ((int *)piVar4[1] == piVar1) {
      piVar4[1] = piVar1[1];
    }
    if ((int *)*piVar4 == piVar1) {
      *piVar4 = *piVar1;
    }
    *(int *)(*piVar1 + 4) = piVar1[1];
    *(int *)piVar1[1] = *piVar1;
    if ((int *)piVar4[1] == piVar1) {
      piVar4[1] = 0;
    }
    if ((int *)*piVar4 == piVar1) {
      *piVar4 = 0;
    }
    FUN_1009d180();
  }
  return;
}


// ==== FUN_1009d6d0 @ 1009d6d0 ====

undefined8 FUN_1009d6d0(undefined8 param_1,uint param_2)

{
  undefined8 uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else if (param_2 < 0xffffffb8) {
    if (param_2 < 0x4d) {
      uVar1 = FUN_1009d3c0();
    }
    else {
      uVar1 = FUN_1009cfc0();
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


// ==== FUN_1009d730 @ 1009d730 ====

void FUN_1009d730(undefined8 param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 != 0) {
    if ((*(uint *)(param_2 + -4) & 1) == 0) {
      uVar1 = *(uint *)(*(uint *)(param_2 + -4) + 8);
    }
    else {
      uVar1 = (*(uint *)(param_2 + -8) & 0xfffffff0) - 8;
    }
    if (uVar1 < 0x4d) {
      FUN_1009d580();
    }
    else {
      FUN_1009d180();
    }
  }
  return;
}


// ==== FUN_1009d790 @ 1009d790 ====

void FUN_1009d790(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = FUN_1009d370();
  FUN_1009d6d0(uVar1,param_1);
  return;
}


// ==== FUN_1009d7d0 @ 1009d7d0 ====

void FUN_1009d7d0(undefined8 param_1)

{
  undefined8 uVar1;
  
  uVar1 = FUN_1009d370();
  FUN_1009d730(uVar1,param_1);
  return;
}


// ==== FUN_1009d810 @ 1009d810 ====

undefined8 FUN_1009d810(short *param_1,char *param_2,int param_3)

{
  if (param_2 == (char *)0x0) {
    return 0;
  }
  if (param_3 == 0) {
    return 0xffffffffffffffff;
  }
  if (param_1 != (short *)0x0) {
    *param_1 = (short)*param_2;
  }
  if (*param_2 == '\0') {
    return 0;
  }
  return 1;
}


// ==== FUN_1009d860 @ 1009d860 ====

undefined8 FUN_1009d860(undefined1 *param_1,undefined1 param_2)

{
  if (param_1 == (undefined1 *)0x0) {
    return 0;
  }
  *param_1 = param_2;
  return 1;
}


// ==== FUN_1009d880 @ 1009d880 ====

void FUN_1009d880(void)

{
  FUN_100a3200();
  return;
}


// ==== FUN_1009d8b0 @ 1009d8b0 ====

uint FUN_1009d8b0(int param_1,short *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  undefined1 auStack_28 [40];
  
  uVar2 = 0;
  if ((param_1 == 0) || (param_2 == (short *)0x0)) {
    uVar2 = 0;
  }
  else {
    for (; uVar2 <= param_3; uVar2 = uVar2 + iVar1) {
      if (*param_2 == 0) {
        *(undefined1 *)(param_1 + uVar2) = 0;
        return uVar2;
      }
      param_2 = param_2 + 1;
      iVar1 = FUN_1009d880(auStack_28);
      if (param_3 < uVar2 + iVar1) {
        return uVar2;
      }
      FUN_100a0720(param_1 + uVar2,auStack_28,iVar1);
    }
  }
  return uVar2;
}


// ==== FUN_1009d960 @ 1009d960 ====

void FUN_1009d960(undefined1 *param_1,undefined1 *param_2,ulonglong param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  undefined4 *puVar3;
  undefined8 *puVar4;
  undefined1 *puVar5;
  ulonglong uVar6;
  undefined4 *puVar7;
  undefined8 *puVar8;
  undefined1 *puVar9;
  ulonglong uVar10;
  ulonglong uVar11;
  
  if (0x1f < (param_3 & 0xffffffff)) {
    if (((uint)param_1 & 7) != 0) {
      puVar5 = param_2 + -1;
      do {
        param_2 = puVar5;
        puVar5 = param_2 + 1;
        param_3 = param_3 - 1;
        *param_1 = *puVar5;
        param_1 = param_1 + 1;
      } while (((uint)param_1 & 7) != 0);
      param_2 = param_2 + 2;
    }
    if (((uint)param_2 & 7) == 0) {
      uVar6 = (param_3 & 0xffffffff) >> 3;
      uVar10 = 0;
      puVar8 = (undefined8 *)(param_1 + -8);
      puVar4 = (undefined8 *)(param_2 + -8);
      if (uVar6 != 0) {
        if (8 < uVar6) {
          uVar11 = (uVar6 - 1 & 0xffffffff) >> 3;
          uVar1 = uVar6 - 8 & 0xffffffff;
          while (uVar1 != 0) {
            param_3 = param_3 - 0x40;
            uVar10 = uVar10 + 8;
            puVar8[1] = puVar4[1];
            puVar8[2] = puVar4[2];
            puVar8[3] = puVar4[3];
            puVar8[4] = puVar4[4];
            puVar8[5] = puVar4[5];
            puVar8[6] = puVar4[6];
            puVar8[7] = puVar4[7];
            puVar4 = puVar4 + 8;
            puVar8 = puVar8 + 8;
            *puVar8 = *puVar4;
            uVar11 = uVar11 - 1;
            uVar1 = uVar11;
          }
        }
        lVar2 = uVar6 - uVar10;
        if ((uVar10 & 0xffffffff) < uVar6) {
          do {
            puVar4 = puVar4 + 1;
            param_3 = param_3 - 8;
            puVar8 = puVar8 + 1;
            *puVar8 = *puVar4;
            lVar2 = lVar2 + -1;
          } while (lVar2 != 0);
        }
      }
      puVar4 = puVar4 + 1;
      puVar8 = puVar8 + 1;
    }
    else {
      uVar6 = (param_3 & 0xffffffff) >> 2;
      uVar10 = 0;
      puVar7 = (undefined4 *)(param_1 + -4);
      puVar3 = (undefined4 *)(param_2 + -4);
      if (uVar6 != 0) {
        if (8 < uVar6) {
          uVar11 = (uVar6 - 1 & 0xffffffff) >> 3;
          uVar1 = uVar6 - 8 & 0xffffffff;
          while (uVar1 != 0) {
            param_3 = param_3 - 0x20;
            uVar10 = uVar10 + 8;
            puVar7[1] = puVar3[1];
            puVar7[2] = puVar3[2];
            puVar7[3] = puVar3[3];
            puVar7[4] = puVar3[4];
            puVar7[5] = puVar3[5];
            puVar7[6] = puVar3[6];
            puVar7[7] = puVar3[7];
            puVar3 = puVar3 + 8;
            puVar7 = puVar7 + 8;
            *puVar7 = *puVar3;
            uVar11 = uVar11 - 1;
            uVar1 = uVar11;
          }
        }
        lVar2 = uVar6 - uVar10;
        if ((uVar10 & 0xffffffff) < uVar6) {
          do {
            puVar3 = puVar3 + 1;
            param_3 = param_3 - 4;
            puVar7 = puVar7 + 1;
            *puVar7 = *puVar3;
            lVar2 = lVar2 + -1;
          } while (lVar2 != 0);
        }
      }
      puVar4 = (undefined8 *)(puVar3 + 1);
      puVar8 = (undefined8 *)(puVar7 + 1);
    }
    uVar6 = 0;
    puVar5 = (undefined1 *)((int)puVar4 + -1);
    puVar9 = (undefined1 *)((int)puVar8 + -1);
    if ((param_3 & 0xffffffff) == 0) {
      return;
    }
    if (8 < (param_3 & 0xffffffff)) {
      uVar10 = (param_3 - 1 & 0xffffffff) >> 3;
      uVar11 = param_3 - 8 & 0xffffffff;
      while (uVar11 != 0) {
        uVar6 = uVar6 + 8;
        puVar9[1] = puVar5[1];
        puVar9[2] = puVar5[2];
        puVar9[3] = puVar5[3];
        puVar9[4] = puVar5[4];
        puVar9[5] = puVar5[5];
        puVar9[6] = puVar5[6];
        puVar9[7] = puVar5[7];
        puVar5 = puVar5 + 8;
        puVar9 = puVar9 + 8;
        *puVar9 = *puVar5;
        uVar10 = uVar10 - 1;
        uVar11 = uVar10;
      }
    }
    lVar2 = param_3 - uVar6;
    if ((param_3 & 0xffffffff) <= (uVar6 & 0xffffffff)) {
      return;
    }
    do {
      puVar5 = puVar5 + 1;
      puVar9 = puVar9 + 1;
      *puVar9 = *puVar5;
      lVar2 = lVar2 + -1;
    } while (lVar2 != 0);
    return;
  }
  if ((param_3 & 0xffffffff) == 0) {
    return;
  }
  param_1 = param_1 + -1;
  param_2 = param_2 + -1;
  uVar6 = 0;
  if ((param_3 & 0xffffffff) == 0) {
    return;
  }
  if (8 < (param_3 & 0xffffffff)) {
    uVar10 = (param_3 - 1 & 0xffffffff) >> 3;
    uVar11 = param_3 - 8 & 0xffffffff;
    while (uVar11 != 0) {
      uVar6 = uVar6 + 8;
      param_1[1] = param_2[1];
      param_1[2] = param_2[2];
      param_1[3] = param_2[3];
      param_1[4] = param_2[4];
      param_1[5] = param_2[5];
      param_1[6] = param_2[6];
      param_1[7] = param_2[7];
      param_2 = param_2 + 8;
      param_1 = param_1 + 8;
      *param_1 = *param_2;
      uVar10 = uVar10 - 1;
      uVar11 = uVar10;
    }
  }
  lVar2 = param_3 - uVar6;
  if ((param_3 & 0xffffffff) <= (uVar6 & 0xffffffff)) {
    return;
  }
  do {
    param_2 = param_2 + 1;
    param_1 = param_1 + 1;
    *param_1 = *param_2;
    lVar2 = lVar2 + -1;
  } while (lVar2 != 0);
  return;
}


// ==== FUN_1009dc40 @ 1009dc40 ====

undefined8 FUN_1009dc40(undefined8 param_1)

{
  FUN_1009dd00();
  return param_1;
}


// ==== FUN_1009dc80 @ 1009dc80 ====

char * FUN_1009dc80(int param_1,char param_2,longlong param_3)

{
  char *pcVar1;
  
  pcVar1 = (char *)(param_1 + -1);
  param_3 = param_3 + 1;
  do {
    param_3 = param_3 + -1;
    if (param_3 == 0) {
      return (char *)0x0;
    }
    pcVar1 = pcVar1 + 1;
  } while (*pcVar1 != param_2);
  return pcVar1;
}


// ==== FUN_1009dcb0 @ 1009dcb0 ====

undefined8 FUN_1009dcb0(int param_1,int param_2,longlong param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)(param_1 + -1);
  pbVar1 = (byte *)(param_2 + -1);
  param_3 = param_3 + 1;
  do {
    param_3 = param_3 + -1;
    if (param_3 == 0) {
      return 0;
    }
    pbVar2 = pbVar2 + 1;
    pbVar1 = pbVar1 + 1;
  } while (*pbVar2 == *pbVar1);
  if (*pbVar2 < *pbVar1) {
    return 0xffffffffffffffff;
  }
  return 1;
}


// ==== FUN_1009dd00 @ 1009dd00 ====

void FUN_1009dd00(longlong param_1,ulonglong param_2,ulonglong param_3)

{
  int iVar1;
  ulonglong uVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  undefined4 uVar6;
  
  uVar5 = param_2 & 0xff;
  uVar4 = param_1 - 1;
  if (0x1f < (param_3 & 0xffffffff)) {
    uVar2 = ~uVar4 & 3;
    if (uVar2 != 0) {
      param_3 = param_3 - uVar2;
      do {
        uVar2 = uVar2 - 1;
        uVar4 = uVar4 + 1;
        *(undefined1 *)uVar4 = (char)param_2;
      } while (uVar2 != 0);
    }
    if (uVar5 != 0) {
      uVar5 = uVar5 | (param_2 & 0xff) << 8 | (param_2 & 0xff) << 0x18 | (param_2 & 0xff) << 0x10;
    }
    lVar3 = uVar4 - 3;
    uVar6 = (undefined4)uVar5;
    for (uVar4 = (param_3 & 0xffffffff) >> 5; uVar4 != 0; uVar4 = uVar4 - 1) {
      iVar1 = (int)lVar3;
      *(undefined4 *)(iVar1 + 4) = uVar6;
      *(undefined4 *)(iVar1 + 8) = uVar6;
      *(undefined4 *)(iVar1 + 0xc) = uVar6;
      *(undefined4 *)(iVar1 + 0x10) = uVar6;
      *(undefined4 *)(iVar1 + 0x14) = uVar6;
      *(undefined4 *)(iVar1 + 0x18) = uVar6;
      *(undefined4 *)(iVar1 + 0x1c) = uVar6;
      lVar3 = lVar3 + 0x20;
      *(undefined4 *)lVar3 = uVar6;
    }
    for (uVar4 = (param_3 & 0xffffffff) >> 2 & 7; uVar4 != 0; uVar4 = uVar4 - 1) {
      lVar3 = lVar3 + 4;
      *(undefined4 *)lVar3 = uVar6;
    }
    uVar4 = lVar3 + 3;
    param_3 = param_3 & 3;
  }
  if ((param_3 & 0xffffffff) == 0) {
    return;
  }
  do {
    param_3 = param_3 - 1;
    uVar4 = uVar4 + 1;
    *(undefined1 *)uVar4 = (char)uVar5;
  } while (param_3 != 0);
  return;
}


// ==== FUN_1009ddc0 @ 1009ddc0 ====

void FUN_1009ddc0(void)

{
  .glue::NewPtr();
  return;
}


// ==== FUN_1009ddf0 @ 1009ddf0 ====

void FUN_1009ddf0(void)

{
  .glue::DisposePtr();
  return;
}


// ==== FUN_1009de20 @ 1009de20 ====

/* WARNING: Removing unreachable block (ram,0x1009dfac) */
/* WARNING: Removing unreachable block (ram,0x1009dfd4) */

char * FUN_1009de20(char *param_1,int *param_2,uint *param_3)

{
  char cVar1;
  uint *puVar2;
  bool bVar3;
  uint3 uVar4;
  char *pcVar5;
  ushort uVar6;
  char *pcVar7;
  uint uVar8;
  uint uVar9;
  undefined4 local_58;
  undefined4 local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  char *local_44;
  char *local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  undefined4 local_20;
  
  uVar4 = local_54._1_3_;
  cVar1 = param_1[1];
  local_58 = 0x1000000;
  local_54 = (uint)local_54._1_3_;
  local_50 = 0;
  local_4c = 0;
  if (cVar1 == '%') {
    local_54._2_2_ = (ushort)uVar4;
    local_54._1_3_ = CONCAT12(0x25,local_54._2_2_);
    local_54 = (uint)local_54._1_3_;
    param_1 = param_1 + 2;
    *param_3 = 0x1000000;
    param_3[1] = local_54;
    param_3[2] = 0;
    param_3[3] = 0;
    param_3[4] = local_48;
    param_3[5] = (uint)local_44;
    param_3[6] = (uint)local_40;
    param_3[7] = local_3c;
    param_3[8] = local_38;
    param_3[9] = local_34;
    param_3[10] = local_30;
    param_3[0xb] = local_2c;
    param_3[0xc] = local_28;
    param_3[0xd] = local_24;
    param_3[0xe] = local_20;
  }
  else {
    local_20 = local_20 & 0xffffff;
    local_44 = PTR_DAT_100ab4c8;
    local_40 = PTR_DAT_100ab4c8 + 2;
    while( true ) {
      uVar9 = (uint)cVar1;
      pcVar7 = param_1 + 1;
      if (uVar9 - 0x20 < 0x21) {
                    /* WARNING: Could not recover jumptable at 0x1009df30. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        pcVar7 = (char *)(*(code *)(&PTR_LAB_100b6500)[uVar9 - 0x20])
                                   ((&PTR_LAB_100b6500)[uVar9 - 0x20],1);
        return pcVar7;
      }
      if (cVar1 == '*') {
        puVar2 = (uint *)*param_2;
        *param_2 = (int)(puVar2 + 1);
        local_50 = *puVar2;
        if ((int)local_50 < 0) {
          local_50 = -local_50;
          local_58 = local_58 & 0xffffff;
        }
        pcVar7 = param_1 + 2;
        uVar9 = (uint)*pcVar7;
      }
      else {
        while( true ) {
          if (uVar9 < 0x100) {
            uVar6 = *(ushort *)(*(int *)(PTR_DAT_100b6410 + 8) + uVar9 * 2) & 8;
          }
          else {
            uVar6 = 0;
          }
          if (uVar6 == 0) break;
          pcVar7 = pcVar7 + 1;
          local_50 = (uVar9 + local_50 * 10) - 0x30;
          uVar9 = (uint)*pcVar7;
        }
      }
      if (0x1fd < (int)local_50) break;
      if (uVar9 == 0x2e) {
        local_58 = CONCAT22(local_58._0_2_,0x100);
        uVar9 = (uint)pcVar7[1];
        pcVar5 = pcVar7 + 1;
        if (uVar9 == 0x2a) {
          puVar2 = (uint *)*param_2;
          *param_2 = (int)(puVar2 + 1);
          local_4c = *puVar2;
          if ((int)local_4c < 0) {
            local_58 = (uint)local_58._0_2_ << 0x10;
          }
          pcVar7 = pcVar7 + 2;
          uVar9 = (uint)*pcVar7;
        }
        else {
          while( true ) {
            pcVar7 = pcVar5;
            if (uVar9 < 0x100) {
              uVar6 = *(ushort *)(*(int *)(PTR_DAT_100b6410 + 8) + uVar9 * 2) & 8;
            }
            else {
              uVar6 = 0;
            }
            if (uVar6 == 0) break;
            local_4c = (uVar9 + local_4c * 10) - 0x30;
            uVar9 = (uint)pcVar7[1];
            pcVar5 = pcVar7 + 1;
          }
        }
      }
      bVar3 = true;
      local_28 = 1;
      if (uVar9 == 0x76) {
        pcVar7 = pcVar7 + 1;
        local_20 = CONCAT13(2,local_20._1_3_);
        uVar9 = (uint)*pcVar7;
        local_54 = CONCAT13(6,local_54._1_3_);
      }
      if (uVar9 == 0x68) {
        if (local_54._0_1_ == '\0') {
          local_54 = CONCAT13(2,local_54._1_3_);
        }
        local_48 = 8;
        uVar8 = (uint)pcVar7[1];
        local_20._1_3_ = CONCAT12(1,local_20._2_2_);
        local_28 = 0;
        if (uVar8 == 0x68) {
          local_54 = CONCAT13(1,local_54._1_3_);
          pcVar7 = pcVar7 + 1;
          uVar9 = uVar8;
        }
        else if ((uVar8 == 0x76) && (local_20._0_1_ != '\x02')) {
          local_20 = CONCAT13(2,local_20._1_3_);
          local_54 = CONCAT13(6,local_54._1_3_);
          pcVar7 = pcVar7 + 1;
          uVar9 = uVar8;
        }
      }
      else if ((int)uVar9 < 0x68) {
        if (uVar9 == 0x4c) {
          local_54 = CONCAT13(5,local_54._1_3_);
          local_20 = CONCAT13(2,local_20._1_3_);
        }
        else {
LAB_1009e308:
          bVar3 = false;
        }
      }
      else {
        if (uVar9 != 0x6c) goto LAB_1009e308;
        if (local_54._0_1_ == '\0') {
          local_54 = CONCAT13(3,local_54._1_3_);
        }
        local_48 = 4;
        local_20._1_3_ = CONCAT12(2,local_20._2_2_);
        local_28 = 0;
        if ((pcVar7[1] == 'v') && (local_20._0_1_ != '\x02')) {
          local_20 = CONCAT13(2,local_20._1_3_);
          local_54 = CONCAT13(6,local_54._1_3_);
          pcVar7 = pcVar7 + 1;
          uVar9 = 0x76;
        }
        if (pcVar7[1] == 'l') {
          local_54 = CONCAT13(4,local_54._1_3_);
          local_20 = CONCAT13(2,local_20._1_3_);
          pcVar7 = pcVar7 + 1;
          uVar9 = 0x6c;
        }
      }
      param_1 = pcVar7;
      if (bVar3) {
        param_1 = pcVar7 + 1;
        uVar9 = (uint)*param_1;
      }
      uVar6 = local_54._2_2_;
      if ((local_20._0_1_ == '\x01') && (local_54._0_1_ != '\x06')) {
        local_54._1_3_ = CONCAT12(0xff,local_54._2_2_);
        *param_3 = local_58;
        param_3[1] = local_54;
        param_3[2] = local_50;
        param_3[3] = local_4c;
        param_3[4] = local_48;
        param_3[5] = (uint)local_44;
        param_3[6] = (uint)local_40;
        param_3[7] = 1;
        param_3[8] = 0;
        param_3[9] = local_34;
        param_3[10] = local_30;
        param_3[0xb] = local_2c;
        param_3[0xc] = local_28;
        param_3[0xd] = local_24;
        param_3[0xe] = local_20;
        return param_1;
      }
      local_54._1_3_ = (uint3)local_54._2_2_;
      if (uVar9 - 0x41 < 0x38) {
                    /* WARNING: Could not recover jumptable at 0x1009e3dc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        pcVar7 = (char *)(*(code *)(&PTR_LAB_100b6420)[uVar9 - 0x41])();
        return pcVar7;
      }
      if (local_20._0_1_ != '\0') {
        local_54._1_3_ = CONCAT12(0xff,uVar6);
        *param_3 = local_58;
        param_3[1] = local_54;
        param_3[2] = local_50;
        param_3[3] = local_4c;
        param_3[4] = local_48;
        param_3[5] = (uint)local_44;
        param_3[6] = (uint)local_40;
        param_3[7] = 1;
        param_3[8] = 0;
        param_3[9] = local_34;
        param_3[10] = local_50;
        param_3[0xb] = local_4c;
        param_3[0xc] = local_28;
        param_3[0xd] = local_24;
        param_3[0xe] = local_20;
        return param_1 + 1;
      }
      cVar1 = param_1[1];
      local_20 = CONCAT13(1,local_20._1_3_);
      local_44 = param_1;
      local_40 = param_1;
    }
    local_54._1_3_ = CONCAT12(0xff,local_54._2_2_);
    param_1 = pcVar7 + 1;
    *param_3 = local_58;
    param_3[1] = local_54;
    param_3[2] = local_50;
    param_3[3] = local_4c;
    param_3[4] = local_48;
    param_3[5] = (uint)local_44;
    param_3[6] = (uint)local_40;
    param_3[7] = 1;
    param_3[8] = 0;
    param_3[9] = local_34;
    param_3[10] = local_30;
    param_3[0xb] = local_2c;
    param_3[0xc] = local_28;
    param_3[0xd] = local_24;
    param_3[0xe] = local_20;
  }
  return param_1;
}


// ==== FUN_1009e6c0 @ 1009e6c0 ====

char * FUN_1009e6c0(ulonglong param_1,int param_2,undefined4 param_3,undefined4 param_4,
                   longlong param_5,longlong param_6)

{
  bool bVar1;
  ulonglong uVar2;
  longlong lVar3;
  longlong lVar4;
  char *pcVar5;
  char *pcVar6;
  uint in_r12;
  char cVar7;
  ulonglong uVar8;
  char cStack00000020;
  char cStack00000021;
  char cStack00000023;
  char cStack00000025;
  
  pcVar6 = (char *)(param_2 + -1);
  cStack00000023 = (char)param_3;
  bVar1 = false;
  cStack00000025 = (char)((uint)param_4 >> 0x10);
  lVar3 = 0;
  cStack00000021 = (char)((uint)param_3 >> 0x10);
  *(undefined1 *)(param_2 + -1) = 0;
  if ((((int)param_1 == 0) && ((int)param_6 == 0)) &&
     ((cStack00000023 == '\0' || (cStack00000025 != 'o')))) {
    return pcVar6;
  }
  switch(cStack00000025) {
  case 'X':
  case 'x':
    in_r12 = 0x10;
    cStack00000021 = '\0';
    break;
  case 'd':
  case 'i':
    in_r12 = 10;
    if ((int)param_1 < 0) {
      param_1 = -param_1;
      bVar1 = true;
    }
    break;
  case 'o':
    in_r12 = 8;
    cStack00000021 = '\0';
    break;
  case 'u':
    in_r12 = 10;
    cStack00000021 = '\0';
  }
  do {
    pcVar5 = pcVar6;
    lVar4 = lVar3;
    lVar3 = param_1 - (longlong)(int)((param_1 & 0xffffffff) / (ulonglong)in_r12) *
                      (longlong)(int)in_r12;
    param_1 = (param_1 & 0xffffffff) / (ulonglong)in_r12;
    cVar7 = (char)lVar3;
    if ((int)lVar3 < 10) {
      cVar7 = cVar7 + '0';
    }
    else if (cStack00000025 == 'x') {
      cVar7 = cVar7 + 'W';
    }
    else {
      cVar7 = cVar7 + '7';
    }
    pcVar5[-1] = cVar7;
    pcVar6 = pcVar5 + -1;
    lVar3 = lVar4 + 1;
  } while (param_1 != 0);
  if (((in_r12 == 8) && (cStack00000023 != '\0')) && (*pcVar6 != '0')) {
    pcVar6 = pcVar5 + -2;
    *pcVar6 = '0';
    lVar3 = lVar4 + 2;
  }
  cStack00000020 = (char)((uint)param_3 >> 0x18);
  if (cStack00000020 == '\x02') {
    if ((bVar1) || (param_6 = param_5, cStack00000021 != '\0')) {
      param_6 = param_5 + -1;
    }
    if ((in_r12 == 0x10) && (cStack00000023 != '\0')) {
      param_6 = param_6 + -2;
    }
  }
  if (0x1fd < (int)param_6 + (param_2 - (int)pcVar6)) {
    return (char *)0x0;
  }
  uVar2 = param_6 - lVar3;
  if ((int)lVar3 < (int)param_6) {
    uVar8 = (uVar2 & 0xffffffff) >> 3;
    if (uVar8 != 0) {
      do {
        builtin_strncpy(pcVar6 + -8,"00000000",8);
        pcVar6 = pcVar6 + -8;
        uVar8 = uVar8 - 1;
      } while (uVar8 != 0);
      uVar2 = uVar2 & 7;
      if (uVar2 == 0) goto LAB_1009e898;
    }
    do {
      pcVar6 = pcVar6 + -1;
      *pcVar6 = '0';
      uVar2 = uVar2 - 1;
    } while (uVar2 != 0);
  }
LAB_1009e898:
  if ((in_r12 == 0x10) && (cStack00000023 != '\0')) {
    pcVar6[-1] = cStack00000025;
    pcVar6 = pcVar6 + -2;
    *pcVar6 = '0';
  }
  if (bVar1) {
    pcVar6 = pcVar6 + -1;
    *pcVar6 = '-';
  }
  else if (cStack00000021 == '\x01') {
    pcVar6 = pcVar6 + -1;
    *pcVar6 = '+';
  }
  else if (cStack00000021 == '\x02') {
    pcVar6 = pcVar6 + -1;
    *pcVar6 = ' ';
  }
  return pcVar6;
}


// ==== FUN_1009e900 @ 1009e900 ====

char * FUN_1009e900(ulonglong param_1,longlong param_2,int param_3,undefined4 param_4,
                   undefined4 param_5,longlong param_6,longlong param_7,undefined4 param_8)

{
  bool bVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  ulonglong uVar5;
  longlong unaff_r21;
  longlong unaff_r22;
  char *pcVar6;
  char *pcVar7;
  longlong lVar8;
  longlong lVar9;
  char cVar10;
  ulonglong uVar11;
  char cStack00000024;
  char cStack00000025;
  char cStack00000027;
  undefined4 uStack00000028;
  undefined4 uStack0000002c;
  int iStack00000030;
  undefined4 uStack00000034;
  
  iStack00000030 = (int)param_7;
  uStack0000002c = (undefined4)param_6;
  bVar1 = false;
  cStack00000027 = (char)param_4;
  cVar2 = cStack00000027;
  uStack00000028._1_1_ = (char)((uint)param_5 >> 0x10);
  cVar3 = uStack00000028._1_1_;
  cStack00000025 = (char)((uint)param_4 >> 0x10);
  *(undefined1 *)(param_3 + -1) = 0;
  if (((param_2 == 0 && param_1 == 0) && (iStack00000030 == 0)) &&
     ((cStack00000027 == '\0' || (uStack00000028._1_1_ != 'o')))) {
    return (char *)(param_3 + -1);
  }
  cVar10 = cStack00000025;
  switch(uStack00000028._1_1_) {
  case 'X':
  case 'x':
    unaff_r21 = 0x10;
    unaff_r22 = 0;
    cVar10 = '\0';
    break;
  case 'd':
  case 'i':
    unaff_r21 = 10;
    unaff_r22 = 0;
    if ((param_1 ^ 0x80000000) < 0x80000000) {
      bVar1 = param_2 != 0;
      param_2 = -param_2;
      param_1 = -(bVar1 + param_1);
      bVar1 = true;
    }
    break;
  case 'o':
    unaff_r21 = 8;
    unaff_r22 = 0;
    cVar10 = '\0';
    break;
  case 'u':
    unaff_r21 = 10;
    unaff_r22 = 0;
    cVar10 = '\0';
  }
  lVar9 = 0;
  pcVar7 = (char *)(param_3 + -1);
  _cStack00000024 = param_4;
  uStack00000028 = param_5;
  uStack00000034 = param_8;
  do {
    pcVar6 = pcVar7;
    lVar8 = lVar9;
    lVar9 = param_2;
    FUN_1009c770(param_1,param_2,unaff_r22,unaff_r21);
    param_1 = FUN_1009c680(param_1,param_2,unaff_r22,unaff_r21);
    cVar4 = (char)lVar9;
    if ((int)lVar9 < 10) {
      cVar4 = cVar4 + '0';
    }
    else if (cVar3 == 'x') {
      cVar4 = cVar4 + 'W';
    }
    else {
      cVar4 = cVar4 + '7';
    }
    pcVar7 = pcVar6 + -1;
    *pcVar7 = cVar4;
    lVar9 = lVar8 + 1;
  } while (param_2 != 0 || param_1 != 0);
  if (((unaff_r21 == 8 && unaff_r22 == 0) && (cVar2 != '\0')) && (*pcVar7 != '0')) {
    pcVar7 = pcVar6 + -2;
    *pcVar7 = '0';
    lVar9 = lVar8 + 2;
  }
  if (cStack00000024 == '\x02') {
    if ((bVar1) || (param_7 = param_6, cVar10 != '\0')) {
      param_7 = param_6 + -1;
    }
    if ((unaff_r21 == 0x10 && unaff_r22 == 0) && (cVar2 != '\0')) {
      param_7 = param_7 + -2;
    }
  }
  if (0x1fd < (int)param_7 + (param_3 - (int)pcVar7)) {
    return (char *)0x0;
  }
  uVar5 = param_7 - lVar9;
  if ((int)lVar9 < (int)param_7) {
    uVar11 = (uVar5 & 0xffffffff) >> 3;
    if (uVar11 != 0) {
      do {
        builtin_strncpy(pcVar7 + -8,"00000000",8);
        pcVar7 = pcVar7 + -8;
        uVar11 = uVar11 - 1;
      } while (uVar11 != 0);
      uVar5 = uVar5 & 7;
      if (uVar5 == 0) goto LAB_1009eb70;
    }
    do {
      pcVar7 = pcVar7 + -1;
      *pcVar7 = '0';
      uVar5 = uVar5 - 1;
    } while (uVar5 != 0);
  }
LAB_1009eb70:
  if ((unaff_r21 == 0x10 && unaff_r22 == 0) && (cVar2 != '\0')) {
    pcVar7[-1] = cVar3;
    pcVar7 = pcVar7 + -2;
    *pcVar7 = '0';
  }
  if (bVar1) {
    pcVar7 = pcVar7 + -1;
    *pcVar7 = '-';
  }
  else if (cVar10 == '\x01') {
    pcVar7 = pcVar7 + -1;
    *pcVar7 = '+';
  }
  else if (cVar10 == '\x02') {
    pcVar7 = pcVar7 + -1;
    *pcVar7 = ' ';
  }
  return pcVar7;
}


// ==== FUN_1009ebf0 @ 1009ebf0 ====

char * FUN_1009ebf0(ulonglong param_1,undefined8 param_2,undefined8 param_3,int param_4,
                   undefined4 param_5,undefined4 param_6,undefined4 param_7,ulonglong param_8,
                   undefined4 param_9)

{
  char cVar1;
  ulonglong uVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  int iVar7;
  char *pcVar8;
  char *pcVar9;
  byte bVar10;
  ulonglong uVar11;
  int iVar12;
  undefined1 uStack00000019;
  ulonglong uStack00000018;
  undefined4 uStack00000024;
  undefined4 uStack00000028;
  undefined4 uStack0000002c;
  int iStack00000030;
  undefined4 uStack00000034;
  undefined1 local_b0 [8];
  short local_a8;
  undefined4 local_9c;
  undefined1 auStack_64 [5];
  char local_5f;
  
  iVar12 = (int)param_8;
  uVar11 = ZEXT48(PTR_DAT_100ab4c8);
  uStack00000024._3_1_ = (char)param_5;
  cVar4 = (char)uStack00000024;
  uStack00000028._1_1_ = (char)((uint)param_6 >> 0x10);
  cVar5 = uStack00000028._1_1_;
  uStack00000024._1_1_ = (char)((uint)param_5 >> 0x10);
  cVar3 = uStack00000024._1_1_;
  cVar1 = *PTR_DAT_100b6300;
  if (iVar12 < 0x1fe) {
    uStack00000018 = param_1;
    uStack00000024 = param_5;
    uStack00000028 = param_6;
    uStack0000002c = param_7;
    iStack00000030 = iVar12;
    uStack00000034 = param_9;
    .glue::num2dec(local_b0,param_3,param_4,auStack_64);
    local_a8 = (short)(param_1 >> 0x30);
    if (local_5f == 'I') {
      if (((longlong)local_a8 & 0x8000U) == 0) {
        pcVar9 = (char *)(param_4 + -4);
        if (cVar5 == 'A') {
          FUN_100a0700(pcVar9,uVar11 + 0xd);
        }
        else {
          FUN_100a0700(pcVar9,uVar11 + 0x11);
        }
      }
      else {
        pcVar9 = (char *)(param_4 + -5);
        if (cVar5 == 'A') {
          FUN_100a0700(pcVar9,uVar11 + 3);
        }
        else {
          FUN_100a0700(pcVar9,uVar11 + 8);
        }
      }
    }
    else if (local_5f == 'N') {
      if ((uStack00000018 & 0x8000000000000000) == 0) {
        pcVar9 = (char *)(param_4 + -4);
        if (cVar5 == 'A') {
          FUN_100a0700(pcVar9,uVar11 + 0x1f);
        }
        else {
          FUN_100a0700(pcVar9,uVar11 + 0x23);
        }
      }
      else {
        pcVar9 = (char *)(param_4 + -5);
        if (cVar5 == 'A') {
          FUN_100a0700(pcVar9,uVar11 + 0x15);
        }
        else {
          FUN_100a0700(pcVar9,uVar11 + 0x1a);
        }
      }
    }
    else {
      local_9c = (uint)CONCAT12(100,local_9c._2_2_);
      iVar7 = FUN_1009e6c0((longlong)
                           (short)((ushort)(((longlong)local_a8 & 0xffffffffU) >> 4) & 0x7ff) +
                           -0x3ff,param_4,0x1010000,local_9c,0,1);
      if (cVar5 == 'a') {
        *(undefined1 *)(iVar7 + -1) = 0x70;
      }
      else {
        *(undefined1 *)(iVar7 + -1) = 0x50;
      }
      pcVar8 = (char *)(iVar7 + -1);
      uVar11 = param_8;
      if (0 < iVar12) {
        do {
          uVar2 = (param_8 & 0xffffffff) >> 0x1f;
          bVar10 = (byte)(&uStack00000019)[(int)uVar2 + (int)param_8 >> 1] >> 4;
          if ((param_8 & 1 ^ uVar2) != uVar2) {
            bVar10 = (&uStack00000019)[(int)uVar2 + (int)param_8 >> 1];
          }
          bVar10 = bVar10 & 0xf;
          if (bVar10 < 10) {
            cVar6 = bVar10 + 0x30;
          }
          else if (cVar5 == 'a') {
            cVar6 = bVar10 + 0x57;
          }
          else {
            cVar6 = bVar10 + 0x37;
          }
          pcVar8 = pcVar8 + -1;
          *pcVar8 = cVar6;
          param_8 = param_8 - 1;
          uVar11 = uVar11 - 1;
        } while (uVar11 != 0);
      }
      if ((iVar12 != 0) || (cVar4 != '\0')) {
        pcVar8 = pcVar8 + -1;
        *pcVar8 = cVar1;
      }
      pcVar8[-1] = '1';
      if (cVar5 == 'a') {
        pcVar8[-2] = 'x';
      }
      else {
        pcVar8[-2] = 'X';
      }
      pcVar9 = pcVar8 + -3;
      *pcVar9 = '0';
      if (((longlong)local_a8 & 0x8000U) == 0) {
        if (cVar3 == '\x01') {
          pcVar9 = pcVar8 + -4;
          *pcVar9 = '+';
        }
        else if (cVar3 == '\x02') {
          pcVar9 = pcVar8 + -4;
          *pcVar9 = ' ';
        }
      }
      else {
        pcVar9 = pcVar8 + -4;
        *pcVar9 = '-';
      }
    }
  }
  else {
    pcVar9 = (char *)0x0;
  }
  return pcVar9;
}


// ==== FUN_1009ef60 @ 1009ef60 ====

void FUN_1009ef60(int param_1,int param_2)

{
  char cVar1;
  char cVar2;
  char *pcVar3;
  uint uVar4;
  int iVar5;
  char *pcVar6;
  
  if (-1 < param_2) {
    if ((int)(uint)*(byte *)(param_1 + 4) <= param_2) {
      return;
    }
    iVar5 = param_1 + param_2;
    pcVar6 = (char *)(iVar5 + 5);
    cVar1 = *(char *)(iVar5 + 5) + -0x30;
    if (cVar1 == '\x05') {
      pcVar3 = (char *)(param_1 + (uint)*(byte *)(param_1 + 4) + 5);
      do {
        pcVar3 = pcVar3 + -1;
        if (pcVar3 <= pcVar6) break;
      } while (*pcVar3 == '0');
      if (pcVar3 == pcVar6) {
        uVar4 = *(byte *)(iVar5 + 4) & 1;
      }
      else {
        uVar4 = 1;
      }
    }
    else {
      uVar4 = (int)cVar1 ^ 5;
      uVar4 = ((int)uVar4 >> 1) - (uVar4 & (int)cVar1) >> 0x1f;
    }
    for (; param_2 != 0; param_2 = param_2 + -1) {
      pcVar6 = pcVar6 + -1;
      cVar1 = *pcVar6 + (char)uVar4;
      cVar2 = cVar1 + -0x30;
      uVar4 = (int)cVar2 ^ 9;
      uVar4 = -((int)(((int)uVar4 >> 1) - (uVar4 & (int)cVar2)) >> 0x1f);
      if ((uVar4 == 0) && (cVar2 != '\0')) {
        *pcVar6 = cVar1;
        uVar4 = 0;
        break;
      }
    }
    if (uVar4 != 0) {
      *(short *)(param_1 + 2) = *(short *)(param_1 + 2) + 1;
      *(undefined1 *)(param_1 + 4) = 1;
      *(undefined1 *)(param_1 + 5) = 0x31;
      return;
    }
    if (param_2 != 0) {
      *(char *)(param_1 + 4) = (char)param_2;
      return;
    }
  }
  *(undefined2 *)(param_1 + 2) = 0;
  *(undefined1 *)(param_1 + 4) = 1;
  *(undefined1 *)(param_1 + 5) = 0x30;
  return;
}


// ==== FUN_1009f090 @ 1009f090 ====

byte * FUN_1009f090(double param_1,undefined8 param_2,undefined8 param_3,int param_4,
                   undefined4 param_5,undefined4 param_6,undefined4 param_7,ulonglong param_8,
                   undefined4 param_9)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  char cVar4;
  ushort uVar5;
  short sVar10;
  longlong lVar6;
  uint uVar8;
  longlong lVar7;
  int iVar9;
  longlong lVar11;
  byte *pbVar12;
  byte bVar13;
  int iVar15;
  longlong lVar14;
  int iVar16;
  byte *pbVar17;
  ulonglong uVar18;
  byte bVar19;
  ulonglong uVar20;
  undefined4 uStack00000024;
  undefined4 uStack00000028;
  undefined4 uStack0000002c;
  int iStack00000030;
  undefined4 uStack00000034;
  int local_8c;
  undefined1 local_68 [4];
  char local_64 [2];
  short local_62;
  byte local_60;
  byte local_5f [95];
  
  iVar16 = (int)param_8;
  uVar20 = ZEXT48(PTR_DAT_100ab4c8);
  uStack00000024._3_1_ = (char)param_5;
  cVar4 = (char)uStack00000024;
  uStack00000028._1_1_ = (byte)((uint)param_6 >> 0x10);
  bVar19 = uStack00000028._1_1_;
  uVar18 = (ulonglong)uStack00000028._1_1_;
  uStack00000024._1_1_ = (char)((uint)param_5 >> 0x10);
  cVar3 = uStack00000024._1_1_;
  bVar1 = *PTR_DAT_100b6300;
  if (0x1fd < iVar16) {
    return (byte *)0x0;
  }
  uStack00000024 = param_5;
  uStack00000028 = param_6;
  uStack0000002c = param_7;
  iStack00000030 = iVar16;
  uStack00000034 = param_9;
  .glue::num2dec(local_68,param_3,param_4,local_64);
  pbVar17 = local_5f + local_60;
  while ((1 < local_60 && (pbVar17 = pbVar17 + -1, *pbVar17 == 0x30))) {
    local_60 = local_60 - 1;
    local_62 = local_62 + 1;
  }
  if (local_5f[0] == 0x49) {
    if (**(double **)(local_8c + -0x6f1c) <= param_1) {
      pbVar17 = (byte *)(param_4 + -4);
      if (uVar18 < 0x100) {
        uVar5 = *(ushort *)(*(int *)(PTR_DAT_100b6410 + 8) + (uint)bVar19 * 2) & 0x200;
      }
      else {
        uVar5 = 0;
      }
      if (uVar5 == 0) {
        FUN_100a0700(pbVar17,uVar20 + 0x11);
        return pbVar17;
      }
      FUN_100a0700(pbVar17,uVar20 + 0xd);
      return pbVar17;
    }
    pbVar17 = (byte *)(param_4 + -5);
    if (uVar18 < 0x100) {
      uVar5 = *(ushort *)(*(int *)(PTR_DAT_100b6410 + 8) + (uint)bVar19 * 2) & 0x200;
    }
    else {
      uVar5 = 0;
    }
    if (uVar5 == 0) {
      FUN_100a0700(pbVar17,uVar20 + 8);
      return pbVar17;
    }
    FUN_100a0700(pbVar17,uVar20 + 3);
    return pbVar17;
  }
  if (local_5f[0] < 0x49) {
    if (local_5f[0] == 0x30) {
      local_62 = 0;
    }
  }
  else if (local_5f[0] == 0x4e) {
    if (local_64[0] == '\0') {
      pbVar17 = (byte *)(param_4 + -4);
      if (uVar18 < 0x100) {
        uVar5 = *(ushort *)(*(int *)(PTR_DAT_100b6410 + 8) + (uint)bVar19 * 2) & 0x200;
      }
      else {
        uVar5 = 0;
      }
      if (uVar5 == 0) {
        FUN_100a0700(pbVar17,uVar20 + 0x23);
        return pbVar17;
      }
      FUN_100a0700(pbVar17,uVar20 + 0x1f);
      return pbVar17;
    }
    pbVar17 = (byte *)(param_4 + -5);
    if (uVar18 < 0x100) {
      uVar5 = *(ushort *)(*(int *)(PTR_DAT_100b6410 + 8) + (uint)bVar19 * 2) & 0x200;
    }
    else {
      uVar5 = 0;
    }
    if (uVar5 == 0) {
      FUN_100a0700(pbVar17,uVar20 + 0x1a);
      return pbVar17;
    }
    FUN_100a0700(pbVar17,uVar20 + 0x15);
    return pbVar17;
  }
  pbVar17 = (byte *)(param_4 + -1);
  sVar10 = (ushort)local_60 + local_62 + -1;
  *(undefined1 *)(param_4 + -1) = 0;
  if (bVar19 == 0x65) goto LAB_1009f3f8;
  if (bVar19 < 0x65) {
    if (bVar19 != 0x46) {
      if (bVar19 < 0x46) {
        if (bVar19 < 0x45) {
          return pbVar17;
        }
        goto LAB_1009f3f8;
      }
      if (0x47 < bVar19) {
        return pbVar17;
      }
      goto LAB_1009f370;
    }
  }
  else if (bVar19 == 0x67) {
LAB_1009f370:
    if (iVar16 < (int)(uint)local_60) {
      FUN_1009ef60(local_64,param_8);
    }
    if ((sVar10 < -4) || (iVar16 <= sVar10)) {
      if (cVar4 == '\0') {
        param_8 = (ulonglong)local_60;
      }
      param_8 = param_8 - 1;
      if (bVar19 == 0x67) {
        bVar19 = 0x65;
      }
      else {
        bVar19 = 0x45;
      }
LAB_1009f3f8:
      iVar16 = (int)param_8;
      if (iVar16 + 1 < (int)(uint)local_60) {
        FUN_1009ef60(local_64);
      }
      iVar15 = (int)sVar10;
      bVar13 = 0x2b;
      if (sVar10 < 0) {
        iVar15 = -iVar15;
        bVar13 = 0x2d;
      }
      for (iVar9 = 0; (iVar15 != 0 || (iVar9 < 2)); iVar9 = iVar9 + 1) {
        iVar2 = iVar15 / 10 + (iVar15 >> 0x1f);
        pbVar17[-1] = (char)iVar15 + ((char)iVar2 - (char)(iVar2 >> 0x1f)) * -10 + 0x30;
        iVar15 = iVar2 - (iVar2 >> 0x1f);
        pbVar17 = pbVar17 + -1;
      }
      pbVar17[-1] = bVar13;
      pbVar17 = pbVar17 + -2;
      *pbVar17 = bVar19;
      if (0x1fd < iVar16 + (param_4 - (int)pbVar17)) {
        return (byte *)0x0;
      }
      if ((int)(uint)local_60 < iVar16 + 1) {
        lVar6 = (param_8 + 2) - (ulonglong)local_60;
        while (lVar6 = lVar6 + -1, lVar6 != 0) {
          pbVar17 = pbVar17 + -1;
          *pbVar17 = 0x30;
        }
      }
      uVar8 = (uint)local_60;
      pbVar12 = local_5f + uVar8;
      while (uVar8 = uVar8 - 1, uVar8 != 0) {
        pbVar12 = pbVar12 + -1;
        pbVar17 = pbVar17 + -1;
        *pbVar17 = *pbVar12;
      }
      if ((iVar16 != 0) || (cVar4 != '\0')) {
        pbVar17 = pbVar17 + -1;
        *pbVar17 = bVar1;
      }
      pbVar17[-1] = local_5f[0];
      if (local_64[0] != '\0') {
        pbVar17[-2] = 0x2d;
        return pbVar17 + -2;
      }
      if (cVar3 == '\x01') {
        pbVar17[-2] = 0x2b;
        return pbVar17 + -2;
      }
      if (cVar3 == '\x02') {
        pbVar17[-2] = 0x20;
        return pbVar17 + -2;
      }
      return pbVar17 + -1;
    }
    if (cVar4 == '\0') {
      param_8 = (ulonglong)local_60 - ((longlong)sVar10 + 1);
      if ((longlong)param_8 < 0) {
        param_8 = 0;
      }
    }
    else {
      param_8 = param_8 - ((longlong)sVar10 + 1);
    }
  }
  else if (0x66 < bVar19) {
    return pbVar17;
  }
  lVar6 = ((ulonglong)local_60 - (longlong)sVar10) + -1;
  if (lVar6 < 0) {
    lVar6 = 0;
  }
  if ((int)param_8 < (int)lVar6) {
    FUN_1009ef60(local_64,(ulonglong)local_60 - (lVar6 - param_8));
    lVar6 = ((ulonglong)local_60 - (longlong)sVar10) + -1;
    if (lVar6 < 0) {
      lVar6 = 0;
    }
  }
  lVar14 = (longlong)sVar10 + 1;
  if (lVar14 < 0) {
    lVar14 = 0;
  }
  iVar16 = (int)lVar14;
  iVar15 = (int)lVar6;
  if (0x1fd < iVar16 + iVar15) {
    return (byte *)0x0;
  }
  lVar11 = param_8 - lVar6;
  pbVar12 = local_5f + local_60;
  lVar7 = 0;
  if (0 < lVar11) {
    iVar9 = (int)lVar11;
    if ((8 < iVar9) && (uVar18 = (lVar11 - 1U & 0xffffffff) >> 3, 0 < iVar9 + -8)) {
      do {
        pbVar17[-1] = 0x30;
        lVar7 = lVar7 + 8;
        pbVar17[-2] = 0x30;
        pbVar17[-3] = 0x30;
        pbVar17[-4] = 0x30;
        pbVar17[-5] = 0x30;
        pbVar17[-6] = 0x30;
        pbVar17[-7] = 0x30;
        pbVar17 = pbVar17 + -8;
        *pbVar17 = 0x30;
        uVar18 = uVar18 - 1;
      } while (uVar18 != 0);
    }
    lVar11 = lVar11 - lVar7;
    if ((int)lVar7 < iVar9) {
      do {
        pbVar17 = pbVar17 + -1;
        *pbVar17 = 0x30;
        lVar11 = lVar11 + -1;
      } while (lVar11 != 0);
    }
  }
  for (lVar11 = 0; (iVar9 = (int)lVar11, iVar9 < iVar15 && (iVar9 < (int)(uint)local_60));
      lVar11 = lVar11 + 1) {
    pbVar12 = pbVar12 + -1;
    pbVar17 = pbVar17 + -1;
    *pbVar17 = *pbVar12;
  }
  uVar18 = lVar6 - lVar11;
  if (iVar9 < iVar15) {
    uVar20 = (uVar18 & 0xffffffff) >> 3;
    if (uVar20 != 0) {
      do {
        pbVar17[-1] = 0x30;
        pbVar17[-2] = 0x30;
        pbVar17[-3] = 0x30;
        pbVar17[-4] = 0x30;
        pbVar17[-5] = 0x30;
        pbVar17[-6] = 0x30;
        pbVar17[-7] = 0x30;
        pbVar17 = pbVar17 + -8;
        *pbVar17 = 0x30;
        uVar20 = uVar20 - 1;
      } while (uVar20 != 0);
      uVar18 = uVar18 & 7;
      if (uVar18 == 0) goto LAB_1009f6b0;
    }
    do {
      pbVar17 = pbVar17 + -1;
      *pbVar17 = 0x30;
      uVar18 = uVar18 - 1;
    } while (uVar18 != 0);
  }
LAB_1009f6b0:
  if (((int)param_8 != 0) || (cVar4 != '\0')) {
    pbVar17 = pbVar17 + -1;
    *pbVar17 = bVar1;
  }
  if (iVar16 == 0) {
    pbVar17 = pbVar17 + -1;
    *pbVar17 = 0x30;
  }
  else {
    for (lVar6 = 0; (int)lVar6 < (int)(iVar16 - (uint)local_60); lVar6 = lVar6 + 1) {
      pbVar17 = pbVar17 + -1;
      *pbVar17 = 0x30;
    }
    uVar18 = lVar14 - lVar6;
    if ((int)lVar6 < iVar16) {
      uVar20 = (uVar18 & 0xffffffff) >> 3;
      if (uVar20 != 0) {
        do {
          pbVar17[-1] = pbVar12[-1];
          pbVar17[-2] = pbVar12[-2];
          pbVar17[-3] = pbVar12[-3];
          pbVar17[-4] = pbVar12[-4];
          pbVar17[-5] = pbVar12[-5];
          pbVar17[-6] = pbVar12[-6];
          pbVar17[-7] = pbVar12[-7];
          pbVar12 = pbVar12 + -8;
          pbVar17 = pbVar17 + -8;
          *pbVar17 = *pbVar12;
          uVar20 = uVar20 - 1;
        } while (uVar20 != 0);
        uVar18 = uVar18 & 7;
        if (uVar18 == 0) goto LAB_1009f770;
      }
      do {
        pbVar12 = pbVar12 + -1;
        pbVar17 = pbVar17 + -1;
        *pbVar17 = *pbVar12;
        uVar18 = uVar18 - 1;
      } while (uVar18 != 0);
    }
  }
LAB_1009f770:
  if (local_64[0] == '\0') {
    if (cVar3 == '\x01') {
      pbVar17 = pbVar17 + -1;
      *pbVar17 = 0x2b;
    }
    else if (cVar3 == '\x02') {
      pbVar17 = pbVar17 + -1;
      *pbVar17 = 0x20;
    }
  }
  else {
    pbVar17 = pbVar17 + -1;
    *pbVar17 = 0x2d;
  }
  return pbVar17;
}


// ==== FUN_1009f7d0 @ 1009f7d0 ====

/* WARNING: Removing unreachable block (ram,0x1009f9f0) */
/* WARNING: Removing unreachable block (ram,0x1009fc28) */
/* WARNING: Removing unreachable block (ram,0x1009fe5c) */
/* WARNING: Removing unreachable block (ram,0x100a0220) */

longlong FUN_1009f7d0(undefined8 param_1,undefined8 param_2,longlong param_3,double *param_4)

{
  byte bVar1;
  char cVar2;
  int *piVar3;
  undefined *puVar4;
  char cVar5;
  ulonglong uVar6;
  ulonglong uVar7;
  longlong lVar8;
  int iVar9;
  double *pdVar10;
  int iVar11;
  undefined *puVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  ulonglong uVar15;
  ulonglong uVar16;
  longlong lVar17;
  ulonglong unaff_r21;
  ulonglong unaff_r22;
  longlong lVar18;
  float *pfVar19;
  ushort *puVar21;
  longlong lVar20;
  longlong lVar22;
  byte *pbVar24;
  longlong lVar23;
  longlong lVar25;
  ulonglong unaff_r29;
  double in_f31;
  undefined1 uStack00000000;
  double *pdStack00000024;
  uint local_30c;
  char local_2a8;
  char cStack_2a6;
  char cStack_2a5;
  byte local_2a4;
  byte bStack_2a3;
  int local_2a0;
  uint local_29c;
  int local_298;
  char *local_294;
  char *local_290;
  uint local_28c;
  int local_288;
  int local_280;
  uint local_27c;
  int local_278;
  undefined4 local_270;
  
  puVar4 = PTR_DAT_100ab4b0;
  uVar6 = ZEXT48(&uStack00000000);
  uVar7 = ZEXT48(&_toc);
  uVar13 = ZEXT48(PTR_DAT_100ab4c8);
  lVar25 = 0;
  lVar18 = uVar6 - 0x68;
  lVar17 = uVar6 - 0x69;
  pdStack00000024 = param_4;
  do {
    if (*(char *)param_3 == '\0') {
      return lVar25;
    }
    lVar8 = FUN_100a07e0(param_3,0x25);
    if (lVar8 == 0) {
      lVar17 = FUN_100a06e0(param_3);
      if (lVar17 == 0) {
        return lVar25 + lVar17;
      }
      iVar9 = FUN_100a3200(param_2,param_3);
      if (iVar9 == 0) {
        return -1;
      }
      return lVar25 + lVar17;
    }
    lVar25 = lVar25 + (lVar8 - param_3);
    if (lVar8 - param_3 != 0) {
      iVar9 = FUN_100a3200(param_2,param_3);
      uVar7 = (ulonglong)local_30c;
      if (iVar9 == 0) {
        return -1;
      }
    }
    param_3 = FUN_1009de20(lVar8,uVar6 + 0x24,uVar6 - 0x2a8);
    lVar22 = uVar6 - 0x2b8;
    iVar9 = 0;
    lVar20 = lVar22;
    lVar23 = lVar22;
    do {
      if (bStack_2a3 == 0x68) goto LAB_100a0284;
      pbVar24 = (byte *)lVar23;
      puVar21 = (ushort *)lVar20;
      pfVar19 = (float *)lVar22;
      if (bStack_2a3 < 0x68) {
        if (bStack_2a3 != 0x58) {
          if (bStack_2a3 < 0x58) {
            if (bStack_2a3 == 0x41) {
LAB_1009ff7c:
              if (local_2a4 == 5) {
                in_f31 = *pdStack00000024;
              }
              else {
                in_f31 = *pdStack00000024;
              }
              pdStack00000024 = pdStack00000024 + 1;
              uVar16 = FUN_1009ebf0(in_f31);
              if (uVar16 == 0) goto LAB_100a0284;
              uVar14 = lVar17 - uVar16;
            }
            else {
              if (0x40 < bStack_2a3) {
                if ((0x47 < bStack_2a3) || (bStack_2a3 < 0x45)) goto LAB_100a0284;
                goto LAB_1009fdf0;
              }
              if (bStack_2a3 != 0x25) goto LAB_100a0284;
              uVar16 = uVar6 - 0x268;
              uVar14 = 1;
            }
          }
          else if (bStack_2a3 == 99) {
            uVar16 = uVar6 - 0x268;
            if (local_2a4 == 6) {
              if (iVar9 == 0) {
                if (local_278 != 0) {
                  local_298 = 0x10;
                  local_270 = 0;
                }
                if (local_288 == 0) {
                  local_294 = local_290;
                  local_28c = (uint)(((-(longlong)*local_290 | (longlong)*local_290) & 0xffffffffU)
                                    >> 0x1f);
                }
                pdStack00000024 = (double *)(((int)pdStack00000024 + 0xfU & 0xfffffff0) + 0x10);
              }
              if (((local_270._1_1_ != 1) && (local_270._1_1_ != 0)) && (local_270._1_1_ < 3)) {
              }
            }
            else {
              pdStack00000024 = (double *)((int)pdStack00000024 + 4);
            }
            uVar14 = 1;
          }
          else {
            if (bStack_2a3 < 99) {
              if (bStack_2a3 != 0x61) goto LAB_100a0284;
              goto LAB_1009ff7c;
            }
            if (bStack_2a3 < 0x65) goto LAB_1009f984;
LAB_1009fdf0:
            if (local_2a4 == 6) {
              if (iVar9 == 0) {
                if (local_278 != 0) {
                  local_298 = 4;
                  local_270 = 0x20000;
                }
                pdStack00000024 = (double *)(((int)pdStack00000024 + 0xfU & 0xfffffff0) + 0x10);
              }
              if (local_270._1_1_ == 1) {
                in_f31 = (double)CONCAT44(0x43300000,(uint)*puVar21) -
                         *(double *)(*(int *)((int)uVar7 + -0x6f1c) + 8);
              }
              else if (local_270._1_1_ == 0) {
                in_f31 = (double)CONCAT44(0x43300000,(uint)*pbVar24) -
                         *(double *)(*(int *)((int)uVar7 + -0x6f1c) + 8);
              }
              else if (local_270._1_1_ < 3) {
                in_f31 = (double)*pfVar19;
              }
            }
            else if (local_2a4 == 5) {
              in_f31 = *pdStack00000024;
              pdStack00000024 = pdStack00000024 + 1;
            }
            else {
              in_f31 = *pdStack00000024;
              pdStack00000024 = pdStack00000024 + 1;
            }
            uVar16 = FUN_1009f090(in_f31);
            if (uVar16 == 0) goto LAB_100a0284;
            uVar14 = lVar17 - uVar16;
          }
          goto LAB_100a02c8;
        }
        goto LAB_1009fbbc;
      }
      if (bStack_2a3 == 0x74) goto LAB_100a0284;
      if (bStack_2a3 < 0x74) {
        if (bStack_2a3 == 0x6f) goto LAB_1009fbbc;
        if (0x6e < bStack_2a3) {
          if (bStack_2a3 < 0x73) goto LAB_100a0284;
          if (local_2a4 == 7) {
            puVar12 = *(undefined **)pdStack00000024;
            if (*(undefined **)pdStack00000024 == (undefined *)0x0) {
              puVar12 = puVar4;
            }
            pdStack00000024 = (double *)((int)pdStack00000024 + 4);
            iVar11 = FUN_1009d8b0(uVar6 - 0x268,puVar12,0x200);
            if (iVar11 < 0) goto LAB_100a0284;
            uVar16 = uVar6 - 0x268;
          }
          else {
            uVar16 = (ulonglong)*(uint *)pdStack00000024;
            pdStack00000024 = (double *)((int)pdStack00000024 + 4);
          }
          if ((uVar16 & 0xffffffff) == 0) {
            uVar16 = uVar13 + 2;
          }
          if (cStack_2a5 == '\0') {
            if (cStack_2a6 == '\0') {
              uVar14 = FUN_100a06e0(uVar16);
            }
            else {
              uVar14 = (ulonglong)local_29c;
              uVar15 = FUN_1009dc80(uVar16,0,uVar14);
              if ((uVar15 & 0xffffffff) != 0) {
                uVar14 = uVar15 - uVar16;
              }
            }
          }
          else {
            bVar1 = *(byte *)uVar16;
            uVar16 = uVar16 + 1;
            uVar14 = (ulonglong)bVar1;
            if ((cStack_2a6 != '\0') && ((int)local_29c < (int)(uint)bVar1)) {
              uVar14 = (ulonglong)local_29c;
            }
          }
          goto LAB_100a02c8;
        }
        if (bStack_2a3 < 0x6e) {
          if (0x69 < bStack_2a3) goto LAB_100a0284;
LAB_1009f984:
          if (local_2a4 == 6) {
            if (iVar9 == 0) {
              if (local_278 != 0) {
                local_298 = 0x10;
                local_270 = 0;
              }
              pdStack00000024 = (double *)(((int)pdStack00000024 + 0xfU & 0xfffffff0) + 0x10);
            }
            if (local_270._1_1_ == 1) {
              unaff_r29 = (ulonglong)(short)*puVar21;
            }
            else if (local_270._1_1_ == 0) {
              unaff_r29 = (ulonglong)(char)*pbVar24;
            }
            else if (local_270._1_1_ < 3) {
              unaff_r29 = (ulonglong)(uint)*pfVar19;
            }
          }
          else if (local_2a4 == 3) {
            unaff_r29 = (ulonglong)*(uint *)pdStack00000024;
            pdStack00000024 = (double *)((int)pdStack00000024 + 4);
          }
          else if (local_2a4 == 4) {
            unaff_r21 = (ulonglong)*(uint *)pdStack00000024;
            unaff_r22 = (ulonglong)*(uint *)((int)pdStack00000024 + 4);
            pdStack00000024 = pdStack00000024 + 1;
          }
          else {
            unaff_r29 = (ulonglong)*(uint *)pdStack00000024;
            pdStack00000024 = (double *)((int)pdStack00000024 + 4);
          }
          if (local_2a4 == 2) {
            unaff_r29 = (ulonglong)(short)unaff_r29;
          }
          if (local_2a4 == 1) {
            unaff_r29 = (ulonglong)(char)unaff_r29;
          }
          if (local_2a4 == 4) {
            uVar16 = FUN_1009e900(unaff_r21,unaff_r22,lVar18);
          }
          else {
            uVar16 = FUN_1009e6c0(unaff_r29,lVar18);
          }
          if (uVar16 == 0) goto LAB_100a0284;
          uVar14 = lVar17 - uVar16;
          goto LAB_100a02c8;
        }
        pdVar10 = (double *)((int)pdStack00000024 + 4);
        piVar3 = *(int **)pdStack00000024;
        pdStack00000024 = pdVar10;
        if (local_2a4 == 2) {
          *(short *)piVar3 = (short)lVar25;
        }
        else {
          iVar11 = (int)lVar25;
          if (local_2a4 < 2) {
            if (local_2a4 == 0) {
              *piVar3 = iVar11;
            }
          }
          else if (local_2a4 == 4) {
            piVar3[1] = iVar11;
            *piVar3 = iVar11 >> 0x1f;
          }
          else if (local_2a4 < 4) {
            *piVar3 = iVar11;
          }
        }
      }
      else {
        if ((bStack_2a3 != 0x78) && ((0x77 < bStack_2a3 || (0x75 < bStack_2a3)))) goto LAB_100a0284;
LAB_1009fbbc:
        if (local_2a4 == 6) {
          if (iVar9 == 0) {
            if (local_278 != 0) {
              local_298 = 0x10;
              local_270 = 0;
            }
            pdStack00000024 = (double *)(((int)pdStack00000024 + 0xfU & 0xfffffff0) + 0x10);
          }
          if (local_270._1_1_ == 1) {
            unaff_r29 = (ulonglong)*puVar21;
          }
          else if (local_270._1_1_ == 0) {
            unaff_r29 = (ulonglong)*pbVar24;
          }
          else if (local_270._1_1_ < 3) {
            unaff_r29 = (ulonglong)(uint)*pfVar19;
          }
        }
        else if (local_2a4 == 3) {
          unaff_r29 = (ulonglong)*(uint *)pdStack00000024;
          pdStack00000024 = (double *)((int)pdStack00000024 + 4);
        }
        else if (local_2a4 == 4) {
          unaff_r21 = (ulonglong)*(uint *)pdStack00000024;
          unaff_r22 = (ulonglong)*(uint *)((int)pdStack00000024 + 4);
          pdStack00000024 = pdStack00000024 + 1;
        }
        else {
          unaff_r29 = (ulonglong)*(uint *)pdStack00000024;
          pdStack00000024 = (double *)((int)pdStack00000024 + 4);
        }
        if (local_2a4 == 2) {
          unaff_r29 = unaff_r29 & 0xffff;
        }
        if (local_2a4 == 1) {
          unaff_r29 = unaff_r29 & 0xff;
        }
        if (local_2a4 == 4) {
          uVar16 = FUN_1009e900(unaff_r21,unaff_r22,lVar18);
        }
        else {
          uVar16 = FUN_1009e6c0(unaff_r29,lVar18);
        }
        if (uVar16 == 0) {
LAB_100a0284:
          lVar17 = FUN_100a06e0(lVar8);
          if ((lVar17 == 0) || (iVar9 = FUN_100a3200(param_2,lVar8), iVar9 != 0)) {
            return lVar25 + lVar17;
          }
          return -1;
        }
        uVar14 = lVar17 - uVar16;
LAB_100a02c8:
        uVar15 = uVar14;
        if (local_2a8 != '\0') {
          cVar5 = ' ';
          if (local_2a8 == '\x02') {
            cVar5 = '0';
          }
          cVar2 = *(char *)uVar16;
          if ((((cVar2 == '+') || (cVar2 == '-')) || (cVar2 == ' ')) && (cVar5 == '0')) {
            iVar11 = FUN_100a3200(param_2,uVar16,1);
            uVar7 = (ulonglong)local_30c;
            if (iVar11 == 0) {
              return -1;
            }
            uVar16 = uVar16 + 1;
            uVar15 = uVar14 - 1;
          }
          for (; (int)uVar14 < local_2a0; uVar14 = uVar14 + 1) {
            iVar11 = FUN_100a3200(param_2,uVar6 - 0x2c0,1);
            uVar7 = (ulonglong)local_30c;
            if (iVar11 == 0) {
              return -1;
            }
          }
        }
        if ((int)uVar15 != 0) {
          iVar11 = FUN_100a3200(param_2,uVar16,uVar15);
          uVar7 = (ulonglong)local_30c;
          if (iVar11 == 0) {
            return -1;
          }
        }
        if (local_2a8 == '\0') {
          for (; (int)uVar14 < local_2a0; uVar14 = uVar14 + 1) {
            iVar11 = FUN_100a3200(param_2,uVar6 - 0x2bf,1);
            uVar7 = (ulonglong)local_30c;
            if (iVar11 == 0) {
              return -1;
            }
          }
        }
        lVar25 = lVar25 + uVar14;
        if (local_2a4 == 6) {
          iVar9 = iVar9 + 1;
          lVar20 = lVar20 + 2;
          lVar22 = lVar22 + 4;
          lVar23 = lVar23 + 1;
          if (iVar9 < local_298) {
            if ((local_294 != (char *)0x0) && (0 < (int)local_28c)) {
              if (local_28c == 1) {
                iVar11 = FUN_100a3200(param_2,local_294,1);
                if (iVar11 == 0) {
                  return -1;
                }
              }
              else {
                iVar11 = FUN_100a3200(param_2);
                if (iVar11 == 0) {
                  return -1;
                }
              }
              uVar7 = (ulonglong)local_30c;
              lVar25 = lVar25 + (ulonglong)local_28c;
            }
            local_2a0 = local_280;
            local_29c = local_27c;
          }
        }
      }
    } while ((local_2a4 == 6) && (iVar9 < local_298));
  } while( true );
}


// ==== FUN_100a0500 @ 100a0500 ====

undefined8 FUN_100a0500(uint *param_1,undefined8 param_2,longlong param_3)

{
  ulonglong uVar1;
  longlong lVar2;
  
  uVar1 = (ulonglong)param_1[2];
  lVar2 = param_1[1] - uVar1;
  if ((uVar1 + param_3 & 0xffffffff) <= (ulonglong)param_1[1]) {
    lVar2 = param_3;
  }
  FUN_1009d960(*param_1 + uVar1,param_2,lVar2);
  param_1[2] = param_1[2] + (int)lVar2;
  return 1;
}


// ==== FUN_100a0570 @ 100a0570 ====

void FUN_100a0570(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  undefined1 local_18 [24];
  
  uVar2 = FUN_1009f7d0(PTR_PTR_100ab050,local_18);
  if (param_1 != 0) {
    uVar1 = param_2 - 1;
    if (uVar2 < param_2) {
      uVar1 = uVar2;
    }
    *(undefined1 *)(param_1 + uVar1) = 0;
  }
  return;
}


// ==== FUN_100a05e0 @ 100a05e0 ====

void FUN_100a05e0(undefined8 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6,undefined4 param_7,undefined4 param_8)

{
  undefined4 uStack0000001c;
  undefined4 uStack00000020;
  undefined4 uStack00000024;
  undefined4 uStack00000028;
  undefined4 uStack0000002c;
  undefined4 uStack00000030;
  undefined4 uStack00000034;
  
  uStack0000001c = param_2;
  uStack00000020 = param_3;
  uStack00000024 = param_4;
  uStack00000028 = param_5;
  uStack0000002c = param_6;
  uStack00000030 = param_7;
  uStack00000034 = param_8;
  FUN_100a0570(param_1,0xffffffffffffffff,param_2,&uStack00000020);
  return;
}


// ==== FUN_100a0630 @ 100a0630 ====

undefined8 FUN_100a0630(int param_1)

{
  int iVar1;
  undefined8 uVar2;
  
  if ((param_1 < 1) || (6 < param_1)) {
    uVar2 = 0xffffffffffffffff;
  }
  else {
    iVar1 = *(int *)(&DAT_100b8c64 + param_1 * 4);
    if ((iVar1 == 1) || ((*(int *)(&DAT_100b8c64 + param_1 * 4) = 0, iVar1 == 0 && (param_1 == 1))))
    {
      uVar2 = 0;
    }
    else {
      if (iVar1 == 0) {
        FUN_1009c890(0);
      }
      FUN_100a3200(param_1);
      uVar2 = 0;
    }
  }
  return uVar2;
}


// ==== FUN_100a06e0 @ 100a06e0 ====

longlong FUN_100a06e0(int param_1)

{
  longlong lVar1;
  char *pcVar2;
  
  pcVar2 = (char *)(param_1 + -1);
  lVar1 = -1;
  do {
    pcVar2 = pcVar2 + 1;
    lVar1 = lVar1 + 1;
  } while (*pcVar2 != '\0');
  return lVar1;
}


// ==== FUN_100a0700 @ 100a0700 ====

void FUN_100a0700(int param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar3 = (char *)(param_2 + -1);
  pcVar2 = (char *)(param_1 + -1);
  do {
    pcVar3 = pcVar3 + 1;
    cVar1 = *pcVar3;
    pcVar2 = pcVar2 + 1;
    *pcVar2 = cVar1;
  } while (cVar1 != '\0');
  return;
}


// ==== FUN_100a0720 @ 100a0720 ====

void FUN_100a0720(int param_1,int param_2,longlong param_3)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  
  pcVar3 = (char *)(param_2 + -1);
  pcVar2 = (char *)(param_1 + -1);
  param_3 = param_3 + 1;
  do {
    param_3 = param_3 + -1;
    if (param_3 == 0) {
      return;
    }
    pcVar3 = pcVar3 + 1;
    cVar1 = *pcVar3;
    pcVar2 = pcVar2 + 1;
    *pcVar2 = cVar1;
  } while (cVar1 != '\0');
  while (param_3 = param_3 + -1, param_3 != 0) {
    pcVar2 = pcVar2 + 1;
    *pcVar2 = '\0';
  }
  return;
}


// ==== FUN_100a0770 @ 100a0770 ====

void FUN_100a0770(int param_1,int param_2)

{
  char cVar1;
  char *pcVar2;
  char *pcVar3;
  char *pcVar4;
  
  pcVar4 = (char *)(param_2 + -1);
  pcVar2 = (char *)(param_1 + -1);
  do {
    pcVar3 = pcVar2;
    pcVar2 = pcVar3 + 1;
  } while (pcVar3[1] != '\0');
  do {
    pcVar4 = pcVar4 + 1;
    cVar1 = *pcVar4;
    pcVar3 = pcVar3 + 1;
    *pcVar3 = cVar1;
  } while (cVar1 != '\0');
  return;
}


// ==== FUN_100a07a0 @ 100a07a0 ====

longlong FUN_100a07a0(int param_1,int param_2)

{
  ulonglong uVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)(param_1 + -1);
  pbVar2 = (byte *)(param_2 + -1);
  do {
    pbVar3 = pbVar3 + 1;
    uVar1 = (ulonglong)*pbVar3;
    pbVar2 = pbVar2 + 1;
    if (uVar1 != *pbVar2) {
      return uVar1 - *pbVar2;
    }
  } while (uVar1 != 0);
  return 0;
}


// ==== FUN_100a07e0 @ 100a07e0 ====

char * FUN_100a07e0(int param_1,char param_2)

{
  char *pcVar1;
  
  pcVar1 = (char *)(param_1 + -1);
  while( true ) {
    pcVar1 = pcVar1 + 1;
    if (*pcVar1 == '\0') break;
    if (*pcVar1 == param_2) {
      return pcVar1;
    }
  }
  if (param_2 == '\0') {
    return pcVar1;
  }
  return (char *)0x0;
}


// ==== FUN_100a0814 @ 100a0814 ====

/* WARNING: Removing unreachable block (ram,0x100a09cc) */

undefined8 FUN_100a0814(undefined8 param_1,int *param_2)

{
  short sVar2;
  undefined8 uVar1;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  undefined1 local_1c [4];
  undefined1 local_18 [4];
  undefined2 local_14 [10];
  
  sVar2 = .glue::FSpOpenDF(param_1,1,local_14);
  if (sVar2 == 0) {
    sVar2 = .glue::FSRead(local_14[0],local_18,&local_38);
    if (sVar2 == 0) {
      if ((local_38 == 1) &&
         ((((local_34 == 1 || (local_34 == 2)) && (local_24 < 0x80)) && (local_20 < 0x100)))) {
        FUN_1009dc40(param_2,0,0x4c4);
        if ((local_24 == 0) || (sVar2 = .glue::FSRead(local_14[0],local_18,param_2 + 1), sVar2 == 0)
           ) {
          if ((local_20 == 0) ||
             (sVar2 = .glue::FSRead(local_14[0],local_18,param_2 + 0x27), sVar2 == 0)) {
            .glue::FSRead(local_14[0],local_18,local_1c);
            sVar2 = .glue::FSRead(local_14[0],local_18,param_2 + 0xe8);
            if (((sVar2 == 0) && (*(short *)(param_2 + 0xe8) != 0)) &&
               (sVar2 = .glue::FSRead(local_14[0],local_18,(int)param_2 + 0x3a2), sVar2 != 0)) {
              FUN_1009dc40((int)param_2 + 0x3a2,0,0x120);
            }
            .glue::FSClose(local_14[0]);
            *param_2 = local_34;
            param_2[0x21] = local_30;
            param_2[0x22] = local_2c;
            param_2[0x67] = local_28;
            *(undefined1 *)((int)param_2 + local_24 + 4) = 0;
            *(undefined1 *)((int)param_2 + local_20 + 0x9c) = 0;
            FUN_100a12e0(param_2[0x22],param_2 + 0x23);
            uVar1 = 1;
          }
          else {
            .glue::FSClose(local_14[0]);
            uVar1 = 0;
          }
        }
        else {
          .glue::FSClose(local_14[0]);
          uVar1 = 0;
        }
      }
      else {
        .glue::FSClose(local_14[0]);
        uVar1 = 0;
      }
    }
    else {
      .glue::FSClose(local_14[0]);
      uVar1 = 0;
    }
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}


// ==== FUN_100a0ab4 @ 100a0ab4 ====

undefined8 FUN_100a0ab4(longlong param_1)

{
  short sVar1;
  
  sVar1 = .glue::FSMakeFSSpec(0,0,&DAT_100b6c90,param_1);
  if (sVar1 != 0) {
    sVar1 = .glue::FindFolder(0xffffffffffff8000,0x74656d70,1,param_1,param_1 + 2);
    if (sVar1 != 0) {
      return 0;
    }
    .glue::BlockMoveData(&DAT_100b6c90,param_1 + 6,(ulonglong)DAT_100b6c90 + 1);
  }
  return 1;
}


// ==== FUN_100a0b54 @ 100a0b54 ====

ulonglong FUN_100a0b54(void)

{
  char cVar2;
  ulonglong uVar1;
  undefined1 auStack_58 [88];
  
  cVar2 = FUN_100a0ab4(auStack_58);
  if (cVar2 == '\0') {
    uVar1 = 0;
  }
  else {
    FUN_100a0c88(&DAT_100b7194);
    uVar1 = FUN_100a0814(auStack_58,&DAT_100b7194);
    if (((uVar1 & 0xff) == 0) || (cVar2 = FUN_100a11d0(), cVar2 != '\0')) {
      .glue::FSpDelete(auStack_58);
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}


// ==== FUN_100a0bd8 @ 100a0bd8 ====

void FUN_100a0bd8(void)

{
  undefined4 uVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  undefined **ppuVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  longlong lVar7;
  
  ppuVar4 = &_toc;
  lVar7 = 0x98;
  puVar2 = (undefined4 *)0x100b718c;
  puVar3 = (undefined4 *)0x100b6cc8;
  do {
    puVar6 = puVar3;
    puVar5 = puVar2;
    uVar1 = puVar5[3];
    puVar6[2] = puVar5[2];
    puVar6[3] = uVar1;
    lVar7 = lVar7 + -1;
    puVar2 = puVar5 + 2;
    puVar3 = puVar6 + 2;
  } while (lVar7 != 0);
  puVar6[4] = puVar5[4];
  FUN_100a0c88();
  *(undefined1 *)((int)ppuVar4 + -0x6e36) = 0;
  *(undefined1 *)((int)ppuVar4 + -0x6e37) = 0;
  return;
}


// ==== FUN_100a0c38 @ 100a0c38 ====

undefined8 FUN_100a0c38(void)

{
  if (DAT_100b6cd0 - 1U < 2) {
    return 1;
  }
  return 0;
}


// ==== FUN_100a0c58 @ 100a0c58 ====

bool FUN_100a0c58(void)

{
  return DAT_100b6cd0 == 1;
}


// ==== FUN_100a0c70 @ 100a0c70 ====

undefined * FUN_100a0c70(void)

{
  return &DAT_100b6d5c;
}


// ==== FUN_100a0c7c @ 100a0c7c ====

undefined4 * FUN_100a0c7c(void)

{
  return &DAT_100b6cd4;
}


// ==== FUN_100a0c88 @ 100a0c88 ====

void FUN_100a0c88(undefined4 *param_1)

{
  *param_1 = 0;
  *(undefined1 *)(param_1 + 1) = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  *(undefined1 *)(param_1 + 0x27) = 0;
  param_1[0x67] = 0;
  param_1[0x68] = 0;
  return;
}


// ==== FUN_100a0cac @ 100a0cac ====

void FUN_100a0cac(void)

{
  undefined **ppuVar1;
  char cVar3;
  short sVar2;
  int local_4c;
  undefined1 local_28 [4];
  undefined1 auStack_24 [8];
  undefined1 auStack_1c [8];
  undefined1 auStack_14 [20];
  
  ppuVar1 = &_toc;
  cVar3 = FUN_100a0c58();
  if (((cVar3 != '\0') && (*(char *)((int)ppuVar1 + -0x6e37) == '\0')) &&
     (sVar2 = .glue::AECreateDesc(0x7369676e,local_28,4,auStack_14), sVar2 == 0)) {
    sVar2 = .glue::AECreateAppleEvent
                      (0x47526772,0x52656479,auStack_14,0xffffffffffffffff,0,auStack_1c);
    if (sVar2 == 0) {
      sVar2 = .glue::AESend(auStack_1c,auStack_24,0x33,1,0xfffffffffffffffe,0,0);
      if (sVar2 == 0) {
        .glue::AEDisposeDesc(auStack_24);
      }
      .glue::AEDisposeDesc(auStack_1c);
    }
    .glue::AEDisposeDesc(auStack_14);
    *(undefined1 *)(local_4c + -0x6e37) = 1;
  }
  return;
}


// ==== FUN_100a0d9c @ 100a0d9c ====

void FUN_100a0d9c(void)

{
  ulonglong uVar1;
  char cVar3;
  short sVar2;
  int local_4c;
  undefined1 local_28 [4];
  undefined1 auStack_24 [8];
  undefined1 auStack_1c [8];
  undefined1 auStack_14 [20];
  
  uVar1 = ZEXT48(&_toc);
  cVar3 = FUN_100a0c38();
  if (cVar3 != '\0') {
    .glue::GetDateTime(uVar1 - 0x6e30);
    DAT_100b9080 = 0;
    DAT_100b9084 = 0;
    *(undefined4 *)(local_4c + -0x6e34) = 0;
    sVar2 = .glue::AECreateDesc(0x7369676e,local_28,4,auStack_14);
    if (sVar2 == 0) {
      sVar2 = .glue::AECreateAppleEvent
                        (0x47526772,0x4742676e,auStack_14,0xffffffffffffffff,0,auStack_1c);
      if (sVar2 == 0) {
        sVar2 = .glue::AESend(auStack_1c,auStack_24,0x33,1,0xfffffffffffffffe,0,0);
        if (sVar2 == 0) {
          .glue::AEDisposeDesc(auStack_24);
        }
        .glue::AEDisposeDesc(auStack_1c);
      }
      .glue::AEDisposeDesc(auStack_14);
      *(undefined1 *)(local_4c + -0x6e36) = 1;
    }
  }
  return;
}


// ==== FUN_100a0ea4 @ 100a0ea4 ====

void FUN_100a0ea4(undefined4 param_1,undefined4 param_2)

{
  char cVar1;
  
  cVar1 = FUN_100a0c38();
  if (cVar1 != '\0') {
    DAT_100b9080 = param_1;
    DAT_100b9084 = param_2;
  }
  return;
}


// ==== FUN_100a0ef8 @ 100a0ef8 ====

void FUN_100a0ef8(undefined4 param_1,undefined4 param_2)

{
  undefined **ppuVar1;
  char cVar2;
  
  ppuVar1 = &_toc;
  cVar2 = FUN_100a0c38();
  if ((cVar2 != '\0') && ((int)ppuVar1[-0x1b8d] < 0x80)) {
    *(undefined4 *)(&DAT_100b8c80 + (int)ppuVar1[-0x1b8d] * 8) = param_1;
    *(undefined4 *)(&DAT_100b8c84 + (int)ppuVar1[-0x1b8d] * 8) = param_2;
    ppuVar1[-0x1b8d] = ppuVar1[-0x1b8d] + 1;
  }
  return;
}


// ==== FUN_100a0f74 @ 100a0f74 ====

void FUN_100a0f74(void)

{
  undefined **ppuVar1;
  char cVar3;
  short sVar2;
  int local_4c;
  int local_28;
  undefined1 local_24 [4];
  undefined1 auStack_20 [8];
  undefined1 auStack_18 [8];
  undefined1 auStack_10 [16];
  
  ppuVar1 = &_toc;
  cVar3 = FUN_100a0c38();
  if (((cVar3 != '\0') && (*(char *)((int)ppuVar1 + -0x6e36) != '\0')) &&
     (sVar2 = .glue::AECreateDesc(0x7369676e,local_24,4,auStack_10), sVar2 == 0)) {
    .glue::GetDateTime(&local_28);
    *(int *)(local_4c + -0x6e30) = local_28 - *(int *)(local_4c + -0x6e30);
    sVar2 = .glue::AECreateAppleEvent
                      (0x47526772,0x47456e64,auStack_10,0xffffffffffffffff,0,auStack_18);
    if (sVar2 == 0) {
      .glue::AEPutParamPtr(auStack_18,0x4754696d,0x6d61676e,local_4c + -0x6e30,4);
      .glue::AEPutParamPtr(auStack_18,0x53636f72,0x6c6f6e67,local_4c + 0x6cb0,8);
      .glue::AEPutParamPtr
                (auStack_18,0x41536372,0x6c6f6e67,local_4c + 0x68b0,
                 *(int *)(local_4c + -0x6e34) << 3);
      sVar2 = .glue::AESend(auStack_18,auStack_20,0x33,1,0xfffffffffffffffe,0,0);
      if (sVar2 == 0) {
        .glue::AEDisposeDesc(auStack_20);
      }
      .glue::AEDisposeDesc(auStack_18);
    }
    .glue::AEDisposeDesc(auStack_10);
  }
  return;
}


// ==== FUN_100a10e8 @ 100a10e8 ====

void FUN_100a10e8(void)

{
  undefined **ppuVar1;
  char cVar3;
  short sVar2;
  undefined1 local_28 [4];
  undefined1 auStack_24 [8];
  undefined1 auStack_1c [8];
  undefined1 auStack_14 [20];
  
  ppuVar1 = &_toc;
  cVar3 = FUN_100a0c58();
  if (((cVar3 != '\0') && (*(char *)((int)ppuVar1 + -0x6e37) != '\0')) &&
     (sVar2 = .glue::AECreateDesc(0x7369676e,local_28,4,auStack_14), sVar2 == 0)) {
    sVar2 = .glue::AECreateAppleEvent
                      (0x47526772,0x48436c73,auStack_14,0xffffffffffffffff,0,auStack_1c);
    if (sVar2 == 0) {
      sVar2 = .glue::AESend(auStack_1c,auStack_24,0x33,1,0xfffffffffffffffe,0,0);
      if (sVar2 == 0) {
        .glue::AEDisposeDesc(auStack_24);
      }
      .glue::AEDisposeDesc(auStack_1c);
    }
    .glue::AEDisposeDesc(auStack_14);
  }
  return;
}


// ==== FUN_100a11d0 @ 100a11d0 ====

bool FUN_100a11d0(void)

{
  short sVar1;
  undefined1 local_48 [8];
  undefined1 local_40 [16];
  int local_30;
  int local_2c;
  
  do {
    sVar1 = .glue::GetNextProcess(local_48);
    if (sVar1 == 0) {
      sVar1 = .glue::GetProcessInformation(local_48,local_40);
    }
    if (local_2c == 0x47526772) {
      if (local_30 == 0x4150504c) break;
    }
  } while (sVar1 == 0);
  return sVar1 == 0;
}


// ==== FUN_100a1264 @ 100a1264 ====

void FUN_100a1264(int *param_1,ulonglong param_2)

{
  ulonglong uVar1;
  ulonglong uVar2;
  char *pcVar3;
  
  pcVar3 = (char *)*param_1;
  uVar2 = (param_2 & 0xffffffff) / 100;
  if ((int)uVar2 == 0) {
    uVar2 = (param_2 & 0xffffffff) / 10;
    if ((int)uVar2 != 0) {
      *pcVar3 = (char)uVar2 + '0';
      param_2 = param_2 + (longlong)(int)((param_2 & 0xffffffff) / 10) * -10;
      pcVar3 = pcVar3 + 1;
    }
  }
  else {
    param_2 = param_2 + (longlong)(int)((param_2 & 0xffffffff) / 100) * -100;
    uVar1 = (param_2 & 0xffffffff) / 10;
    *pcVar3 = (char)uVar2 + '0';
    param_2 = param_2 + (longlong)(int)uVar1 * -10;
    pcVar3[1] = (char)uVar1 + '0';
    pcVar3 = pcVar3 + 2;
  }
  *pcVar3 = (char)param_2 + '0';
  *param_1 = (int)(pcVar3 + 1);
  return;
}


// ==== FUN_100a12e0 @ 100a12e0 ====

void FUN_100a12e0(ulonglong param_1,undefined1 *param_2)

{
  undefined4 uStack0000001c;
  
  if (param_1 == 0) {
    *param_2 = 0;
  }
  else {
    uStack0000001c = param_2;
    FUN_100a1264(&uStack0000001c,(param_1 & 0xffffffff) >> 0x18);
    *uStack0000001c = 0x2e;
    uStack0000001c = uStack0000001c + 1;
    FUN_100a1264(&uStack0000001c,(param_1 & 0xffffffff) >> 0x10 & 0xff);
    *uStack0000001c = 0x2e;
    uStack0000001c = uStack0000001c + 1;
    FUN_100a1264(&uStack0000001c,(param_1 & 0xffffffff) >> 8 & 0xff);
    *uStack0000001c = 0x2e;
    uStack0000001c = uStack0000001c + 1;
    FUN_100a1264(&uStack0000001c,param_1 & 0xff);
    *uStack0000001c = 0;
  }
  return;
}


// ==== FUN_100a3200 @ 100a3200 ====

void FUN_100a3200(void)

{
  undefined4 *in_r12;
  undefined **ppuStack00000014;
  
  ppuStack00000014 = &_toc;
                    /* WARNING: Could not recover jumptable at 0x100a3210. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*(code *)*in_r12)();
  return;
}
