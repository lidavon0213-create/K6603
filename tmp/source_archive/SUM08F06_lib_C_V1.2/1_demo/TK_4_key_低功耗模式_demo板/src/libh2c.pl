 #!/usr/bin/perl -w
 #$input_file = $ARGV[0];
 $input_file = LP_lib_tk;
  if (open rd_in, "< ./$input_file.h") {
    print "read fun_test right \n";
    open  (wr_o, "> ./$input_file.c");
    $gp0_p0_oe = 0; $gp1_p0_oe = 0; $gp2_p0_oe = 0; $gp3_p0_oe = 0; $gp4_p0_oe = 0; $gp5_p0_oe = 0;
    $gp0_p1_oe = 0; $gp1_p1_oe = 0; $gp2_p1_oe = 0; $gp3_p1_oe = 0; $gp4_p1_oe = 0; $gp5_p1_oe = 0;
    $gp0_p2_oe = 0; $gp1_p2_oe = 0; $gp2_p2_oe = 0; $gp3_p2_oe = 0; $gp4_p2_oe = 0; $gp5_p2_oe = 0;
    $gp0_p3_oe = 0; $gp1_p3_oe = 0; $gp2_p3_oe = 0; $gp3_p3_oe = 0; $gp4_p3_oe = 0; $gp5_p3_oe = 0;
    $gp0_tkl =0; $gp1_tkl =0; $gp2_tkl =0;  $gp3_tkl =0; $gp4_tkl =0; $gp5_tkl =0;
    $gp0_tkm =0; $gp1_tkm =0; $gp2_tkm =0;  $gp3_tkm =0; $gp4_tkm =0; $gp5_tkm =0;
    $gp0_tkh =0; $gp1_tkh =0; $gp2_tkh =0;  $gp3_tkh =0; $gp4_tkh =0; $gp5_tkh =0;
    while (<rd_in>) {
      $rd_new = $_;
      if(/LP_P/){
        @ar_1 = split (/\s+/, $rd_new);
        @ar_2 = split (/_/, $rd_new);
        $_ = @ar_1[0];
	if(/\/\//) {
	}
	else {
          data_cap_gp0();
          data_cap_gp1();
          data_cap_gp2();
          data_cap_gp3();
          data_cap_gp4();
          data_cap_gp5();
        }
      }
      if(/LP_AllSensorNums/){
        @ar_3 = split (/define/, $rd_new);
        $_ = @ar_3[0];
	if(/\/\//) {
	}
	else {
          @ar_3 = split (/\s+/, $rd_new);
	  $gp_all = @ar_3[2];
        }
      }
    }
    Head_print();
    SCAN_print();
    Data_print();   
  }
  else {
    print "Error read $input_file.hex \n ";
    close(rd_in);
    exit;
  }

