# Current status

Snapshot of decompilation progress. `python3 tools/checkpoint.py`
generates the table from the build report, so don't edit it by hand.

## Progress

<!-- progress:start -->
| Measure | Matched | Total | % |
|---|---|---|---|
| Code | 2,046,512 B | 2,046,548 B | 99.99% |
| Functions | 5,662 | 5,665 | 99.95% |
| Data | 182,160 B | 1,323,416 B | 13.76% |
| Units complete | 4,094 | 4,321 | 94.75% |

- **SDK code**: 100.00% (205,956 / 205,956 bytes, 858 / 858 functions).
- **HVQM4 codec**: 23,532 / 23,532 bytes, 37 / 37 functions, built with CodeWarrior rather than ProDG.
- **Game code linked so far**: 1,817,024 bytes, 4,767 functions. The report's "Game Code" category
  only counts configured units, so it always reads 100%; the overall code percentage above is the honest number.
<!-- progress:end -->

- Original / rebuilt `main.dol` SHA-1: `d146bb1d3ee33a3350a5c22117f64b65cd19296d`.

Every function is linked from source; the ones not counted above are alignment padding. `tools/autogen_game.py`
mechanically matched thousands of the small getters/setters/dispatchers, so many of those have no real names or types yet.
The remaining work is data and names.
