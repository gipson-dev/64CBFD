# 3291 - Scrolling quad

Retail `func_1510FEA0` dispatches through D_800891D8 at PC 0x1511027C. Entry two at 0x800891E0 points to `func_150D1810`. The caller supplies six floats and a final word after the display-list cursor. This callback uses the fourth float for scrolling and the sixth for Z rotation. Both the caller and texture provider `func_150950D4` remain unmatched.

The callback sets texture state, loads the combined projection matrix and identity modelview, and sets perspective normalization for the active view. It updates the vertical texture coordinate of four vertices in the selected buffer, then emits two triangles. Scenes 0x32, 0x33 and 0x3F use an alternate pair of heights. The scroll offset truncates after multiplication by 81.

## Match evidence

The 256-byte frame and 201 executable words match. The 43 guards move the stack load for scrolling below the matrix and normalization commands and rename temporary registers. Nine guard rows involve relocations. All 28 relocation sites matched at five layouts. The three zero words after the end label are alignment.

Retail, raw C, padded C and the private Make image each passed 280 cases reaching all 201 instructions. Tests cover four views, both buffers, seven scene IDs and five scroll inputs. Native tests passed at -O0, -O2 and -O3 and rejected four mutations at -O2. Provider calls were simulated. These checks do not establish on-screen rendering.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `2b9d340f98966995c70ae5d2d24949aadcca8ba9598616c1a69889e5080efc36`.
