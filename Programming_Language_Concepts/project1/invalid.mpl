modul faulty_module(giris bit clk, giris bit rst, cikis yazmac tam output) {
  tam a, b := 5;
  bit data_in[7:0] := 0b1010;
  ondalik ratio := 1.25;

  hep (yukselen clk) {
    eger (rst == 0b1 ve a < 10) {
      output := ;
    }
    yoksa {
      output := a + 1;
    }
  }
}