sub SCAN_print {
  printf wr_o "void LP_TK_scan(){"."\n";  
  printf wr_o "uint ov_cnt;"."\n";
  printf wr_o "TK_IF = 0;"."\n";
  printf wr_o "if ((LP_SensorCounted < LP_AllSensorNums) && (TK_C0&0x01)==0x00) {"."\n";
  printf wr_o "  P2_OE |= 0x01;"."\n";
  printf wr_o "  P2_0 = 0;"."\n";
  printf wr_o "  switch (LP_SensorCounted){"."\n";      
  printf wr_o "#ifdef LP_TK_NUM_0"."\n";
  printf wr_o "    case LP_TK_NUM_0:"."\n";
  printf wr_o "      P0_OE &= ~(0x%x);  \/\/p0"."\n",$gp0_p0_oe;
  printf wr_o "      P1_OE &= ~(0x%x);  \/\/p1"."\n",$gp0_p1_oe;
  printf wr_o "      P2_OE &= ~(0x%x);  \/\/p2"."\n",$gp0_p2_oe;
  printf wr_o "      TK_CHEL = 0x%x;"."\n",$gp0_tkl;
  printf wr_o "      TK_CHEH = 0x%x;"."\n",$gp0_tkm;
  printf wr_o "      LP_TKThreshold[LP_TK_NUM_0] = LP_TK0_ini;"."\n";
  printf wr_o "      break;"."\n";
  printf wr_o "#endif"."\n";  
  printf wr_o "#ifdef LP_TK_NUM_1"."\n";
  printf wr_o "    case LP_TK_NUM_1:"."\n";
  printf wr_o "      P0_OE &= ~(0x%x);  \/\/p0"."\n",$gp1_p0_oe;
  printf wr_o "      P1_OE &= ~(0x%x);  \/\/p1"."\n",$gp1_p1_oe;
  printf wr_o "      P2_OE &= ~(0x%x);  \/\/p2"."\n",$gp1_p2_oe;
  printf wr_o "      TK_CHEL = 0x%x;"."\n",$gp1_tkl;
  printf wr_o "      TK_CHEH = 0x%x;"."\n",$gp1_tkm;
  printf wr_o "      LP_TKThreshold[LP_TK_NUM_1] = LP_TK1_ini;"."\n";     
  printf wr_o "      break;"."\n";  
  printf wr_o "#endif"."\n";    
  printf wr_o "#ifdef LP_TK_NUM_2"."\n";
  printf wr_o "    case LP_TK_NUM_2:"."\n";
  printf wr_o "      P0_OE &= ~(0x%x);  \/\/p0"."\n",$gp2_p0_oe;
  printf wr_o "      P1_OE &= ~(0x%x);  \/\/p1"."\n",$gp2_p1_oe;
  printf wr_o "      P2_OE &= ~(0x%x);  \/\/p2"."\n",$gp2_p2_oe;
  printf wr_o "      TK_CHEL = 0x%x;"."\n",$gp2_tkl;
  printf wr_o "      TK_CHEH = 0x%x;"."\n",$gp2_tkm;
  printf wr_o "      LP_TKThreshold[LP_TK_NUM_2] = LP_TK2_ini;"."\n";     
  printf wr_o "      break;"."\n";  
  printf wr_o "#endif"."\n";    
  printf wr_o "#ifdef LP_TK_NUM_3"."\n";
  printf wr_o "    case LP_TK_NUM_3:"."\n";
  printf wr_o "      P0_OE &= ~(0x%x);  \/\/p0"."\n",$gp3_p0_oe;
  printf wr_o "      P1_OE &= ~(0x%x);  \/\/p1"."\n",$gp3_p1_oe;
  printf wr_o "      P2_OE &= ~(0x%x);  \/\/p2"."\n",$gp3_p2_oe;
  printf wr_o "      TK_CHEL = 0x%x;"."\n",$gp3_tkl;
  printf wr_o "      TK_CHEH = 0x%x;"."\n",$gp3_tkm;
  printf wr_o "      LP_TKThreshold[LP_TK_NUM_3] = LP_TK3_ini;"."\n";     
  printf wr_o "      break;"."\n";  
  printf wr_o "#endif"."\n";    
  printf wr_o "#ifdef LP_TK_NUM_4"."\n";
  printf wr_o "    case LP_TK_NUM_4:"."\n";
  printf wr_o "      P0_OE &= ~(0x%x);  \/\/p0"."\n",$gp4_p0_oe;
  printf wr_o "      P1_OE &= ~(0x%x);  \/\/p1"."\n",$gp4_p1_oe;
  printf wr_o "      P2_OE &= ~(0x%x);  \/\/p2"."\n",$gp4_p2_oe;
  printf wr_o "      TK_CHEL = 0x%x;"."\n",$gp4_tkl;
  printf wr_o "      TK_CHEH = 0x%x;"."\n",$gp4_tkm;
  printf wr_o "      LP_TKThreshold[LP_TK_NUM_4] = LP_TK4_ini;"."\n";     
  printf wr_o "      break;"."\n";  
  printf wr_o "#endif"."\n";    
  printf wr_o "#ifdef LP_TK_NUM_5"."\n";
  printf wr_o "    case LP_TK_NUM_5:"."\n";
  printf wr_o "      P0_OE &= ~(0x%x);  \/\/p0"."\n",$gp5_p0_oe;
  printf wr_o "      P1_OE &= ~(0x%x);  \/\/p1"."\n",$gp5_p1_oe;
  printf wr_o "      P2_OE &= ~(0x%x);  \/\/p2"."\n",$gp5_p2_oe;
  printf wr_o "      TK_CHEL = 0x%x;"."\n",$gp5_tkl;
  printf wr_o "      TK_CHEH = 0x%x;"."\n",$gp5_tkm;
  printf wr_o "      LP_TKThreshold[LP_TK_NUM_5] = LP_TK5_ini;"."\n";     
  printf wr_o "      break;"."\n";  
  printf wr_o "#endif"."\n";    
  printf wr_o "    }"."\n";
  printf wr_o "    WDT_OP=0x5a;   //clr wdt"."\n";
  printf wr_o "    TK_IF = 0;"."\n";
  printf wr_o "    if((TK_C0&0x01)==0x00){"."\n";
  printf wr_o "      if(TK_IF==0x00) {"."\n";
  printf wr_o "        P2_OE &= 0xfe;"."\n"; 
  printf wr_o "        TK_C0 |= 0x01;"."\n";
  printf wr_o "        TK_INT_EN;"."\n";
  printf wr_o "        IDLE_MD;"."\n";
  printf wr_o "        ov_cnt  =0;"."\n";
  printf wr_o "        while(TK_IF==0) {"."\n";
  printf wr_o "          ov_cnt = ov_cnt + 1;"."\n";
  printf wr_o "          CLR_WDT;"."\n";
  printf wr_o "          if(ov_cnt>0xff00) {"."\n";     
  printf wr_o "            TK_C0 &= 0x7f;"."\n";
  printf wr_o "            TK_C0 |= 0x80;"."\n";
  printf wr_o "            break;"."\n";
  printf wr_o "          }"."\n";
  printf wr_o "        }"."\n";
  printf wr_o "        P2_OE |= 0x01;"."\n";
  printf wr_o "        P2_0 = 0;"."\n";
  printf wr_o "      }"."\n";
  printf wr_o "    }"."\n";   
  printf wr_o "  }"."\n";
  printf wr_o "}"."\n";
}
sub Data_print {
  printf wr_o "void LP_tk_data_store(){"."\n";
  printf wr_o "if(TK_IF){"."\n";
  printf wr_o "  P2_OE |= 0x01;"."\n";
  printf wr_o "  P2_0 = 0;"."\n";
  printf wr_o "  if((TK_C0 & 0x0C) == 0) {"."\n";
  printf wr_o "    SFRDATA[LP_SensorCounted] = TK_CNTH;"."\n";
  printf wr_o "    SFRDATA[LP_SensorCounted] = SFRDATA[LP_SensorCounted]<<8;"."\n";
  printf wr_o "    SFRDATA[LP_SensorCounted] = SFRDATA[LP_SensorCounted] + TK_CNTL;"."\n";
  printf wr_o "    switch (LP_SensorCounted){"."\n";
  printf wr_o "#ifdef LP_TK_NUM_0"."\n";
  printf wr_o "      case LP_TK_NUM_0:"."\n";
  printf wr_o "        P0_OE |=0x%x;  \/\/p0"."\n",$gp0_p0_oe; 
  printf wr_o "        P1_OE |=0x%x;  \/\/p1"."\n",$gp0_p1_oe;
  printf wr_o "        P2_OE |=0x%x;  \/\/p2"."\n",$gp0_p2_oe;
  printf wr_o "        break;"."\n";
  printf wr_o "#endif"."\n";
  printf wr_o "#ifdef LP_TK_NUM_1"."\n";
  printf wr_o "      case LP_TK_NUM_1:"."\n";
  printf wr_o "        P0_OE |=0x%x;  \/\/p0"."\n",$gp1_p0_oe; 
  printf wr_o "        P1_OE |=0x%x;  \/\/p1"."\n",$gp1_p1_oe;
  printf wr_o "        P2_OE |=0x%x;  \/\/p2"."\n",$gp1_p2_oe;
  printf wr_o "        break;"."\n";
  printf wr_o "#endif"."\n";
  printf wr_o "#ifdef LP_TK_NUM_2"."\n";
  printf wr_o "      case LP_TK_NUM_2:"."\n";
  printf wr_o "        P0_OE |=0x%x;  \/\/p0"."\n",$gp2_p0_oe; 
  printf wr_o "        P1_OE |=0x%x;  \/\/p1"."\n",$gp2_p1_oe;
  printf wr_o "        P2_OE |=0x%x;  \/\/p2"."\n",$gp2_p2_oe;
  printf wr_o "        break;"."\n";
  printf wr_o "#endif"."\n";
  printf wr_o "#ifdef LP_TK_NUM_3"."\n";
  printf wr_o "      case LP_TK_NUM_3:"."\n";
  printf wr_o "        P0_OE |=0x%x;  \/\/p0"."\n",$gp3_p0_oe; 
  printf wr_o "        P1_OE |=0x%x;  \/\/p1"."\n",$gp3_p1_oe;
  printf wr_o "        P2_OE |=0x%x;  \/\/p2"."\n",$gp3_p2_oe;
  printf wr_o "        break;"."\n";
  printf wr_o "#endif"."\n";
  printf wr_o "#ifdef LP_TK_NUM_4"."\n";
  printf wr_o "      case LP_TK_NUM_4:"."\n";
  printf wr_o "        P0_OE |=0x%x;  \/\/p0"."\n",$gp4_p0_oe; 
  printf wr_o "        P1_OE |=0x%x;  \/\/p1"."\n",$gp4_p1_oe;
  printf wr_o "        P2_OE |=0x%x;  \/\/p2"."\n",$gp4_p2_oe;
  printf wr_o "        break;"."\n";
  printf wr_o "#endif"."\n";
  printf wr_o "#ifdef LP_TK_NUM_5"."\n";
  printf wr_o "      case LP_TK_NUM_5:"."\n";
  printf wr_o "        P0_OE |=0x%x;  \/\/p0"."\n",$gp5_p0_oe; 
  printf wr_o "        P1_OE |=0x%x;  \/\/p1"."\n",$gp5_p1_oe;
  printf wr_o "        P2_OE |=0x%x;  \/\/p2"."\n",$gp5_p2_oe;
  printf wr_o "        break;"."\n";
  printf wr_o "#endif"."\n";
  printf wr_o "      default:"."\n";
  printf wr_o "        TK_CHEH = 0X00;"."\n";
  printf wr_o "        TK_CHEL = 0X00;"."\n";       
  printf wr_o "        break;"."\n";
  printf wr_o "      }"."\n";
  printf wr_o "      LP_SensorCounted \+\+;"."\n";
  printf wr_o "    }"."\n";
  printf wr_o "    else{"."\n";
  printf wr_o "      TK_C0 &= 0x7f;"."\n";
  printf wr_o "      TK_C0 |= 0x80;"."\n";
  printf wr_o "    }"."\n";
  printf wr_o "    TK_IF = 0;"."\n";
  printf wr_o "    TK_CHEH = 0X00;"."\n";
  printf wr_o "    TK_CHEL = 0X00;"."\n";
  printf wr_o "  }"."\n";
  printf wr_o "}"."\n";
}

