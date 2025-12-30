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

; notes:
;   memory layout:
;     $1800-$367F CODE
;     $3680-$38FF DATA
;     $3900-$73FF EDIT BUFFERS 1
;     $7400-$74ff OUR TEXT SCREEN
;     $7500-$7FFF ?
;     $8000-$BFFF EDIT BUFFERS 2
;     $C000-$CFFF ?
;     $D000-$DFFF IO
;     $E000-$FFFF KERNAL ROM

; PROGRAM is CODE + DATA
PROGRAM_FIRST_PAGE = $09 ; $18
PROGRAM_LAST_PAGE  = $29 ; $38

EDIT_BUFFERS_1_FIRST_PAGE = $2A ; $39
EDIT_BUFFERS_1_LAST_PAGE  = $73
EDIT_BUFFERS_2_FIRST_PAGE = $80
EDIT_BUFFERS_2_LAST_PAGE  = $CF                             ; Was $BF

OUR_TEXT_SCREEN_FIRST_PAGE = $74
OUR_TEXT_SCREEN_LAST_PAGE  = $77
OUR_TEXT_SCREEN_PAGE_COUNT = 4

SCREEN_PAGE_COUNT = 4

OUR_CHARSET_FIRST_PAGE  = $78
OUR_CHARSET_LAST_PAGE   = $7F

CHARSET_PAGE_COUNT   = $08
CHARSET_0_FIRST_PAGE = $D0
CHARSET_0_LAST_PAGE  = $D7
CHARSET_1_FIRST_PAGE = $D8
CHARSET_1_LAST_PAGE  = $DF

MARGIN_LEFT = 4
MARGIN_RIGHT = 4
MARGIN_TOP = 6
MARGIN_BOTTOM = 6

BUMP_LEFT   = 5                                             ; $05 = 5
BUMP_RIGHT  = 35                                            ; $23 = 35
BUMP_TOP    = 7                                             ; $07 = 7
BUMP_BOTTOM = 17                                            ; $11 = 17

PAGE_LINE_COUNT = 20                                        ; $14

BUFFER_NAME_TABLE_ENTRY_SIZE = 8;
BUFFER_NAME_MAX_LENGTH = BUFFER_NAME_TABLE_ENTRY_SIZE - 1
BUFFER_NAME_TABLE_ENTRY_COUNT = 10;

BUFFER_INDEX_PASTE = 1

OUR_CHARSET_PATCH_CHAR_COUNT = 6
CHAR_BYTE_COUNT = 8

COMMAND_COUNT = 8 + ::FEATURE_PRINT
COMMAND_NAME_LENGTH = 7

MAX_LINE_LENGTH = 240                                       ; $F0

CURSOR_BLINK_DELAY = 20                                     ; $14

COLOR_RAM_BASE := SCREEN_COLOR_RAM_BASE

OUR_VIC_BANK_BASE := $4000

OUR_VIC_BANK_SET = %10

; Video Matrix (1KB block): our text screen character codes
; $7400 = %0111_0100_0000_0000
; CIA_2_PRA.1-0 := %xxxxxx10 Bank 1 $4000-$7FFF = %0100_0000_0000_0000 (note bank is bits reversed)
; Our VM in VIC bank is $3400 = %0011_0100_0000_0000
; VM.13-10 = 1101
; VIC_MP.7-4 := VM.13-10 := 1101 => VM := 1101_xxxx = $Dx
OUR_VIDEO_MATRIX_BASE := OUR_TEXT_SCREEN_FIRST_PAGE << 8

; Character Base (2KB block): our character bitmaps
; Our CB = $7800
; Our CB in VIC bank = $3800 = %0011_1000_0000_0000
; CB.13-11 = 111
; VIC_MP.3-1 := CB.13-11 (bit 0 is unused 0)
; CB := xxxx1110 = $xE
OUR_CHARACTER_BASE := OUR_CHARSET_FIRST_PAGE << 8

;;; summary: Our Video Memory
OUR_VM = $DE

; V17FC := $17FC                                              ; SHELL work drive. Replaced by ZPKERNAL_FA (last used serial device)

; DISK_CMD_FA File Address we take from ZPKERNAL_FA
DISK_CMD_FH = $0F                       ; Disk command: File Handle
DISK_CMD_SA = $0F                       ; Disk command: Secondary Address (channel)

; SERIAL_DATA_FA take from ZPKERNAL_FA
SERIAL_DATA_FH = $01                    ; File Handle for disk/printer data
SERIAL_DATA_DOC_SA = $02                ; SA for loading and saving document
SERIAL_DATA_DIR_SA = $00                ; SA for loading directory
SERIAL_DATA_PRINT_SA = $07              ; SA for printing

EDIT_PANEL_FIRST_LINE = 0  ; $00
EDIT_PANEL_LAST_LINE  = 23 ; $17
EDIT_PANEL_LAST_LINE_START_VM := OUR_VIDEO_MATRIX_BASE + EDIT_PANEL_LAST_LINE * VIC_CHAR_COLUMNS ; $7798

EDIT_PANEL_BEFORE_LAST_LINE = EDIT_PANEL_LAST_LINE - 1
EDIT_PANEL_BEFORE_LAST_LINE_START_VM := OUR_VIDEO_MATRIX_BASE + EDIT_PANEL_BEFORE_LAST_LINE * VIC_CHAR_COLUMNS ; $7770

COMMAND_PANEL_FIRST_LINE = 24
COMMAND_PANEL_LAST_LINE = 24
; Ptr to start command line in Video Memory $77C0
COMMAND_PANEL_FIRST_LINE_START_VM := OUR_VIDEO_MATRIX_BASE + COMMAND_PANEL_FIRST_LINE * VIC_CHAR_COLUMNS
; Ptr to start command line in Color Ram $DBC0
COMMAND_PANEL_FIRST_LINE_START_CR := COLOR_RAM_BASE        + COMMAND_PANEL_FIRST_LINE * VIC_CHAR_COLUMNS

TABLE_POWER_OF_10_LENGTH = 4

SIZEOF_BYTE = 1
SIZEOF_WORD = 2
SIZEOF_ADDR = 2

;;; summary: Number of digits handled by INT_TO_STRING / INT_TO_STRING_RESULT [0,9999]
INT_TO_STRING_DIGIT_COUNT = 4
; INT_TO_STRING_RESULT = L2623

MODE_EDIT   = $00
MODE_SELECT = $01

FALSE = 0
TRUE  = 1

CMD_COUNT = 21
