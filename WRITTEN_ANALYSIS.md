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
FIFO,write-through,write-allocate,21348,540,532,0,8064,452088
FIFO,write-through,no-write-allocate,21240,648,532,0,8064,457488
FIFO,write-back,write-allocate,21348,540,532,540,540,75888
FIFO,write-back,no-write-allocate,21240,648,532,540,648,86688
LRU,write-through,write-allocate,21348,540,532,0,8064,452088
LRU,write-through,no-write-allocate,21240,648,532,0,8064,457488
LRU,write-back,write-allocate,21348,540,532,540,540,75888
LRU,write-back,no-write-allocate,21240,648,532,540,648,86688
Random,write-through,write-allocate,21284,604,596,0,8064,455288
Random,write-through,no-write-allocate,21176,712,596,0,8064,460688
Random,write-back,write-allocate,21284,604,596,593,593,81738
Random,write-back,no-write-allocate,21176,712,596,593,701,92538
```

## 3. Replacement policy

Which replacement policy did you choose in `choose_cache_configuration`? Use your measured hits, misses, and evictions to explain why it was appropriate for this workload. If two policies tied, explain why the access pattern made their decisions equivalent.

I chose FIFO but you can see that FIFO and LRU were literally identical for their hits misses and evictions in all cases being entirely dependant upon the choice for allocation policy to make any differences at all with the write policy being meaningless for these 3 metrics. As opposed to Random which regardless of any other factors had less hits more misses and usually more evictions this makes Random the clear loser here. The reason FIFO and LRU are identical is because this method doesnt really go back to recheck any data so that makes these two identical since old data is not rechecked so theres no difference between them, even though we recheck the values since if values was evicted during delta it would be evicted for either fifo or lru and if it wasn't evicted during delta it wont be evicted before we never intend to look at it again. Random on the other hand may could evict this line at byte 30 of 64 and then thats sucks and need to go grab the line back from cache

## 4. Write policy

Did write-through or write-back perform better? Explain the result using dirty bits, repeated writes, write backs, and lower-level writes.

I chose write-back. As you see from the graph write-through always produces 0 write backs and a large lower writes. As opposed to write-backs which while it produced write backs the combination of this and the lower writes is signifigantly lower. This is because write-through for evey repeated write to values and the write to checksum had to go all the way down to memory and update it their producing many lower-writes, as opposed to write-back which only updates these two counters when performing an eviction leading to a signifigantly lower number.

## 5. Store-miss policy

Did write-allocate or no-write-allocate perform better? Explain whether a line written on a miss was reused soon afterward.

I chose write-allocate since it consistenly produced higher hits and lower missess. This is because each tile is 60 bytes so a line in our cache which is 64 bytes holds a little more than a tile so at some point when you write to checksum its going to be a new line and then when you read have to go read something after if you pulled that new line into memory you would read from cache otherwise you would miss and then go grab it which is why no-write-allocate had more missess and less hits. ex. when you load line 13 into cache (assuming no evictions at this point) the first 4 bits of line 64 will be a stacks checksum value and since checksum is only ever written to when you then go check dirty bit you will need another memory pull if no-write-allocate.

## 6. Program organization

Compare the supplied naive simulated workload with your optimized simulated workload. Explain how your order of accesses changed temporal and spatial locality.

My simulated workload did 2 major things differently from the naive approach. The first 1 was to condense the 3 loops into 1 singular loop and calculate the sum while changing the values and then edit both checksum and the dirty bit in the same pass through. The 2nd was to switch the rows and columns loops so we loop through all columns before increasing the row. The 1st change helped with temporal locality since now sum is += the new value data and that is already loaded into cache when you read it and wrote to it so since now we are doing all steps in the same loop dont need to reload this data into cache again later in a new loop. Both of these changes improved things with regards to spacial locality. The 1st helped since the checksum value and the dirty bit are generally in the same cache line as that tiles value and delta arrays so they would be grabbed as well when loading values/delta into cache. The 2nd helped since columns are next to each other in memory whereas rows are signifigantly farther apart so when going through columns before editing rows its data may have been grabbed in a earlier cache miss whereas a different row was almost certainly not.

## 7. 2D traversal

Explain how the real C grid is laid out in memory. Compare the address jump made by moving to the next column with the address jump made by moving to the next row while keeping the same column.

A real C grid is grid[0][0],...,grid[0][n], grid[1][0],...,grid[1][n],..... and so on. So by jumping collumn to collumn you jump from tile struct directly to the next one in memory instead of n memory spaces later if you went to the next row. 

## 8. Loop unrolling

What loop-control work is performed once per four values in your unrolled checksum but once per value in a normal scalar loop?

the cmp and jmp condition are performed at every single iteration, in a once per value loop it would be performed for each value but are in the unrolled version performed only once per 4 values. Additionally in the loop you have to update the register you are using to check the numbr of times the loop has run every iteration where here while you have to do just as many register + operations you only have to store that new value once per 4 values. 

## 9. SIMD

How many `short` lanes are processed by your 128-bit SSE2 operation? Why do the final four lanes need separate scalar handling?

8 of the 12 short lanes are handled by the SSE2 operation since a short is 16 bytes and there are 128 bytes in the SSE2 so that equals 8 short values. The remaining 4 would not properly fit into 128 bytes as 4*16 = 64 so the remaining 64 bytes need to be processed individually.

## 10. Final benchmark

Paste your result from:

```bash
make benchmark
```

```text
Naive median:     0.033579 seconds
Optimized median: 0.003423 seconds
Improvement:      89.8%
PASS: performance target reached
```

Explain which parts of the speedup come from better memory locality and which parts come from reducing instruction overhead or processing multiple values per instruction.

The better memory locality comes from the more optimized loop and only doing one loop not three for updating value, checksum, and dirty bit. The instruction overhead benefit is using the simd to calculate 8 steps in one and then a small loop for the remaining 4 steps as opposed to the original loops 12. Additionally using the unrolled loop to calculate sum also saves time as that runs the loop only 3 times which in total means 7 loop runs as opposed to the original 12 which saves 5 whole runs of the loop. 

## 11. Inlining tradeoff

Would inlining a tiny helper always improve the program? Explain the possible benefit and the possible instruction-cache/code-size cost discussed in lecture.

inlining can help as it saves you from having to call another function which means another epilouge and prolouge and having to 16 byte aline first. This can save a decent amount of time especially if it happens many many times as those epilouges and prolouges will add up. The downside is the instuction cache and code size will expand from having the same code typed multiple lines, if the function you are inlinging is 15 steps and you use it in many places you will end up having hundreds or thousands of additional lines of code. So whether it saves time or not really boils down to how much memory do you have for additional space requirements of the extra lines of code and if you really need the small performace benefit. Both scales effect the decision in both ways so its really a judgment call the programmer must make. 