sub Head_print {
  if($gp_all>0) {
    print wr_o "#define LP_TK_NUM_0  0"."\n";
  }
  if($gp_all>1) {
    print wr_o "#define LP_TK_NUM_1  1"."\n";
  }
  if($gp_all>2) {
    print wr_o "#define LP_TK_NUM_2  2"."\n";
  }
  if($gp_all>3) {
    print wr_o "#define LP_TK_NUM_3  3"."\n";
  }
  if($gp_all>4) {
    print wr_o "#define LP_TK_NUM_4  4"."\n";
  }
  if($gp_all>5) {
    print wr_o "#define LP_TK_NUM_5  5"."\n";
  }
  if($gp_all>6) {
    print wr_o "#define LP_TK_NUM_6  6"."\n";
  }
  if($gp_all>7) {
    print wr_o "#define LP_TK_NUM_7  7"."\n";
  }
  print wr_o "#include \"LP_lib_tk.h\""."\n";
  print wr_o "idata uchar  LP_SensorCounted;"."\n";
  print wr_o "idata uchar  LP_ScanTimes;"."\n";
  print wr_o "idata  uchar fast_track[LP_AllSensorNums];"."\n";
  print wr_o "idata  uint  LP_BaseLine[LP_AllSensorNums];"."\n";
  print wr_o "idata  uchar LP_TKThreshold[LP_AllSensorNums];"."\n";
  print wr_o "extern idata uint  SFRDATA[];"."\n";
}
sub data_cap_gp0{
  if(@ar_1[2]==0) {
    if(@ar_2[1] eq "P00") {
      $gp0_p0_oe =  $gp0_p0_oe +1;
      $gp0_tkl   =  $gp0_tkl +128; #tk8
    }
    if(@ar_2[1] eq "P01") {
      $gp0_p0_oe =  $gp0_p0_oe +2;
      $gp0_tkl   =  $gp0_tkl +64; #tk7
    }
    if(@ar_2[1] eq "P02") {
      $gp0_p0_oe =  $gp0_p0_oe +4;
      $gp0_tkl   =  $gp0_tkl +32; #tk6
    }
    if(@ar_2[1] eq "P03") {
      $gp0_p0_oe =  $gp0_p0_oe +8;
      $gp0_tkl   =  $gp0_tkl +16; #tk5
    }
    if(@ar_2[1] eq "P04") {
      $gp0_p0_oe =  $gp0_p0_oe +16;
    }
    if(@ar_2[1] eq "P05") {
      $gp0_p0_oe =  $gp0_p0_oe +32;
      $gp0_tkl   =  $gp0_tkl +8; #tk4
    }
    if(@ar_2[1] eq "P06") {
      $gp0_p0_oe =  $gp0_p0_oe +64;
      $gp0_tkl   =  $gp0_tkl +4; #tk3
    }
    if(@ar_2[1] eq "P07") {
      $gp0_p0_oe =  $gp0_p0_oe +128;
      $gp0_tkl   =  $gp0_tkl +2; #tk2
    }
    if(@ar_2[1] eq "P10") {
      $gp0_p1_oe =  $gp0_p1_oe +1;
      $gp0_tkl   =  $gp0_tkl +1; #tk1
    }
    if(@ar_2[1] eq "P11") {
      $gp0_p1_oe =  $gp0_p1_oe +2;
      $gp0_tkm   =  $gp0_tkm +128;#tk16
    }
    if(@ar_2[1] eq "P12") {
      $gp0_p1_oe =  $gp0_p1_oe +4;
      $gp0_tkm   =  $gp0_tkm +64;#tk15
    }
    if(@ar_2[1] eq "P13") {
      $gp0_p1_oe =  $gp0_p1_oe +8;
      $gp0_tkm   =  $gp0_tkm +32;#tk14
    }
    if(@ar_2[1] eq "P14") {
      $gp0_p1_oe =  $gp0_p1_oe +16;
      $gp0_tkm   =  $gp0_tkm +16;#tk13
    }
    if(@ar_2[1] eq "P15") {
      $gp0_p1_oe =  $gp0_p1_oe +32;
      $gp0_tkm   =  $gp0_tkm +8; #tk12
    }
    if(@ar_2[1] eq "P16") {
      $gp0_p1_oe =  $gp0_p1_oe +64;
      $gp0_tkm   =  $gp0_tkm +4; #tk11
    }
    if(@ar_2[1] eq "P17") {
      $gp0_p1_oe =  $gp0_p1_oe +128;
      $gp0_tkm   =  $gp0_tkm +2; #tk10
    }
    if(@ar_2[1] eq "P20") {
      $gp0_p2_oe =  $gp0_p2_oe +1;
    }
    if(@ar_2[1] eq "P21") {
      $gp0_p2_oe =  $gp0_p2_oe +2;
      $gp0_tkm   =  $gp0_tkm +1; #tk9
    }
  }
}

