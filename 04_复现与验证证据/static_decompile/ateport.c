//========================================================
// FUNC getAteServerPort @ 004845a4 size=88
//========================================================

undefined4 getAteServerPort(int param_1)

{
  code *pcVar1;
  int iVar2;
  
  iVar2 = getRadioNum();
  if (iVar2 < param_1) {
    printf((char *)(DAT_00484604 + 0x4845d8),DAT_00484600 + 0x4845d4,DAT_004845fc + 0x4845d0,
           DAT_00484608);
    uRam00000000 = 0;
                    /* WARNING: Does not return */
    pcVar1 = (code *)software_udf(0,0x4845e0);
    (*pcVar1)();
  }
  return *(undefined4 *)((int)&DAT_00484668 + param_1 * 0x3d4 + DAT_0048460c);
}


//========================================================
// FUNC getRadioNum @ 0048359c size=12
//========================================================

undefined4 getRadioNum(void)

{
  return *(undefined4 *)((int)&DAT_004835a8 + DAT_004835a8);
}


