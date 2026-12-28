# Links the German language files of SVOX Pico into the module.
  .section .rodata.lang_ta,"",@
  .globl lang_ta
  .p2align 4
lang_ta:
  .incbin "de-DE_ta.bin"
  .size lang_ta, 440732

  .section .rodata.lang_sg,"",@
  .globl lang_sg
  .p2align 4
lang_sg:
  .incbin "de-DE_gl0_sg.bin"
  .size lang_sg, 634996
