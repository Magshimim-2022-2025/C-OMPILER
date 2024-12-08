
test1.o:     file format pe-i386


Disassembly of section .text:

00000000 <_MakeCalculation>:
   0:	55                   	push   ebp
   1:	89 e5                	mov    ebp,esp
   3:	8b 45 0c             	mov    eax,DWORD PTR [ebp+0xc]
   6:	01 45 08             	add    DWORD PTR [ebp+0x8],eax
   9:	83 6d 08 02          	sub    DWORD PTR [ebp+0x8],0x2
   d:	8b 55 08             	mov    edx,DWORD PTR [ebp+0x8]
  10:	89 d0                	mov    eax,edx
  12:	c1 e0 02             	shl    eax,0x2
  15:	01 d0                	add    eax,edx
  17:	89 45 08             	mov    DWORD PTR [ebp+0x8],eax
  1a:	8b 4d 0c             	mov    ecx,DWORD PTR [ebp+0xc]
  1d:	ba 67 66 66 66       	mov    edx,0x66666667
  22:	89 c8                	mov    eax,ecx
  24:	f7 ea                	imul   edx
  26:	d1 fa                	sar    edx,1
  28:	89 c8                	mov    eax,ecx
  2a:	c1 f8 1f             	sar    eax,0x1f
  2d:	29 c2                	sub    edx,eax
  2f:	89 d0                	mov    eax,edx
  31:	89 45 0c             	mov    DWORD PTR [ebp+0xc],eax
  34:	b8 02 00 00 00       	mov    eax,0x2
  39:	5d                   	pop    ebp
  3a:	c3                   	ret    

0000003b <_printString>:
  3b:	55                   	push   ebp
  3c:	89 e5                	mov    ebp,esp
  3e:	83 ec 10             	sub    esp,0x10
  41:	c7 45 fc 00 00 00 00 	mov    DWORD PTR [ebp-0x4],0x0
  48:	c7 45 f8 00 00 00 00 	mov    DWORD PTR [ebp-0x8],0x0
  4f:	eb 15                	jmp    66 <_printString+0x2b>
  51:	8b 55 f8             	mov    edx,DWORD PTR [ebp-0x8]
  54:	8b 45 08             	mov    eax,DWORD PTR [ebp+0x8]
  57:	01 d0                	add    eax,edx
  59:	0f b6 00             	movzx  eax,BYTE PTR [eax]
  5c:	0f be c0             	movsx  eax,al
  5f:	01 45 fc             	add    DWORD PTR [ebp-0x4],eax
  62:	83 45 f8 01          	add    DWORD PTR [ebp-0x8],0x1
  66:	83 7d f8 0c          	cmp    DWORD PTR [ebp-0x8],0xc
  6a:	7e e5                	jle    51 <_printString+0x16>
  6c:	8b 45 fc             	mov    eax,DWORD PTR [ebp-0x4]
  6f:	c9                   	leave  
  70:	c3                   	ret    

00000071 <_main>:
  71:	55                   	push   ebp
  72:	89 e5                	mov    ebp,esp
  74:	83 e4 f0             	and    esp,0xfffffff0
  77:	83 ec 20             	sub    esp,0x20
  7a:	e8 00 00 00 00       	call   7f <_main+0xe>
  7f:	c7 44 24 1c 0a 00 00 	mov    DWORD PTR [esp+0x1c],0xa
  86:	00 
  87:	c7 44 24 18 0f 00 00 	mov    DWORD PTR [esp+0x18],0xf
  8e:	00 
  8f:	c7 44 24 04 0f 00 00 	mov    DWORD PTR [esp+0x4],0xf
  96:	00 
  97:	c7 04 24 0a 00 00 00 	mov    DWORD PTR [esp],0xa
  9e:	e8 5d ff ff ff       	call   0 <_MakeCalculation>
  a3:	89 44 24 1c          	mov    DWORD PTR [esp+0x1c],eax
  a7:	c7 04 24 00 00 00 00 	mov    DWORD PTR [esp],0x0
  ae:	e8 88 ff ff ff       	call   3b <_printString>
  b3:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax
  b7:	b8 00 00 00 00       	mov    eax,0x0
  bc:	c9                   	leave  
  bd:	c3                   	ret    
  be:	90                   	nop
  bf:	90                   	nop
