      *%CSTD===========================================================*
      ** Application. : ADIAPP     Arcad Demo                          *
      ** Component. . : MYRPG2                        Type: RPGLE      *
      **===============================================================*
      ** Sub-system . :                                                *
      ** Function . . :                                                *
      ** Sub-function :                                                *
      **%S=============================================================*
      ** Description of functions:                                     *
      **                                                               *
      **                                                               *
      **                                                               *
      **%E=============================================================*
      ** AUTHOR:    ATRIPATHI  09/14/2026 11:16  01.00.08              *
      ** MODIFS: ** ATRIPATHI  09/14/2026 11:16  01.00.08    00/       *
      *%ECSTD==========================================================*
**free
/copy qtxtsrc,mycopybook

dcl-s Bonus packed(9:2);

Bonus = EmpSalary * 0.10;

dsply EmpName;
dsply %char(Bonus);

*inlr = *on;




