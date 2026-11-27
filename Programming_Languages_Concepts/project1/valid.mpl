modul sayac(giris bit clk, giris bit rst, cikis yazmac tam deger) {
  tam a, b := 5;
  bit x[7:0] := 0b1010;
  hep (yukselen clk) {
    eger (rst == 0b1 ve a < 3) {
      deger := 0;
    }
    yoksa {
      deger := deger + 1;
    }
  }
  tekrar (a < 10) {
    a := a + 1 * (b - 2);
    b := x ve y;
  }
}
