43  NAND FLash
==============

Introduction
------------

There are basically two types of flash memory devices:

* NAND Flash devices
* NOR Flash devices

The main difference is the interface. NAND Flash device are suited for parallel
access, demanding  more pins and delivering higher speed. NOR devices,
generally, have a serial interface, typically SD, which is a development of SPI.

Another very important difference is the susceptibility of error in NAND Flash
devices. Most of them come with some regions marked as defective. In some
cases, a test must be done to mark these regions at initialization. But it can
be worse. Some defects can appears during the life time, even when at a number
of write operations below the specified value. This errors must be handled and
the system must copy its contents to a new region and mark the region with
errors as defective.

Summarizing, the table below show the main features of both types of Flash
memories.

| Characteristic      | NAND flash                 | NOR flash                 |
|---------------------|----------------------------|---------------------------|
| Storage density     | Higher                     | Lower                     |
| Read performance    | Fast                       | Fast*                     |
| Write performance   | Faster                     | Slower*                   |
| Erase performance   | Faster (low ms typically)  | Slower (possibly seconds) |
| Storage reliability | Lower (without management) | Better                    |
| Life span           | Higher                     | Lower                     |
| Price               | Lower                      | Higher                    |

* May be slowed by serial access

The main features of a NAND Flash are:

* It is divided in blocks, that contains a certain number of pages. Each page has extra cells called spare cells, that are used to store information about the validity of the data stored in that page.
* Normal programming can only change a bit from 0 to 1. To change a 1 to 0, is needed to erase a full block.
* It is possible to get defective cells. Actually, it is possible to have some defective cells in a new device.
* The maximum number of consecutive partial page program operations allowed in the same page is very small (about 3). After exceeding this, a Block Erase command must be issued before any further program operations can take place in that page.

> One feature of Flash devices is that it is possible to change a bit from 1 to a 0, but to change from 0 to 1, an erase operation is needed and it generally erase a large area.

On NAND Flash, the erase operation must be done on a large chunk of bits, generally called a block.

There are many categories of the NAND flash devices. An important category is 
the classic one, with page size in the range 256 to 512 and modern ones, with page size in the range 1024 to 2048, or even larger.


### Example of NAND device: The NAND256

The ST NAND256W3A features the following:

* 32 MBytes (=256 Mbits)
* 538/264 Word Page = (=512+16/256+8). The size is not a power of two size due to the spare area (16/8).
* Multiplexed Data/Address lines with up to 16 bit width.
* Support to over than 100.000 erases cycles.
* 8-bit wide data path. Other devices of the family can have 16-bit wide data path.
* It has at least 2008 valid blocks from the original 2048.


The table below shows some important parameters of the NAND256

| Parameter                       |   Value     |  Unit |
|---------------------------------|-------------|-------|
| Page program time               |   200-500   |   us  |
| Block erase time                |       2-3   |   ms  |
| Program/Erase cycles            |   100.000   | cycles|
| Data retention                  |        10   | years |


#### Organization

The memory array is organized as 2048 blocks, and each block has 32 pages. Each page is 528x8 large
and is divided in three parts:
* 1st half page (256 bytes)
* 2nd half page (256 bytes)
* Spare area (16 bytes)

This means that each block has 16KBytes (16384 bytes) of data area and 512 bytes of spare area.

The spare area can be used to store Error Correction Code (ECC) data, software flags,
Bad Block identification or just to increase the storage area.

> Read operations can be done on pages, but erase operations can only be done on blocks.


#### Electronic signature

Manufacturer code:  0x20
Device code:        0x75



#### Errors

The NAND Flash can have bad blocks already identified during manufacturing or can develop them during its lifetime.

A bad block(page?) does not contain an 0xFF (all ones) value in the 6th byte in the spare area.

> ATTENTION: This value can be overwritten and get lost.

The 256 Mbits device should have at least 2008 valid blocks from the 2048 total.

The bad blocks can be managed using Bad Blocks Management, Block Replacement and Error Correction Code.


### Error Correction Code (ECC)

