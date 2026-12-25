# Movement animation, template creation and projectile tracing

The unguarded count advanced to 4,449 of 5,919 (75.16%). The remaining 95,153 guard rows cover 1,470 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1504C0E8 | 475 | 46 | 6 | selectActorMovementAnimation |
| func_150121C0 | 105 | 9 | 2 | createTemplateInstance |
| func_151C43E0 | 76 | 2 | 10 | traceProjectileStep |

The call at 0x15051148 reaches the animation selector. On a zero result from func_15064B94, jump to the shared selection block so IDO reloads the actor state on the helper path. Tools commit f619a92a selects the primary compact object recipe and compares bound compiler output directly to retail. It removes the previous six-word schedule correction from the test.

func_150097CC supplies the template word. Moving the byte-truncated comparison to the loop header preserves both matrix copies because the counter starts at zero. The constructor retains three trailing zero words. Both projectile callers in generated_1EF500.c test the continuation value. The explicit nonblocking hit path preserves the saved owner across the query and keeps the continuation byte in the retail register.

Run python3 -B scripts/verify-movement-template-and-projectile.py for 656 body words and 57 relocations. The test checks 768 movement cases including helper state replacement, 720 constructor fixtures and 1,024 projectile cases. Run python3 -B scripts/verify-native-movement-template-and-projectile.py for 720 templates and 16,384 projectile cases per optimization level at O0, O2 and O3. Movement native traces and mutation controls run with the first script. No live gameplay was tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