sub data_cap_gp1{
  if(@ar_1[2]==1) {
    if(@ar_2[1] eq "P00") {
      $gp1_p0_oe =  $gp1_p0_oe +1;
      $gp1_tkl   =  $gp1_tkl +128; #tk8
    }
    if(@ar_2[1] eq "P01") {
      $gp1_p0_oe =  $gp1_p0_oe +2;
      $gp1_tkl   =  $gp1_tkl +64; #tk7
    }
    if(@ar_2[1] eq "P02") {
      $gp1_p0_oe =  $gp1_p0_oe +4;
      $gp1_tkl   =  $gp1_tkl +32; #tk6
    }
    if(@ar_2[1] eq "P03") {
      $gp1_p0_oe =  $gp1_p0_oe +8;
      $gp1_tkl   =  $gp1_tkl +16; #tk5
    }
    if(@ar_2[1] eq "P04") {
      $gp1_p0_oe =  $gp1_p0_oe +16;
    }
    if(@ar_2[1] eq "P05") {
      $gp1_p0_oe =  $gp1_p0_oe +32;
      $gp1_tkl   =  $gp1_tkl +8; #tk4
    }
    if(@ar_2[1] eq "P06") {
      $gp1_p0_oe =  $gp1_p0_oe +64;
      $gp1_tkl   =  $gp1_tkl +4; #tk3
    }
    if(@ar_2[1] eq "P07") {
      $gp1_p0_oe =  $gp1_p0_oe +128;
      $gp1_tkl   =  $gp1_tkl +2; #tk2
    }
    if(@ar_2[1] eq "P10") {
      $gp1_p1_oe =  $gp1_p1_oe +1;
      $gp1_tkl   =  $gp1_tkl +1; #tk1
    }
    if(@ar_2[1] eq "P11") {
      $gp1_p1_oe =  $gp1_p1_oe +2;
      $gp1_tkm   =  $gp1_tkm +128;#tk16
    }
    if(@ar_2[1] eq "P12") {
      $gp1_p1_oe =  $gp1_p1_oe +4;
      $gp1_tkm   =  $gp1_tkm +64;#tk15
    }
    if(@ar_2[1] eq "P13") {
      $gp1_p1_oe =  $gp1_p1_oe +8;
      $gp1_tkm   =  $gp1_tkm +32;#tk14
    }
    if(@ar_2[1] eq "P14") {
      $gp1_p1_oe =  $gp1_p1_oe +16;
      $gp1_tkm   =  $gp1_tkm +16;#tk13
    }
    if(@ar_2[1] eq "P15") {
      $gp1_p1_oe =  $gp1_p1_oe +32;
      $gp1_tkm   =  $gp1_tkm +8; #tk12
    }
    if(@ar_2[1] eq "P16") {
      $gp1_p1_oe =  $gp1_p1_oe +64;
      $gp1_tkm   =  $gp1_tkm +4; #tk11
    }
    if(@ar_2[1] eq "P17") {
      $gp1_p1_oe =  $gp1_p1_oe +128;
      $gp1_tkm   =  $gp1_tkm +2; #tk10
    }
    if(@ar_2[1] eq "P20") {
      $gp1_p2_oe =  $gp1_p2_oe +1;
    }
    if(@ar_2[1] eq "P21") {
      $gp1_p2_oe =  $gp1_p2_oe +2;
      $gp1_tkm   =  $gp1_tkm +1; #tk9
    }
  }
}

