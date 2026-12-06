/* Boot entrypoint uses an unsigned ORI low half for the BSS size. */
main_BSS_CLEAR_HI = main_BSS_SIZE >> 16;
main_BSS_CLEAR_LO = main_BSS_SIZE & 0xFFFF;
