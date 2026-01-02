#ifndef SYS_H
#define SYS_H

// System clock frequency
#define SYS_CLK	16000000

#define GET_VADDR(addr, type) (*((volatile type*)(addr)))

#endif