sub data_cap_gp2{
  if(@ar_1[2]==2) {
    if(@ar_2[1] eq "P00") {
      $gp2_p0_oe =  $gp2_p0_oe +1;
      $gp2_tkl   =  $gp2_tkl +128; #tk8
    }
    if(@ar_2[1] eq "P01") {
      $gp2_p0_oe =  $gp2_p0_oe +2;
      $gp2_tkl   =  $gp2_tkl +64; #tk7
    }
    if(@ar_2[1] eq "P02") {
      $gp2_p0_oe =  $gp2_p0_oe +4;
      $gp2_tkl   =  $gp2_tkl +32; #tk6
    }
    if(@ar_2[1] eq "P03") {
      $gp2_p0_oe =  $gp2_p0_oe +8;
      $gp2_tkl   =  $gp2_tkl +16; #tk5
    }
    if(@ar_2[1] eq "P04") {
      $gp2_p0_oe =  $gp2_p0_oe +16;
    }
    if(@ar_2[1] eq "P05") {
      $gp2_p0_oe =  $gp2_p0_oe +32;
      $gp2_tkl   =  $gp2_tkl +8; #tk4
    }
    if(@ar_2[1] eq "P06") {
      $gp2_p0_oe =  $gp2_p0_oe +64;
      $gp2_tkl   =  $gp2_tkl +4; #tk3
    }
    if(@ar_2[1] eq "P07") {
      $gp2_p0_oe =  $gp2_p0_oe +128;
      $gp2_tkl   =  $gp2_tkl +2; #tk2
    }
    if(@ar_2[1] eq "P10") {
      $gp2_p1_oe =  $gp2_p1_oe +1;
      $gp2_tkl   =  $gp2_tkl +1; #tk1
    }
    if(@ar_2[1] eq "P11") {
      $gp2_p1_oe =  $gp2_p1_oe +2;
      $gp2_tkm   =  $gp2_tkm +128;#tk16
    }
    if(@ar_2[1] eq "P12") {
      $gp2_p1_oe =  $gp2_p1_oe +4;
      $gp2_tkm   =  $gp2_tkm +64;#tk15
    }
    if(@ar_2[1] eq "P13") {
      $gp2_p1_oe =  $gp2_p1_oe +8;
      $gp2_tkm   =  $gp2_tkm +32;#tk14
    }
    if(@ar_2[1] eq "P14") {
      $gp2_p1_oe =  $gp2_p1_oe +16;
      $gp2_tkm   =  $gp2_tkm +16;#tk13
    }
    if(@ar_2[1] eq "P15") {
      $gp2_p1_oe =  $gp2_p1_oe +32;
      $gp2_tkm   =  $gp2_tkm +8; #tk12
    }
    if(@ar_2[1] eq "P16") {
      $gp2_p1_oe =  $gp2_p1_oe +64;
      $gp2_tkm   =  $gp2_tkm +4; #tk11
    }
    if(@ar_2[1] eq "P17") {
      $gp2_p1_oe =  $gp2_p1_oe +128;
      $gp2_tkm   =  $gp2_tkm +2; #tk10
    }
    if(@ar_2[1] eq "P20") {
      $gp2_p2_oe =  $gp2_p2_oe +1;
    }
    if(@ar_2[1] eq "P21") {
      $gp2_p2_oe =  $gp2_p2_oe +2;
      $gp2_tkm   =  $gp2_tkm +1; #tk9
    }
  }
}