Error Correction Code (ECC) can be used to detect and correct errors. For every 2048 bits in the device, it is neccessary to use 22 bits for ECC: 16  for line parity and 6 for column parity).

### Error Correction Code (ECC)

Error Correction Code (ECC) can be used to detect and correct errors.
In NAND Flash devices, it must be used because it is possible that some
memory cells stop working.

There are two types of NAND technology: Single eLevel Cell (SLC) aand Multi level cell (MLC). MLC devices demand a more sophisticated ECC technique.

There are many ways to implement ECC

* Hamming: 
* Bose-Chaudhuri-Hocquenghem (BCH)
* Red Solomon (RS)

### Linear Hamming

The Linear Hamming encoding demands extra bits according the table below.

|  Data width in bits |  ECC bits       |
|---------------------|-----------------|
|            16       |         6       |
|            32       |         7       |
|            64       |         8       |
|           128       |         9       |
|           256       |        10       |
|           512       |        11       |
|          1024       |        12       |
|          2048       |        13       |

#### Block Hamming

In order to simplify processing and hardware, NAND flash devices use a block
approach to Hamming encoding. The data is considered as a 2D array.
The row corresponds to the address inside the page.
The columns corresponds to the bit in each byte.

>> NOTE: Exclusive OR is commutative and associative! $$ A XOR B = B XOR A $$
>> and $ A XOR B XOR C = ( A XOR B ) XOR C = A XOR (B XOR C) $.

For a page with 512 bytes (equal to 4096 bits), it is necessary to use 24 bits for ECC: 18  for line parity and 6 for column parity).

The column parity bits are calculated by XOR'ing all bytes generating a byte column parity (CP), where i-th bit of the CP is the xor of all i-th bits of the bytes in the data. The result is a 8-bit array, i.e., a byte.

The row parity (RP) is calculated for each byte in the data, by xor'ing all bits. The result is a 512-bit array. 

The format is shown below.

     | Bit | Parity| Expression                                                |
     |-----|-------|-----------------------------------------------------------|
     |  23 | P2048 | 
     |  22 | Q2048 | 
     |  21 | P1024 | 
     |  20 | Q1024 |
     |  19 | P512  |
     |  18 | Q512  |
     |  17 | P256  |
     |  16 | Q256  |
     |  15 | P128  |
     |  14 | Q128  |
     |  13 | P64   |
     |  12 | Q64   |
     |  11 | P32   |
     |  10 | Q32   |
     |  09 | P16   | RP2 xor RP3 xor RP6 xor RP7 xor ... xor RPn-4 xor RPn-3
     |  08 | Q16   | RP0 xor RP1 xor RP4 xor RP5 xor ... xor RPn-4 xor RPn-3  |
     |  07 | P8    | RP1 xor RP3 xor RP5 xor RP7 xor ... xor RPn-3 xor RPn-1  |
     |  06 | Q8    | RP0 xor RP2 xor RP4 xor RP6 xor ... xor RPn-4 xor RPn-2  |
     |  05 | P4    | CP7 xor CP6 xor CP5 xor CP4 xor P4                       |
     |  04 | Q4    | CP3 xor CP2 xor CP1 xor CP0 xor Q4                       |
     |  03 | P2    | CP7 xor CP6 xor CP3 xor CP2 xor P2                       |
     |  02 | Q2    | CP5 xor CP4 xor CP1 xor CP0 xor Q2                       |
     |  01 | P1    | CP7 xor CP5 xor CP3 xor CP1 xor P1                       |
     |  00 | Q1    | CP6 xor CP4 xor CP2 xor CP0 xor Q1                       |

     
The 6 low order bits (P4, Q4, P2, Q2, P1 and Q1) corresponds to column parity.
They can be calculated from CP using bitmasks to mask out bits that do not
part or calculation.

          P4  ****....
          Q4  ....****
          P2  **..**..
          Q2  ..**..**
          P1  *.*.*.*.
          Q1  .*.*.*.*

How to calculate the ECC for a 512 byte page

1. For all bytes in page, calculate its parity, i.e., the row parity RP. The result is an array of 512 bits. 

