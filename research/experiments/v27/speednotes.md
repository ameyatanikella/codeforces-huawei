## v27b implementation and timing

v27b keeps the same proposal and acceptance rules as v27. It changes four implementation details.

- A rotation copies the shorter block into a scratch buffer sized for the largest instance and shifts the longer block once.
- After a move, the prefix of position penalties only needs a serial rebuild inside the changed interval. When the old total was nonzero, later prefixes all change by the same signed amount. An all-zero prior total can mean the prefix buffer is stale. That case still triggers a full rebuild when a penalty first appears.
- If all propagated position windows cover the entire route, position penalties are identically zero. This permits skipping their maintenance. Precedence and budget checks stay active.
- The repair loop reads the packed gain and risk values from the same table used to evaluate the proposed rotation.

On 55 paired development cases with 1.5 seconds per process, mean main-loop iterations increased by 3.62%, with median +3.77%. The corresponding mean score change was −0.074 per 25, with a standard error of 0.177. Extra iterations change the timing of the cooling schedule and may produce different answers. The experimental acceleration on v26b had mean throughput +5.05% with a score change of −0.126 per 25. Holding the language mode at C++20 made the implementation comparison easier to interpret.

v27b passed a separate sanitizer run, all 80 small optimum comparisons, both Windows syntax checks and the C++17 and C++23 syntax checks. Its readable and compact builds had the same normalized local assembly. The source is 64,785 bytes, or 64,944 bytes with CRLF. Its SHA-256 is `66c74df49b1ba1849849edf0d4072f4781de6dc8e3dec2275925a958c9940a1d`.

A second comparison used 1.9 seconds per solver on another 50 modeled and 20 unplanted inputs. The 280 outputs from v20, v26b, v27 and v27b were valid. Compared with v26b, the v27b change was +0.0508 per 25 on modeled cases and +0.0045 on unplanted cases. The overall change was +0.0376 with a standard error of 0.1618. It won 28, lost 29 and tied 13. Its advantage over v27 in the same comparison was +0.1243 with standard error 0.1750.

Both confirmation batches included v27 and v26b. Pooled across 240 inputs, v27 gained 0.0153 per 25 with a standard error of 0.0802. Restricting that comparison to the 150 modeled cases gave −0.0765. The generator uses a separate seed for each batch, including when a stress-test file has the same name. The combined analysis keys each input by batch and groups modeled siblings by profile.

With elapsed time replaced by a deterministic counter in two test-only builds, v27 and v27b returned identical permutation hashes on all 55 inputs. This tests the implementation change at equal work.
