# Cache and Optimization Analysis

Name:

## 1. Struct layout

Explain why `Tile` contains padding. Identify each padding region and explain why it exists.

Tile contains padding because a short must start at bit 2 so need 1 bit of padding from the char type. Need padding again after deltas since doing all of values and then deltas next to each other ends at 50 and the int checksum must be at a bit slot divisible by 4 since its an int so we need 2 bits of padding to reach 52. Finally after the dirty char we need 3 more bits of padding to reach a total bits required of 60 since the total bits must be divisible by the largest individual sized element which here is our int of 4 and 57 is not divisible by 4 so need 3 extra bytes. TO be efficient here instead of needing 6 bytes of total padding could do with only 2 if you do int the short arrays then the two chars which would end at 54 and 2 bits of padding to 56 which divides by 4.

## 2. Policy report

Run:

```bash
make policy-report
```

Paste the twelve result rows below.

```text
FIFO,write-through,write-allocate,20808,1080,1072,0,8064,479088
FIFO,write-through,no-write-allocate,20772,1116,1000,0,8064,480888
FIFO,write-back,write-allocate,20808,1080,1072,1080,1080,129888
FIFO,write-back,no-write-allocate,20772,1116,1000,1008,1116,133488
LRU,write-through,write-allocate,20808,1080,1072,0,8064,479088
LRU,write-through,no-write-allocate,20772,1116,1000,0,8064,480888
LRU,write-back,write-allocate,20808,1080,1072,1080,1080,129888
LRU,write-back,no-write-allocate,20772,1116,1000,1008,1116,133488
Random,write-through,write-allocate,20747,1141,1133,0,8064,482138
Random,write-through,no-write-allocate,20710,1178,1062,0,8064,483988
Random,write-back,write-allocate,20747,1141,1133,1104,1104,134138
Random,write-back,no-write-allocate,20710,1178,1062,1039,1147,138138
```

## 3. Replacement policy

Which replacement policy did you choose in `choose_cache_configuration`? Use your measured hits, misses, and evictions to explain why it was appropriate for this workload. If two policies tied, explain why the access pattern made their decisions equivalent.

I chose FIFO but you can see that FIFO and LRU were literally identical for their hits misses and evictions in all cases being entirely dependant upon the choice for allocation policy to make any differences at all with the write policy being meaningless for these 3 metrics. As opposed to Random which regardless of any other factors had less hits more misses and usually more evictions this makes Random the clear loser here

## 4. Write policy

Did write-through or write-back perform better? Explain the result using dirty bits, repeated writes, write backs, and lower-level writes.

I chose write-back. As you see from the graph write-through always produces 0 write backs and a large lower writes. As opposed to write-backs which while it produced write backs the combination of this and the lower writes is signifigantly lower. This is because write-through for evey repeated write to values and the write to checksum had to go all the way down to memory and update it their producing many lower-writes, as opposed to write-back which only updates these two counters when performing an eviction leading to a signifigantly lower number.

## 5. Store-miss policy

Did write-allocate or no-write-allocate perform better? Explain whether a line written on a miss was reused soon afterward.

I chose write-allocate since it consistenly produced higher hits and lower missess. This is because each tile is 60 bytes so a line in our cache which is 64 bytes holds a little more than a tile so at some point when you write to checksum its going to be a new line and then when you read have to go read something after if you pulled that new line into memory you would read from cache otherwise you would miss and then go grab it which is why no-write-allocate had more missess and less hits. ex. when you load line 13 into cache (assuming no evictions at this point) the first 4 bits of line 64 will be a stacks checksum value and since checksum is only ever written to when you then go check dirty bit you will need another memory pull if no-write-allocate.

## 6. Program organization

Compare the supplied naive simulated workload with your optimized simulated workload. Explain how your order of accesses changed temporal and spatial locality.


## 7. 2D traversal

Explain how the real C grid is laid out in memory. Compare the address jump made by moving to the next column with the address jump made by moving to the next row while keeping the same column.

## 8. Loop unrolling

What loop-control work is performed once per four values in your unrolled checksum but once per value in a normal scalar loop?

## 9. SIMD

How many `short` lanes are processed by your 128-bit SSE2 operation? Why do the final four lanes need separate scalar handling?

## 10. Final benchmark

Paste your result from:

```bash
make benchmark
```

```text
PASTE RESULT HERE
```

Explain which parts of the speedup come from better memory locality and which parts come from reducing instruction overhead or processing multiple values per instruction.

## 11. Inlining tradeoff

Would inlining a tiny helper always improve the program? Explain the possible benefit and the possible instruction-cache/code-size cost discussed in lecture.