sub data_cap_gp3{
  if(@ar_1[2]==3) {
    if(@ar_2[1] eq "P00") {
      $gp3_p0_oe =  $gp3_p0_oe +1;
      $gp3_tkl   =  $gp3_tkl +128; #tk8
    }
    if(@ar_2[1] eq "P01") {
      $gp3_p0_oe =  $gp3_p0_oe +2;
      $gp3_tkl   =  $gp3_tkl +64; #tk7
    }
    if(@ar_2[1] eq "P02") {
      $gp3_p0_oe =  $gp3_p0_oe +4;
      $gp3_tkl   =  $gp3_tkl +32; #tk6
    }
    if(@ar_2[1] eq "P03") {
      $gp3_p0_oe =  $gp3_p0_oe +8;
      $gp3_tkl   =  $gp3_tkl +16; #tk5
    }
    if(@ar_2[1] eq "P04") {
      $gp3_p0_oe =  $gp3_p0_oe +16;
    }
    if(@ar_2[1] eq "P05") {
      $gp3_p0_oe =  $gp3_p0_oe +32;
      $gp3_tkl   =  $gp3_tkl +8; #tk4
    }
    if(@ar_2[1] eq "P06") {
      $gp3_p0_oe =  $gp3_p0_oe +64;
      $gp3_tkl   =  $gp3_tkl +4; #tk3
    }
    if(@ar_2[1] eq "P07") {
      $gp3_p0_oe =  $gp3_p0_oe +128;
      $gp3_tkl   =  $gp3_tkl +2; #tk2
    }
    if(@ar_2[1] eq "P10") {
      $gp3_p1_oe =  $gp3_p1_oe +1;
      $gp3_tkl   =  $gp3_tkl +1; #tk1
    }
    if(@ar_2[1] eq "P11") {
      $gp3_p1_oe =  $gp3_p1_oe +2;
      $gp3_tkm   =  $gp3_tkm +128;#tk16
    }
    if(@ar_2[1] eq "P12") {
      $gp3_p1_oe =  $gp3_p1_oe +4;
      $gp3_tkm   =  $gp3_tkm +64;#tk15
    }
    if(@ar_2[1] eq "P13") {
      $gp3_p1_oe =  $gp3_p1_oe +8;
      $gp3_tkm   =  $gp3_tkm +32;#tk14
    }
    if(@ar_2[1] eq "P14") {
      $gp3_p1_oe =  $gp3_p1_oe +16;
      $gp3_tkm   =  $gp3_tkm +16;#tk13
    }
    if(@ar_2[1] eq "P15") {
      $gp3_p1_oe =  $gp3_p1_oe +32;
      $gp3_tkm   =  $gp3_tkm +8; #tk12
    }
    if(@ar_2[1] eq "P16") {
      $gp3_p1_oe =  $gp3_p1_oe +64;
      $gp3_tkm   =  $gp3_tkm +4; #tk11
    }
    if(@ar_2[1] eq "P17") {
      $gp3_p1_oe =  $gp3_p1_oe +128;
      $gp3_tkm   =  $gp3_tkm +2; #tk10
    }
    if(@ar_2[1] eq "P20") {
      $gp3_p2_oe =  $gp3_p2_oe +1;
    }
    if(@ar_2[1] eq "P21") {
      $gp3_p2_oe =  $gp3_p2_oe +2;
      $gp3_tkm   =  $gp3_tkm +1; #tk9
    }
  }
}

