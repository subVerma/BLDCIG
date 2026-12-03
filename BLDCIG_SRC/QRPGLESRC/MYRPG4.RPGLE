      *%CSTD===========================================================*
      ** Application. : ADIAPP     Arcad Demo                          *
      ** Component. . : MYRPG4                        Type: RPGLE      *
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
      ** AUTHOR:    ATRIPATHI  09/14/2026 11:23  01.00.08              *
      ** MODIFS: ** ATRIPATHI  09/14/2026 11:23  01.00.08    00/       *
      *%ECSTD==========================================================*

**free
/copy qtxtsrc,mycopybook

dsply %char(EmpSalary);

EmpSalary = EmpSalary + 2000;

dsply %char(EmpSalary);

*inlr = *on;