2. Calculate a column parity CP by XOR'ing all bytes bit a bit. The result is 8-bit byte. These two steps can be done in one loop.

3. Calculate the parity bits (P) corresponding to the columns.

        P1 = CP7 XOR CP5 XOR CP3 XOR CP1
        Q1 = CP6 XOR CP4 XOR CP2 XOR CP0
        P2 = CP7 XOR CP6 XOR CP3 XOR CP1
        Q2 = CP5 XOR CP4 XOR CP1 XOR CP0
        P4 = CP7 XOR CP6 XOR CP5 XOR CP4
        Q4 = CP3 XOR CP4 XOR CP1 XOR CP0

4 - Calculate P8 as the XOR'ing of all bits in RP with an odd address 
(e.e. position). Calculate Q8 as the XOR'ing of all bits in RP with an even address (i.e. position).

        P8 = RP1 XOR RP3 XOR RP5 XOR .....XOR RPn-1
        Q8 - RP0 XOR RP2 XOR RP4 XOR .....XOR RPn-2

5 - P16 and Q16 are calculated by grouping RP in 256 groups of 2 bit.
    P16 is calculated by XOR'ing the groups with odd position and
    Q16, by XOR'ing the groups with even position.

        P16 = RP2 XOR RP3 XOR RP6 XOR RP7 ... XOR RPn-2 XOR RPn-1.
        Q16 = RP0 XOR RP1 XOR RP4 XOR RP5 ... XOR RPn-4 XOR RNn-3.

6 - P32 and Q32 are calculated in a similar form by grouping RP in groups of 4 bits.

7 - And so on, until P2048 and Q2048, that is calculated using 2 groups, one with bits 0 to 255 and the other, 256 to 511.

This corresponds to the position of 0 and 1 in the index.

  | Pos  | in binary |
  |------|-----------|
  |    0 | 0000 0000 | 
  |    1 | 0000 0001 | 
  |    2 | 0000 0010 | 
  |    3 | 0000 0011 | 
  |    5 | 0000 0100 | 
  |    6 | 0000 0101 | 
  |    7 | 0000 0111 | 
  |    8 | 0000 1000 | 
  |    9 | 0000 1001 | 
  |   10 | 0000 1010 | 
  |   11 | 0000 1011 | 
  |   12 | 0000 1100 | 
  |   13 | 0000 1101 | 
  |   14 | 0000 1110 | 
  |   15 | 0000 1111 | 
  |   16 | 0001 0000 | 
  |  ... |    ...    |
  |  507 | 1111 1001 | 
  |  508 | 1111 1100 | 
  |  509 | 1111 1101 | 
  |  510 | 1111 1110 | 
  |  511 | 1111 1111 | 
  
The low order bit (b0) alternates between 0 and 1, i.e, even and odd. When it
is set XOR RPi into P8, otherwise into Q8. 

This is repeated for each bit, b1 to b7 of the index.

References
----------

1. [NAND FLASH ECC verification principle and implementation](https://en.eeworld.com.cn/news/mcu/eic312689.html)
2. [Micron AN1819 Bad Block Management in NAND Flash Memory
Introductio](https://d1.amobbs.com/bbs_upload782111/files_46/ourdev_684398U97OG3.pdf)
3. [NAND Flash ECC Algorithm (Error Checking & Correction)](https://www.elnec.com/sw/samsung_ecc_algorithm_for_256b.pdf)
4. [NAND128-A NAND256-A](https://www.mouser.com/catalog/specsheets/stmicroelectronics_xxx-a.pdf)
5. [NAND128-A, NAND256-A, NAND512-A, NAND01G-A](https://www.jotrin.com/product/parts/NAND256W3A?srsltid=AfmBOoqWVFEtRdYKOohBaCeSeRtZ3tlxIbY-aqEn1JG7Wl7xxhRV0o2v)
6. [EFM32 Giant Gecko Reference Manual, section 14.3.15](https://www.silabs.com/documents/public/reference-manuals/EFM32GG-RM.pdf)