sub data_cap_gp4{
  if(@ar_1[2]==4) {
    if(@ar_2[1] eq "P00") {
      $gp4_p0_oe =  $gp4_p0_oe +1;
      $gp4_tkl   =  $gp4_tkl +128; #tk8
    }
    if(@ar_2[1] eq "P01") {
      $gp4_p0_oe =  $gp4_p0_oe +2;
      $gp4_tkl   =  $gp4_tkl +64; #tk7
    }
    if(@ar_2[1] eq "P02") {
      $gp4_p0_oe =  $gp4_p0_oe +4;
      $gp4_tkl   =  $gp4_tkl +32; #tk6
    }
    if(@ar_2[1] eq "P03") {
      $gp4_p0_oe =  $gp4_p0_oe +8;
      $gp4_tkl   =  $gp4_tkl +16; #tk5
    }
    if(@ar_2[1] eq "P04") {
      $gp4_p0_oe =  $gp4_p0_oe +16;
    }
    if(@ar_2[1] eq "P05") {
      $gp4_p0_oe =  $gp4_p0_oe +32;
      $gp4_tkl   =  $gp4_tkl +8; #tk4
    }
    if(@ar_2[1] eq "P06") {
      $gp4_p0_oe =  $gp4_p0_oe +64;
      $gp4_tkl   =  $gp4_tkl +4; #tk3
    }
    if(@ar_2[1] eq "P07") {
      $gp4_p0_oe =  $gp4_p0_oe +128;
      $gp4_tkl   =  $gp4_tkl +2; #tk2
    }
    if(@ar_2[1] eq "P10") {
      $gp4_p1_oe =  $gp4_p1_oe +1;
      $gp4_tkl   =  $gp4_tkl +1; #tk1
    }
    if(@ar_2[1] eq "P11") {
      $gp4_p1_oe =  $gp4_p1_oe +2;
      $gp4_tkm   =  $gp4_tkm +128;#tk16
    }
    if(@ar_2[1] eq "P12") {
      $gp4_p1_oe =  $gp4_p1_oe +4;
      $gp4_tkm   =  $gp4_tkm +64;#tk15
    }
    if(@ar_2[1] eq "P13") {
      $gp4_p1_oe =  $gp4_p1_oe +8;
      $gp4_tkm   =  $gp4_tkm +32;#tk14
    }
    if(@ar_2[1] eq "P14") {
      $gp4_p1_oe =  $gp4_p1_oe +16;
      $gp4_tkm   =  $gp4_tkm +16;#tk13
    }
    if(@ar_2[1] eq "P15") {
      $gp4_p1_oe =  $gp4_p1_oe +32;
      $gp4_tkm   =  $gp4_tkm +8; #tk12
    }
    if(@ar_2[1] eq "P16") {
      $gp4_p1_oe =  $gp4_p1_oe +64;
      $gp4_tkm   =  $gp4_tkm +4; #tk11
    }
    if(@ar_2[1] eq "P17") {
      $gp4_p1_oe =  $gp4_p1_oe +128;
      $gp4_tkm   =  $gp4_tkm +2; #tk10
    }
    if(@ar_2[1] eq "P20") {
      $gp4_p2_oe =  $gp4_p2_oe +1;
    }
    if(@ar_2[1] eq "P21") {
      $gp4_p2_oe =  $gp4_p2_oe +2;
      $gp4_tkm   =  $gp4_tkm +1; #tk9
    }
  }
}

