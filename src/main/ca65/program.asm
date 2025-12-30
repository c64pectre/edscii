;    EDSCII: Editor for the Commodore.
;    Copyright (C) 2025  C64PECTRE
;
;    This program is free software: you can redistribute it and/or modify
;    it under the terms of the GNU General Public License as published by
;    the Free Software Foundation, either version 3 of the License, or
;    (at your option) any later version.
;
;    This program is distributed in the hope that it will be useful,
;    but WITHOUT ANY WARRANTY; without even the implied warranty of
;    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
;    GNU General Public License for more details.
;
;    You should have received a copy of the GNU General Public License
;    along with this program.  If not, see https://www.gnu.org/licenses/.
;
;    Contact: https://github.com/c64pectre/edscii/ create an issue

.include "opcodes.inc"
.include "cpu-6510.inc"
.include "c64/basic-internal.inc"
.include "c64/cia-1.inc"
.include "c64/cia-2.inc"
.include "c64/colors.inc"
.include "c64/kernal-r3.inc"
.include "c64/kernal-r3-internal.inc"
.include "c64/memory-map.inc"
.include "c64/petscii.inc"
.include "c64/registers.inc"
.include "c64/vic.inc"
.include "c64/cpu.inc"
.include "structured-programming.inc"

.include "program.inc"

.include "features.inc"

;;;   Available zero page locations:
;;;   FROM- TO  SIZE  LABEL       USAGE
;;;   $02 - $09    8  ZP_1_FIRST  REGISTERS_BASE AX - DX
;;;   $0B - $12    8  ZP_2_FIRST
;;;   $14 - $2A   23  ZP_3_FIRST  FS FS_BOTTOM..FS_TOP
;;;   $3F - $48   10  ZP_4_FIRST
;;;   $4B - $72   40  ZP_5_FIRST  RS RS_BOTTOM RS_TOP
;;;   $8B - $8F    5  ZP_6_FIRST  RSP FSP FP MPX/MPL/MPH
;;;   $92          1  ZP_7_FIRST
;;;   $96 - $97    2  ZP_8_FIRST  
;;;   $9B - $9C    2  ZP_9_FIRST
;;;   $9E - $9F    2  ZP_A_FIRST  
;;;   $A6 - $AB    6  ZP_B_FIRST
;;;   $B0 - $B6    7  ZP_C_FIRST
;;;   $BD - $C0    4  ZP_D_FIRST  
;;;   $F7 - $FF    9  ZP_E_FIRST
;;;   Total     127

.exportzp P19 := ZEROPAGE_BASE + $19

.exportzp T22 := ZEROPAGE_BASE + $22    ; [T22+T23],y
.exportzp T23 := ZEROPAGE_BASE + $23

.exportzp T26 := ZEROPAGE_BASE + $26    ; [T26+T27],y
.exportzp T27 := ZEROPAGE_BASE + $27

.exportzp P35 := ZEROPAGE_BASE + $35
.exportzp P36 := ZEROPAGE_BASE + $36
.exportzp P38 := ZEROPAGE_BASE + $38
.exportzp P39 := ZEROPAGE_BASE + $39

.exportzp T4E := ZEROPAGE_BASE + $4E    ; [T4E+T4F],y
.exportzp T4F := ZEROPAGE_BASE + $4F

.exportzp T50 := ZEROPAGE_BASE + $50
.exportzp T52 := ZEROPAGE_BASE + $52
.exportzp T53 := ZEROPAGE_BASE + $53

.exportzp T57 := ZEROPAGE_BASE + $57    ; [T57+T58],y
.exportzp T58 := ZEROPAGE_BASE + $58

.exportzp T59 := ZEROPAGE_BASE + $59
.exportzp T5A := ZEROPAGE_BASE + $5A
.exportzp T5B := ZEROPAGE_BASE + $5B    ; CURSOR_X_SCREEN 0..35

.exportzp T5C := ZEROPAGE_BASE + $5C    ; [T5C+T5D],y
.exportzp T5D := ZEROPAGE_BASE + $5D

.exportzp T5E := ZEROPAGE_BASE + $5E    ; [T5E+T5F],y
.exportzp T5F := ZEROPAGE_BASE + $5F

.export Z92 := $92

.exportzp TFB := ZEROPAGE_BASE + $FB    ; [TFB+TFC],y
.exportzp TFC := ZEROPAGE_BASE + $FC

.exportzp PFD := ZEROPAGE_BASE + $FD    ; [PFD+PFE],y
.exportzp PFE := ZEROPAGE_BASE + $FE

.exportzp Z96 := $96
.exportzp Z97 := $97

.exportzp Z9B := $9B
.exportzp Z9C := $9C                    ; X = V37D8

.exportzp Z9E := $9E
.exportzp Z9F := $9F

.exportzp ZA6 := $A6                    ; free
.exportzp ZA7 := $A7                    ; free

.exportzp ZA8 := $A8
.exportzp ZA9 := $A9

.exportzp ZAA := $AA
.exportzp ZAB := $AB

.exportzp ZB0 := $B0                    ; L32D6
.exportzp ZB1 := $B1                    ; L32D7
.exportzp ZB2 := $B2                    ; L32E8
.exportzp ZB3 := $B3                    ; Y
.exportzp ZB4 := $B4                    ; free
.exportzp ZB5 := $B5                    ; free
.exportzp ZB6 := $B6                    ; free

.segment "CODE"
.include "program.code.a65"

.segment "RODATA"
.include "program.rodata.a65"

.segment "DATA"
.include "program.data.a65"

.segment "BSS"
.include "program.bss.a65"

.export main