sub data_cap_gp5{
  if(@ar_1[2]==5) {
    if(@ar_2[1] eq "P00") {
      $gp5_p0_oe =  $gp5_p0_oe +1;
      $gp5_tkl   =  $gp5_tkl +128; #tk8
    }
    if(@ar_2[1] eq "P01") {
      $gp5_p0_oe =  $gp5_p0_oe +2;
      $gp5_tkl   =  $gp5_tkl +64; #tk7
    }
    if(@ar_2[1] eq "P02") {
      $gp5_p0_oe =  $gp5_p0_oe +4;
      $gp5_tkl   =  $gp5_tkl +32; #tk6
    }
    if(@ar_2[1] eq "P03") {
      $gp5_p0_oe =  $gp5_p0_oe +8;
      $gp5_tkl   =  $gp5_tkl +16; #tk5
    }
    if(@ar_2[1] eq "P04") {
      $gp5_p0_oe =  $gp5_p0_oe +16;
    }
    if(@ar_2[1] eq "P05") {
      $gp5_p0_oe =  $gp5_p0_oe +32;
      $gp5_tkl   =  $gp5_tkl +8; #tk4
    }
    if(@ar_2[1] eq "P06") {
      $gp5_p0_oe =  $gp5_p0_oe +64;
      $gp5_tkl   =  $gp5_tkl +4; #tk3
    }
    if(@ar_2[1] eq "P07") {
      $gp5_p0_oe =  $gp5_p0_oe +128;
      $gp5_tkl   =  $gp5_tkl +2; #tk2
    }
    if(@ar_2[1] eq "P10") {
      $gp5_p1_oe =  $gp5_p1_oe +1;
      $gp5_tkl   =  $gp5_tkl +1; #tk1
    }
    if(@ar_2[1] eq "P11") {
      $gp5_p1_oe =  $gp5_p1_oe +2;
      $gp5_tkm   =  $gp5_tkm +128;#tk16
    }
    if(@ar_2[1] eq "P12") {
      $gp5_p1_oe =  $gp5_p1_oe +4;
      $gp5_tkm   =  $gp5_tkm +64;#tk15
    }
    if(@ar_2[1] eq "P13") {
      $gp5_p1_oe =  $gp5_p1_oe +8;
      $gp5_tkm   =  $gp5_tkm +32;#tk14
    }
    if(@ar_2[1] eq "P14") {
      $gp5_p1_oe =  $gp5_p1_oe +16;
      $gp5_tkm   =  $gp5_tkm +16;#tk13
    }
    if(@ar_2[1] eq "P15") {
      $gp5_p1_oe =  $gp5_p1_oe +32;
      $gp5_tkm   =  $gp5_tkm +8; #tk12
    }
    if(@ar_2[1] eq "P16") {
      $gp5_p1_oe =  $gp5_p1_oe +64;
      $gp5_tkm   =  $gp5_tkm +4; #tk11
    }
    if(@ar_2[1] eq "P17") {
      $gp5_p1_oe =  $gp5_p1_oe +128;
      $gp5_tkm   =  $gp5_tkm +2; #tk10
    }
    if(@ar_2[1] eq "P20") {
      $gp5_p2_oe =  $gp5_p2_oe +1;
    }
    if(@ar_2[1] eq "P21") {
      $gp5_p2_oe =  $gp5_p2_oe +2;
      $gp5_tkm   =  $gp5_tkm +1; #tk9
    }
  }
}
