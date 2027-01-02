BASENAME := conker

BUILD_DIR = build
VERSION   := us

### Split configuration

OFFSETS_LENGTH      := 2048
TEXT_SECTION_LENGTH := 1335000
DATA_SECTION_LENGTH := 92000

### Version differences

ifeq ($(VERSION),us)
SRC_DIR  := src
else
ifeq ($(VERSION),eu)
SRC_DIR := src_eu
else
ifeq ($(VERSION),ects)
SRC_DIR := src_ects
else
SRC_DIR := src_debug
OFFSETS_LENGTH      := 2112
TEXT_SECTION_LENGTH := 1380000
COMPRESS_DIR_ARGS   := --num-offsets 528 --total-size 1380000
endif
endif
endif

### Directories

ASM_DIRS  = asm \
            asm/libultra asm/libultra/audio asm/libultra/gu asm/libultra/io asm/libultra/libc asm/libultra/os \
			asm/data asm/data/init asm/data/init/data asm/data/game asm/data/libultra

BIN_DIRS  = assets

SPLIT_DIR := $(BUILD_DIR)/split

DEBUGGER_SRC_DIRS := $(SRC_DIR)/debugger $(SRC_DIR)/debugger/data
INIT_SRC_DIRS     := $(SRC_DIR)/init $(SRC_DIR)/init/data
GAME_SRC_DIRS     := $(SRC_DIR)/game $(SRC_DIR)/game/data $(SRC_DIR)/game/done
LIBULTRA_SRC_DIRS := $(SRC_DIR)/libultra $(SRC_DIR)/libultra/audio $(SRC_DIR)/libultra/gu \
            				 $(SRC_DIR)/libultra/io $(SRC_DIR)/libultra/libc $(SRC_DIR)/libultra/os

SRC_DIRS := $(SRC_DIR) \
						$(DEBUGGER_SRC_DIRS) \
						$(INIT_SRC_DIRS) \
						$(GAME_SRC_DIRS) \
						$(LIBULTRA_SRC_DIRS)

RETAIL_PAD_GENERATED_C_FILES := $(SRC_DIR)/game/generated_motor.c
ALL_GENERATED_SLICE_C_FILES := $(wildcard $(SRC_DIR)/game/generated_*.c)
GENERATED_SLICE_C_FILES := $(filter-out $(RETAIL_PAD_GENERATED_C_FILES),$(ALL_GENERATED_SLICE_C_FILES))
generated_slice_asm = $(firstword $(wildcard asm/$(1).s asm/libultra/*/$(1).s))
GENERATED_SLICE_ASM_FILES := $(foreach file,$(ALL_GENERATED_SLICE_C_FILES),\
	$(call generated_slice_asm,$(patsubst generated_%,%,$(basename $(notdir $(file))))))

S_FILES   = $(foreach dir,$(ASM_DIRS),$(wildcard $(dir)/*.s))
S_FILES   := $(filter-out $(GENERATED_SLICE_ASM_FILES),$(S_FILES))
# Literal units contribute to existing slices and have no standalone link slots.
RADIAL_LITERAL_UNITS := radial_spray effect_payload
RADIAL_LITERAL_SOURCES := $(addprefix $(SRC_DIR)/game/,$(addsuffix .c,$(RADIAL_LITERAL_UNITS)))
EMITTER_LITERAL_SOURCES := $(SRC_DIR)/game/paired_oscillations.c \
                          $(SRC_DIR)/game/actor_side_particle.c $(SRC_DIR)/game/surface_emitter.c \
                          $(SRC_DIR)/game/motion_ring.c $(SRC_DIR)/game/motion_sampler.c $(SRC_DIR)/game/height_fade.c $(SRC_DIR)/game/ground_emitter.c $(SRC_DIR)/game/child_emission.c $(SRC_DIR)/game/weighted_event.c $(SRC_DIR)/game/weighted_emitter.c $(SRC_DIR)/game/point_particle.c $(SRC_DIR)/game/semicircle_spray.c \
                          $(SRC_DIR)/game/owner_mode.c $(SRC_DIR)/game/surface_effect.c $(SRC_DIR)/game/ground_contact_effect.c $(SRC_DIR)/game/paired_owner_effects.c $(SRC_DIR)/game/extended_owner_packet.c $(SRC_DIR)/game/owner_position_effect.c $(SRC_DIR)/game/actor_trail_effect.c $(SRC_DIR)/game/actor_trail_player_effect.c $(SRC_DIR)/game/actor_reaction.c $(SRC_DIR)/game/actor_preset.c \
                          $(SRC_DIR)/game/viewport_renderer.c $(SRC_DIR)/game/six_point_trail.c $(SRC_DIR)/game/timed_oscillation.c \
                          $(SRC_DIR)/game/resource_matrix.c $(SRC_DIR)/game/resource_effect_pair.c \
                          $(SRC_DIR)/game/reversed_direction.c \
                          $(SRC_DIR)/game/update_source_actor.c \
                          $(SRC_DIR)/game/fixed_debug_packet.c $(SRC_DIR)/game/alternate_debug_packet.c \
                          $(SRC_DIR)/game/matrix_fixed.c $(SRC_DIR)/game/matrix_integer.c \
                          $(SRC_DIR)/game/ring_motion.c $(SRC_DIR)/game/attachment_burst.c $(SRC_DIR)/game/impact_spread.c $(SRC_DIR)/game/bound_quad.c $(SRC_DIR)/game/marker_tint.c $(SRC_DIR)/game/segment_child.c $(SRC_DIR)/game/alternate_rotation.c $(SRC_DIR)/game/side_effect_ring.c \
                          $(SRC_DIR)/game/script_effect_matrix13.c $(SRC_DIR)/game/script_effect_matrix9.c $(SRC_DIR)/game/actor_distance_scale.c
SCRIPT_RECORD_UNITS := script_record_query script_record_update
SCRIPT_RECORD_SOURCES := $(addprefix $(SRC_DIR)/game/,$(addsuffix .c,$(SCRIPT_RECORD_UNITS)))
C_FILES   = $(filter-out $(SCRIPT_RECORD_SOURCES) $(SRC_DIR)/game/linked_emission.c $(SRC_DIR)/game/ground_collision.c $(SRC_DIR)/game/reverse_effect_a.c $(SRC_DIR)/game/reverse_effect_b.c $(RADIAL_LITERAL_SOURCES) $(EMITTER_LITERAL_SOURCES) $(SRC_DIR)/game/actor_visibility.c $(SRC_DIR)/game/actor_boundary.c $(SRC_DIR)/game/actor_defaults.c $(SRC_DIR)/game/path_steering.c $(SRC_DIR)/game/mode_angle_pair.c $(SRC_DIR)/game/fixed_span_points.c $(SRC_DIR)/game/directed_model.c $(SRC_DIR)/game/settings_menu.c $(SRC_DIR)/game/chapter_settings_save.c $(SRC_DIR)/game/scene_sound.c $(SRC_DIR)/game/wave_surface.c $(SRC_DIR)/game/angle_motion.c $(SRC_DIR)/game/object_setup_mode.c $(SRC_DIR)/game/sliding_object.c $(SRC_DIR)/game/menu_particle_burst.c,$(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c)))
H_FILES   = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.h))
BIN_FILES = $(foreach dir,$(BIN_DIRS),$(wildcard $(dir)/*.bin))

O_FILES := $(foreach file,$(S_FILES),$(BUILD_DIR)/$(file:.s=.s.o)) \
           $(foreach file,$(C_FILES),$(BUILD_DIR)/$(file:.c=.c.o)) \
           $(foreach file,$(BIN_FILES),$(BUILD_DIR)/$(file:.bin=.bin.o))

TARGET = $(BUILD_DIR)/$(BASENAME).$(VERSION)

LD_SCRIPT = $(BASENAME).ld

CC     := ../ido/ido5.3_recomp/cc

CROSS   = mips-linux-gnu-
AS      = $(CROSS)as
CPP     = cpp
LD      = $(CROSS)ld
OBJDUMP = $(CROSS)objdump
OBJCOPY = $(CROSS)objcopy
PYTHON  = python3

RZIP    := $(PYTHON) ../tools/rarezip.py
RZIPDIR := $(PYTHON) ../tools/compress_dir.py
SPLIT := split -b 4096 -d --additional-suffix=.bin --suffix-length=4

OPT_FLAGS := -O2 -g3
MIPSBIT := -mips2 -o32

ASM_PROCESSOR_DIR := ../tools/asm-processor

# Target version differences

ifeq ($(VERSION),ects)
TARGET_GAME_BIN = $(TARGET).game.bin
TARGET_ROOT_GAME_BIN = ../assets/game.$(VERSION).bin
else
TARGET_GAME_BIN = $(TARGET).game.rzip.bin
TARGET_ROOT_GAME_BIN = ../assets/game.$(VERSION).rzip.bin
endif

# Files requiring pre/post-processing
GREP := grep -rl
GLOBAL_ASM_C_FILES := $(shell $(GREP) GLOBAL_ASM $(SRC_DIR) </dev/null)
GLOBAL_ASM_O_FILES := $(foreach file,$(GLOBAL_ASM_C_FILES),$(BUILD_DIR)/$(file:.c=.c.o))
ifeq ($(VERSION),us)
GENERATED_SLICE_O_FILES := $(foreach file,$(GENERATED_SLICE_C_FILES),$(BUILD_DIR)/$(file:.c=.c.o))
MIXED_PROFILE_GENERATED_SLICE_O_FILES := \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_10CD70.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A0790.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_6A3D0.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_50D80.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_12DAB0.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_6E770.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/game/generated_197C20.c.o
ISOLATED_WRAPPER_GENERATED_SLICE_O_FILES := $(BUILD_DIR)/$(SRC_DIR)/game/generated_10EF60.c.o
GLOBAL_ASM_GENERATED_SLICE_O_FILES := $(filter-out $(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o $(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o,$(filter $(GLOBAL_ASM_O_FILES),$(GENERATED_SLICE_O_FILES)))
STANDARD_GENERATED_SLICE_O_FILES := \
	$(filter-out $(MIXED_PROFILE_GENERATED_SLICE_O_FILES) $(ISOLATED_WRAPPER_GENERATED_SLICE_O_FILES) $(GLOBAL_ASM_GENERATED_SLICE_O_FILES) $(BUILD_DIR)/$(SRC_DIR)/game/generated_108320.c.o $(BUILD_DIR)/$(SRC_DIR)/game/generated_116D40.c.o $(BUILD_DIR)/$(SRC_DIR)/game/generated_1C2C60.c.o,$(GENERATED_SLICE_O_FILES))
RETAIL_LAYOUT := retail_layout.$(VERSION).txt
# These objects either own allocatable non-text sections or do not have a
# one-to-one function map in progress.csv. Keep their original object layout.
RETAIL_PAD_SKIP_C_FILES := \
	$(SRC_DIR)/debugger_258ED0.c \
	$(SRC_DIR)/game_17AE1C.c \
	$(SRC_DIR)/libultra/audio/func_151F27E0.c \
	$(SRC_DIR)/libultra/audio/func_151F2890.c \
	$(SRC_DIR)/libultra/audio/cents2ratio.c \
	$(SRC_DIR)/libultra/audio/init_128D0.c \
	$(SRC_DIR)/libultra/audio/init_1D900.c \
	$(SRC_DIR)/libultra/gu/guPerspectiveF.c \
	$(SRC_DIR)/libultra/gu/guRotateF.c \
	$(SRC_DIR)/libultra/gu/sinf.c \
	$(SRC_DIR)/game/done/game_75810.c \
	$(SRC_DIR)/game/done/game_75950.c
RETAIL_PAD_C_FILES := $(filter-out $(GENERATED_SLICE_C_FILES) $(RETAIL_PAD_SKIP_C_FILES),$(C_FILES))
RETAIL_PAD_O_FILES := $(foreach file,$(RETAIL_PAD_C_FILES),$(BUILD_DIR)/$(file:.c=.c.o))
RETAIL_PAD_GLOBAL_ASM_O_FILES := $(filter-out $(BUILD_DIR)/$(SRC_DIR)/game_77AD0.c.o,$(filter $(GLOBAL_ASM_O_FILES),$(RETAIL_PAD_O_FILES)))
RETAIL_PAD_PLAIN_O_FILES := $(filter-out \
	$(GLOBAL_ASM_O_FILES) $(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o $(BUILD_DIR)/$(SRC_DIR)/game_3BA70.c.o $(BUILD_DIR)/$(SRC_DIR)/init_8F90.c.o \
	$(BUILD_DIR)/$(SRC_DIR)/init_EB00.c.o $(BUILD_DIR)/$(SRC_DIR)/game_221290.c.o $(BUILD_DIR)/$(SRC_DIR)/game_476D0.c.o $(BUILD_DIR)/$(SRC_DIR)/game_33990.c.o $(BUILD_DIR)/$(SRC_DIR)/game_6D800.c.o, \
	$(RETAIL_PAD_O_FILES))
UNPADDED_GLOBAL_ASM_O_FILES := $(filter-out $(RETAIL_PAD_O_FILES) $(MIXED_PROFILE_GENERATED_SLICE_O_FILES) $(GLOBAL_ASM_GENERATED_SLICE_O_FILES),$(GLOBAL_ASM_O_FILES))
else
GENERATED_SLICE_C_FILES :=
GENERATED_SLICE_O_FILES :=
RETAIL_PAD_O_FILES :=
RETAIL_PAD_GLOBAL_ASM_O_FILES :=
RETAIL_PAD_PLAIN_O_FILES :=
UNPADDED_GLOBAL_ASM_O_FILES := $(GLOBAL_ASM_O_FILES)
endif

INCLUDE_CFLAGS := -I . -I include -I include/2.0L -I include/2.0L/PR -I include/libc -I src/libultra/os -I src/libultra/audio -I src/libultra/io

ASFLAGS = -EB -mtune=vr4300 -march=vr4300 -mabi=32 -I include

CFLAGS := -G 0 -Xfullwarn -Xcpluscomm -signed -nostdinc -non_shared -Wab,-r4300_mul
CFLAGS += -D_LANGUAGE_C -D_FINALROM -DF3DEX_GBI_2 -D_MIPS_SZLONG=32
# ignore compiler warnings about anonymous structs
CFLAGS += -woff 649,838
CFLAGS += $(INCLUDE_CFLAGS)

LDFLAGS = -T $(BUILD_DIR)/$(LD_SCRIPT) -Map $(TARGET).map -T undefined_syms.$(VERSION).txt -T undefined_funcs.$(VERSION).txt -T undefined_syms_auto.txt -T undefined_funcs_auto.txt --no-check-sections --no-warn-mismatch

### Overrides

# Generated game slices whose retail objects were built without -g3
# (delay slots filled; -O2 scheduling order).
# Keep the scale matrix return at +0x44 with a filled delay slot.
$(BUILD_DIR)/$(SRC_DIR)/game_D5160.c.o: OPT_FLAGS := -O2
# Schedule the random state store in the return delay slot.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21CAC0.c.o: OPT_FLAGS := -O2
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21CAC0.c.o: RETAIL_PRIMARY_FLAGS := -Wo,-no_const_in_reg,-nordstore
# Preserve immediate countdown addresses in the controller sampler.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6CEA0.c.o: RETAIL_PRIMARY_FLAGS := -Wo,-no_const_in_reg
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6CEA0.c.o: RETAIL_PAIRED_FUNCTION := func_1503FB40
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6CEA0.c.o: RETAIL_PAIR_FLAGS :=
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21D420.c.o: OPT_FLAGS := -O2
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21C4F0.c.o: OPT_FLAGS := -O2
# The query switch follows the 27-entry command table in this owner.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_48FD0.c.o: private RETAIL_RODATA_SYMBOL := jtbl_80096964
$(BUILD_DIR)/$(SRC_DIR)/game/generated_48FD0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-eeprom-request.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_48FD0.c.o: ../scripts/verify-eeprom-request.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CB3D0.c.o: private RETAIL_RODATA_SYMBOL := jtbl_8009F304
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CB3D0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-script-query-table.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CB3D0.c.o: ../scripts/verify-script-query-table.py

# Retail object for this slice was built without loop unrolling.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_LITERAL_UNITS := menu_particle_burst
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_LITERAL_menu_particle_burst := D_8009FD68
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_POOL_CHECK := ../scripts/verify_menu_burst_pool.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: $(SRC_DIR)/game/menu_particle_burst.c ../scripts/verify_menu_burst_pool.py
# Keep the existing owner and particle profile. Only the frame callback uses -O2.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_PRIMARY_FLAGS := -O2 -g3 -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private OPT_FLAGS :=
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_PAIRED_FUNCTION := func_150B6E3C
# Keep the slot table and its loop bound paired with their own low addends.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150B6D34
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_PAIR_FLAGS := -O2
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_BRANCH_FUNCTION := func_150B7B40
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: private RETAIL_BRANCH_FLAGS := $(RETAIL_PRIMARY_FLAGS) -Wo,-rege,7
# The two class 53 command tables share a pool at offsets 0 and 0x30.
$(BUILD_DIR)/$(SRC_DIR)/game_18D770.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A6A18_game
$(BUILD_DIR)/$(SRC_DIR)/game_36680.c.o: RETAIL_RODATA_SYMBOL := jtbl_80095B78_game
$(BUILD_DIR)/$(SRC_DIR)/game_3BA70.c.o: RETAIL_RODATA_SYMBOL := jtbl_800961D0_game
# Keep the joint spray model pointer live through the identity check.
$(BUILD_DIR)/$(SRC_DIR)/game_DBA60.c.o: private RETAIL_PAIRED_FUNCTION := func_150AE790
$(BUILD_DIR)/$(SRC_DIR)/game_DBA60.c.o: private RETAIL_PAIR_FLAGS := -Wo,-noprecolor
$(BUILD_DIR)/$(SRC_DIR)/game_DBA60.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_DBA60.c.o: RETAIL_RODATA_SYMBOL := D_8009F774
EFFECT_POOL_OBJECTS := $(addprefix $(BUILD_DIR)/$(SRC_DIR)/,game/generated_EEE70.c.o game/generated_F9430.c.o game/generated_10B7D0.c.o game/generated_100810.c.o game/generated_1104D0.c.o game/generated_1E6260.c.o game_2062D0.c.o)
$(EFFECT_POOL_OBJECTS): ../scripts/verify-game-effect-pools.py
$(EFFECT_POOL_OBJECTS): private RETAIL_EFFECT_POOL := 1
# Keep compiler float offsets relative to each retail constant pool.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EEE70.c.o: RETAIL_RODATA_SYMBOL := D_800A0210
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F9430.c.o: RETAIL_RODATA_SYMBOL := D_800A06C4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10B7D0.c.o: RETAIL_RODATA_SYMBOL := D_800A0D58
$(BUILD_DIR)/$(SRC_DIR)/game/generated_100810.c.o: RETAIL_RODATA_SYMBOL := D_800A09EC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1104D0.c.o: RETAIL_RODATA_SYMBOL := D_800A1048
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6260.c.o: RETAIL_RODATA_SYMBOL := D_800AA540
$(BUILD_DIR)/$(SRC_DIR)/game_2062D0.c.o: RETAIL_RODATA_SYMBOL := D_800AB488
$(BUILD_DIR)/$(SRC_DIR)/game/generated_157840.c.o: RETAIL_RODATA_SYMBOL := D_800A3678
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A6360.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A71F0_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B81D0.c.o: RETAIL_RODATA_SYMBOL := D_800A73E0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_61D10.c.o: RETAIL_RODATA_SYMBOL := D_80097D74
$(BUILD_DIR)/$(SRC_DIR)/game/generated_A9260.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009B4A0_game
# Mode 0 has a contiguous seven-float pool before the main region literals.
$(BUILD_DIR)/$(SRC_DIR)/game_39750.c.o: private RETAIL_LITERAL_UNITS := region_models
$(BUILD_DIR)/$(SRC_DIR)/game_39750.c.o: private RETAIL_LITERAL_region_models := D_80096120
$(BUILD_DIR)/$(SRC_DIR)/game_39750.c.o: $(SRC_DIR)/game/translation_units/region_models.c ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_39750.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_39750.c.o: RETAIL_RODATA_SYMBOL := D_8009616C
$(BUILD_DIR)/$(SRC_DIR)/game_30E90.c.o: RETAIL_RODATA_SYMBOL := D_800959D0
$(BUILD_DIR)/$(SRC_DIR)/game_30E90.c.o: OPT_FLAGS := -O2 -g3 -Wo,-noheurAB
$(BUILD_DIR)/$(SRC_DIR)/game_70200.c.o: RETAIL_RODATA_SYMBOL := jtbl_80098B98_game
$(BUILD_DIR)/$(SRC_DIR)/game_40490.c.o: RETAIL_RODATA_SYMBOL := jtbl_800965E4_game
# Keep the angular channel register schedule local to this callback.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_PAIRED_FUNCTION := func_1511B51C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
# Vertical motion reuses the two adjacent retail 0.05f literal slots.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_LITERAL_UNITS := scene_sound wave_surface angle_motion sliding_object
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_LITERAL_sliding_object := jtbl_800A3198_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A3004_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_LITERAL_angle_motion := jtbl_800A331C_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_LITERAL_wave_surface := D_800A3200
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: private RETAIL_LITERAL_scene_sound := jtbl_800A3218_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_142560.c.o: $(SRC_DIR)/game/scene_sound.c $(SRC_DIR)/game/wave_surface.c $(SRC_DIR)/game/angle_motion.c $(SRC_DIR)/game/sliding_object.c ../scripts/verify_angle_table.py ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: private RETAIL_LITERAL_UNITS := pending_action interaction_movement
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: private RETAIL_LITERAL_interaction_movement := D_80099868
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: private RETAIL_LITERAL_pending_action := jtbl_800996D8_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: $(SRC_DIR)/game/translation_units/pending_action.c $(SRC_DIR)/game/translation_units/interaction_movement.c ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_A9D90.c.o: private RETAIL_LITERAL_UNITS := actor_response
$(BUILD_DIR)/$(SRC_DIR)/game_A9D90.c.o: private RETAIL_LITERAL_actor_response := jtbl_8009B884_game
$(BUILD_DIR)/$(SRC_DIR)/game_A9D90.c.o: $(SRC_DIR)/game/translation_units/actor_response.c Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_ground_splashes := D_800A4618
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/ground_splashes.c include/game/height_result_71820.h
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_impact_burst := D_800A4634
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/impact_burst.c include/functions.h include/variables.h
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_impact_response := jtbl_800A4650_game
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/impact_response.c Makefile

$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_LITERAL_actor_defaults := D_8009962C
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_64120.c.o: private RETAIL_LITERAL_UNITS := mode_angle_pair
$(BUILD_DIR)/$(SRC_DIR)/game/generated_64120.c.o: $(SRC_DIR)/game/mode_angle_pair.c ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_64120.c.o: private RETAIL_LITERAL_mode_angle_pair := D_80098648
$(BUILD_DIR)/$(SRC_DIR)/game/generated_64120.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DC6B0.c.o: private RETAIL_LITERAL_UNITS := directed_model
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DC6B0.c.o: $(SRC_DIR)/game/directed_model.c ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DC6B0.c.o: private RETAIL_LITERAL_directed_model := D_8009F7D8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DC6B0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_LITERAL_UNITS := actor_visibility actor_defaults path_steering actor_boundary
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_LITERAL_actor_boundary := D_8009943C
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_LITERAL_path_steering := D_8009968C
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_LITERAL_actor_visibility := D_80099694
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: $(SRC_DIR)/game/actor_visibility.c $(SRC_DIR)/game/actor_boundary.c $(SRC_DIR)/game/actor_defaults.c $(SRC_DIR)/game/path_steering.c ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: RETAIL_RODATA_SYMBOL := D_800994E0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o: private RETAIL_LITERAL_UNITS := owner_position_effect
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o: private RETAIL_LITERAL_owner_position_effect := D_800A1BDC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o: $(SRC_DIR)/game/owner_position_effect.c include/game/owner_position_effect.h Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o: RETAIL_RODATA_SYMBOL := D_800A1B60
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150F78B4
# Preserve IDO HI16/LO16 pairing for fields sharing a base symbol.
# The final four bytes of game_2062D0 are section padding after func_151DC484.
$(BUILD_DIR)/$(SRC_DIR)/game_2062D0.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_2DF70.c.o: private RETAIL_SLOT_TAILS := func_15001A08=func_15001B08
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_SLOT_TAILS := func_1506D2E8=func_1506D4EC
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_LITERAL_DIR := $(SRC_DIR)/game
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_LITERAL_UNITS := script_effect_matrix13 script_effect_matrix9 actor_distance_scale
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_LITERAL_script_effect_matrix13 := D_80099E24
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_LITERAL_script_effect_matrix9 := D_80099EAC
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: include/game/script_effect_preset.h $(SRC_DIR)/game/script_effect_matrix13.c $(SRC_DIR)/game/script_effect_matrix9.c $(SRC_DIR)/game/actor_distance_scale.c
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_LITERAL_actor_distance_scale := D_8009A0E8
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1507515C func_150727F0
$(BUILD_DIR)/$(SRC_DIR)/game_83300.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150626EC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CD5A0.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150A019C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CDE80.c.o: RETAIL_RODATA_SYMBOL := D_8009F5A8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CDE80.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CDE80.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CDE80.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150A29C8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_215960.c.o: private RETAIL_ORDERED_FUNCTIONS := func_151EA15C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: private RETAIL_ORDERED_FUNCTIONS := func_15063C60
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20A3A0.c.o: private RETAIL_ORDERED_FUNCTIONS := func_151DCEF0 func_151DCFD8

$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o: RETAIL_RODATA_SYMBOL := jtbl_80099D54_game
# Transition particle step, the sole compact float in this slice.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C4DC0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009DF50_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DFBF0.c.o: RETAIL_RODATA_SYMBOL := D_8009FB5C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_3C740.c.o: RETAIL_RODATA_SYMBOL := D_80096250
$(BUILD_DIR)/$(SRC_DIR)/game/generated_197C20.c.o: RETAIL_RODATA_SYMBOL := D_800A6DBC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EC420.c.o: RETAIL_RODATA_SYMBOL := D_800A0110
$(BUILD_DIR)/$(SRC_DIR)/game_3DF10.c.o: RETAIL_RODATA_SYMBOL := D_800964A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A20A0.c.o: RETAIL_RODATA_SYMBOL := D_800A7174
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A20A0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A20A0.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A48C0.c.o: RETAIL_RODATA_SYMBOL := D_800A71C0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A5440.c.o: RETAIL_RODATA_SYMBOL := D_800A71E4
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_actor_point_burst := D_800A4950
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/actor_point_burst.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EEB10.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EEB10.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EEB10.c.o: private RETAIL_RODATA_SYMBOL := D_800A01F0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EEB10.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150C16C0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_77760.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_77760.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_77760.c.o: private RETAIL_RODATA_SYMBOL := D_800990A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_77760.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1504A2B0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20A290.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20A290.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20A290.c.o: private RETAIL_RODATA_SYMBOL := D_800AB558
$(BUILD_DIR)/$(SRC_DIR)/game_14FF90.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_14FF90.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_14FF90.c.o: private RETAIL_LITERAL_camera_target := D_800A352C
$(BUILD_DIR)/$(SRC_DIR)/game_14FF90.c.o: $(SRC_DIR)/game/translation_units/camera_target.c
$(BUILD_DIR)/$(SRC_DIR)/game_14FF90.c.o: private RETAIL_LITERAL_UNITS := camera_target
$(BUILD_DIR)/$(SRC_DIR)/game/generated_126F60.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_126F60.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_126F60.c.o: private RETAIL_LITERAL_resource_matrix := D_800A1DC0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_126F60.c.o: $(SRC_DIR)/game/resource_matrix.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_126F60.c.o: private RETAIL_LITERAL_UNITS := resource_matrix
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E34C0.c.o: RETAIL_RODATA_SYMBOL := D_800AA454
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E34C0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E34C0.c.o: ../scripts/verify-game-math-pools.py

$(BUILD_DIR)/$(SRC_DIR)/game/generated_E7970.c.o: RETAIL_RODATA_SYMBOL := D_8009FE30
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E7970.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E7970.c.o: ../scripts/verify-game-math-pools.py

$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6B40.c.o: RETAIL_RODATA_SYMBOL := D_800AA580
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6B40.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6B40.c.o: ../scripts/verify-game-math-pools.py

$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: private RETAIL_LITERAL_reversed_direction := D_800AA3D4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: $(SRC_DIR)/game/reversed_direction.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: private RETAIL_LITERAL_UNITS := reversed_direction reverse_effect_b
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: private RETAIL_LITERAL_reverse_effect_b := D_800AA3E8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E2180.c.o: $(SRC_DIR)/game/reverse_effect_b.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6B320.c.o: private RETAIL_LITERAL_UNITS := ground_collision
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6B320.c.o: private RETAIL_LITERAL_ground_collision := D_80098928
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6B320.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6B320.c.o: $(SRC_DIR)/game/ground_collision.c ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: RETAIL_RODATA_SYMBOL := D_800A9D8C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: private RETAIL_LITERAL_UNITS := reverse_effect_a
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: private RETAIL_LITERAL_reverse_effect_a := D_800A9DD4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: $(SRC_DIR)/game/reverse_effect_a.c ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CBE20.c.o: private RETAIL_LITERAL_UNITS := update_source_actor
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CBE20.c.o: private RETAIL_RODATA_SYMBOL := D_800A8CD4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CBE20.c.o: private RETAIL_LITERAL_update_source_actor := D_800A8CD8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CBE20.c.o: $(SRC_DIR)/game/update_source_actor.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CBE20.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CBE20.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: private RETAIL_LITERAL_UNITS := fixed_debug_packet alternate_debug_packet side_effect_ring
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: private RETAIL_LITERAL_side_effect_ring := D_800A8CF0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: $(SRC_DIR)/game/side_effect_ring.c include/game/side_effect_ring.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: private RETAIL_LITERAL_fixed_debug_packet := D_800A8D20
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: $(SRC_DIR)/game/fixed_debug_packet.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: private RETAIL_LITERAL_alternate_debug_packet := D_800A8D24
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: $(SRC_DIR)/game/alternate_debug_packet.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1CC440.c.o: include/game/debug_packet.h ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6260.c.o: private RETAIL_LITERAL_UNITS := timed_oscillation
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6260.c.o: private RETAIL_LITERAL_timed_oscillation := D_800AA564
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6260.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-timed-oscillation.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E6260.c.o: $(SRC_DIR)/game/timed_oscillation.c include/game/timed_oscillation.h ../scripts/verify-timed-oscillation.py
# The six-point constants bind separately. Burst constants begin at pool offset 0x0C.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12C1E0.c.o: private RETAIL_LITERAL_UNITS := six_point_trail
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12C1E0.c.o: private RETAIL_LITERAL_six_point_trail := D_800A2124
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12C1E0.c.o: $(SRC_DIR)/game/six_point_trail.c include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12C1E0.c.o: RETAIL_RODATA_SYMBOL := D_800A217C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10C170.c.o: RETAIL_RODATA_SYMBOL := D_800A0F04
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E8C10.c.o: RETAIL_RODATA_SYMBOL := D_8009FEFC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E8C10.c.o: private RETAIL_LITERAL_UNITS := actor_side_particle
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E8C10.c.o: private RETAIL_LITERAL_actor_side_particle := D_8009FEE4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E8C10.c.o: $(SRC_DIR)/game/actor_side_particle.c include/game/actor_emitter.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E0560.c.o: private RETAIL_LITERAL_UNITS := fixed_span_points
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E0560.c.o: private RETAIL_LITERAL_fixed_span_points := D_800AA3C8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E0560.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E0560.c.o: $(SRC_DIR)/game/fixed_span_points.c $(SRC_DIR)/game/owner_points.h ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E0560.c.o: RETAIL_RODATA_SYMBOL := D_800AA3B0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_108E90.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A0C40_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E4070.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009FD00_game
# Keep the double-buffered quad schedule local to this callback.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_13AE20.c.o: private RETAIL_PAIRED_FUNCTION := func_1510E120
$(BUILD_DIR)/$(SRC_DIR)/game/generated_13AE20.c.o: private RETAIL_PAIR_FLAGS := -Wo,-no_const_in_reg,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_13AE20.c.o: RETAIL_RODATA_SYMBOL := D_800A2D20
# Keep the actor trail schedule local to this callback.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_204660.c.o: private RETAIL_PAIRED_FUNCTION := func_151D7A38
$(BUILD_DIR)/$(SRC_DIR)/game/generated_204660.c.o: private RETAIL_PAIR_FLAGS := -Wo,-rege,5
$(BUILD_DIR)/$(SRC_DIR)/game/generated_68C70.c.o: private RETAIL_PAIRED_FUNCTION := func_1503CB98
$(BUILD_DIR)/$(SRC_DIR)/game/generated_68C70.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1570E0.c.o: RETAIL_RODATA_SYMBOL := D_800A3620
$(BUILD_DIR)/$(SRC_DIR)/game/generated_159940.c.o: RETAIL_RODATA_SYMBOL := D_800A36A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_15BD90.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A376C
# Bind the shadow projection constants at their original pool address.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: private RETAIL_LITERAL_UNITS := alternate_rotation
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: private RETAIL_LITERAL_alternate_rotation := D_8008D578
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: $(SRC_DIR)/game/alternate_rotation.c ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: RETAIL_RODATA_SYMBOL := D_800A7354
# Preserve the twelve-record effect loop without unrolling; all other owner bodies remain fixed.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: RETAIL_PAIRED_FUNCTION := func_15187978
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B1600.c.o: RETAIL_PAIR_FLAGS := -Wo,-loopunroll,0
# Owner-mode dispatch uses its preserved ten-entry retail switch table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A59AC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1514CA80
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: private RETAIL_LITERAL_UNITS := owner_mode paired_owner_effects extended_owner_packet
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: private RETAIL_LITERAL_paired_owner_effects := D_800A5DF8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: private RETAIL_LITERAL_extended_owner_packet := D_800A5E48
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: $(SRC_DIR)/game/paired_owner_effects.c $(SRC_DIR)/game/extended_owner_packet.c include/game/owner_packet.h ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: private RETAIL_LITERAL_owner_mode := jtbl_800A5E20
$(BUILD_DIR)/$(SRC_DIR)/game/generated_179F30.c.o: $(SRC_DIR)/game/owner_mode.c
# The attachment callback uses the original secondary effect scale.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_126F60.c.o: RETAIL_RODATA_SYMBOL := D_800A1D94
# Linked pair projection uses the original 381.0f radius literal.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_121A20.c.o: private RETAIL_LITERAL_UNITS := linked_emission
$(BUILD_DIR)/$(SRC_DIR)/game/generated_121A20.c.o: private RETAIL_LITERAL_linked_emission := D_800A1A70
$(BUILD_DIR)/$(SRC_DIR)/game/generated_121A20.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_121A20.c.o: $(SRC_DIR)/game/linked_emission.c include/linked_motion.h ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_121A20.c.o: RETAIL_RODATA_SYMBOL := D_800A1AA4
# The preset dispatcher and all seven callers share the range and return types.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_191C30.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A6B38_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_191C30.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_129EE0.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F4650.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_200930.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EC420.c.o: include/game/effect_preset.h include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EB020.c.o: include/structs.h
# Owner-record dispatch uses its preserved nine-entry retail switch table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B5370.c.o: RETAIL_RODATA_SYMBOL := D_800A7398
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B8F40.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1518BBF4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1104D0.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150E35DC
# Keep distinct HI16 pairs for the output array and its one-past-end address.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10ED10.c.o: private RETAIL_ORDERED_FUNCTIONS := func_150E1860
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B8F40.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A7410
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B21B0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009D970
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F21D0.c.o: private RETAIL_RODATA_SYMBOL := D_800A03F4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F21D0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F21D0.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_49D30.c.o: OPT_FLAGS := -O2 -g3 -Wo,-loopunroll,0
# Keep the record table and its one-past address paired across the HI16 carry.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C9EC0.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1509CB68
# Keep the two owner-table HI16 relocations paired with their own addends.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_182C30.c.o: private RETAIL_ORDERED_FUNCTIONS := func_15155FD4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_188F90.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1515C158
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C9EC0.c.o: OPT_FLAGS := -O2 -g3 -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C9EC0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009F0D4_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6A3D0.c.o: OPT_FLAGS := -O2 -g3 -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6E770.c.o: OPT_FLAGS := -O2 -g3 -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6E770.c.o: RETAIL_RODATA_SYMBOL := jtbl_80098AB0_game
# GLOBAL_ASM processing accepts optimization modes, not IDO's -Wo options.
# Keep loop unrolling disabled for the compiler when restoring targeting asm.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: OPT_FLAGS := -O2 -g3
B3020_NO_UNROLL_FLAG := -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: CFLAGS += $(B3020_NO_UNROLL_FLAG)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_3FC60.c.o: OPT_FLAGS := -O2
$(BUILD_DIR)/$(SRC_DIR)/game_21D5F0.c.o: OPT_FLAGS := -O3
$(BUILD_DIR)/$(SRC_DIR)/game/generated_siacs2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21C540.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_58F80.c.o: RETAIL_RODATA_SYMBOL := jtbl_80096DF8_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_58F80.c.o: private RETAIL_PAIRED_FUNCTION := func_1502EEF4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_58F80.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_5D2C0.c.o: RETAIL_RODATA_SYMBOL := jtbl_80096F40_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_61490.c.o: private RETAIL_PAIRED_FUNCTION := func_15034728
$(BUILD_DIR)/$(SRC_DIR)/game/generated_61490.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_61490.c.o: RETAIL_RODATA_SYMBOL := jtbl_80097C80_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_61490.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: RETAIL_RODATA_SYMBOL := jtbl_800997A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: private RETAIL_LITERAL_UNITS := object_setup_mode
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: private RETAIL_LITERAL_object_setup_mode := jtbl_8009CD54
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: $(SRC_DIR)/game/object_setup_mode.c ../scripts/verify-game-math-pools.py ../scripts/verify_angle_table.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: private RETAIL_ORDERED_FUNCTIONS := func_15084558
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: RETAIL_RODATA_SYMBOL := D_8009CC30
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: private RETAIL_PAIRED_FUNCTION := func_15083568
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AEB40.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BFCB0.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A8160_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: private RETAIL_LITERAL_UNITS := actor_trail_effect actor_trail_player_effect actor_reaction actor_preset
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: private RETAIL_LITERAL_actor_reaction := jtbl_800A82F0_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: private RETAIL_LITERAL_actor_preset := jtbl_800A84C0_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: private RETAIL_LITERAL_actor_trail_player_effect := jtbl_800A82D0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: private RETAIL_LITERAL_actor_trail_effect := jtbl_800A82BC_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: $(SRC_DIR)/game/actor_trail_effect.c $(SRC_DIR)/game/actor_trail_player_effect.c $(SRC_DIR)/game/actor_reaction.c $(SRC_DIR)/game/actor_preset.c include/structs.h include/game/actor_trail.h include/game/angular_trail.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C1150.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A8258_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DC6B0.c.o: RETAIL_RODATA_SYMBOL := D_8009F7B8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DDB60.c.o: RETAIL_RODATA_SYMBOL := D_8009F874
$(BUILD_DIR)/$(SRC_DIR)/game/generated_DF260.c.o: RETAIL_RODATA_SYMBOL := D_8009F8E0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_E2880.c.o: RETAIL_RODATA_SYMBOL := D_8009FC20
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BFDD0.c.o: RETAIL_RODATA_SYMBOL := D_800A8180
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F4650.c.o: private RETAIL_LITERAL_UNITS := marker_tint segment_child
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F4650.c.o: private RETAIL_LITERAL_segment_child := D_800AAC70
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F4650.c.o: private RETAIL_LITERAL_marker_tint := D_800AAEBC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F4650.c.o: $(SRC_DIR)/game/marker_tint.c $(SRC_DIR)/game/segment_child.c include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: private RETAIL_LITERAL_UNITS := ring_motion attachment_burst
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: private RETAIL_LITERAL_attachment_burst := D_800A1854
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: $(SRC_DIR)/game/attachment_burst.c include/game/attachment_position.h ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: private RETAIL_LITERAL_ring_motion := D_800A1828
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: $(SRC_DIR)/game/ring_motion.c $(SRC_DIR)/game/attachment_burst.c include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11C2B0.c.o: RETAIL_RODATA_SYMBOL := D_800A1878
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1199D0.c.o: RETAIL_RODATA_SYMBOL := D_800A1578
$(BUILD_DIR)/$(SRC_DIR)/game/generated_112F90.c.o: private RETAIL_RODATA_SYMBOL := D_800A1170
$(BUILD_DIR)/$(SRC_DIR)/game/generated_112F90.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_112F90.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o: private RETAIL_LITERAL_UNITS := resource_effect_pair
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o: private RETAIL_LITERAL_resource_effect_pair := D_800A14FC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o: $(SRC_DIR)/game/resource_effect_pair.c include/game/resource_effect_pair.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1188E0.c.o: RETAIL_RODATA_SYMBOL := D_800A14EC
# Each moving particle callback binds its 0.2f literal to its own retail word.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_117490.c.o: RETAIL_RODATA_SYMBOL := D_800A143C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D6E80.c.o: RETAIL_RODATA_SYMBOL := D_800A8FF4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F3270.c.o: RETAIL_RODATA_SYMBOL := D_800A041C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F3BA0.c.o: RETAIL_RODATA_SYMBOL := D_800A045C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: private RETAIL_LITERAL_UNITS := child_emission weighted_event weighted_emitter point_particle
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: private RETAIL_LITERAL_point_particle := D_800A1374
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: private RETAIL_LITERAL_weighted_emitter := D_800A1384
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: private RETAIL_LITERAL_weighted_event := D_800A13B8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: private RETAIL_LITERAL_child_emission := D_800A1390
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: $(SRC_DIR)/game/weighted_event.c $(SRC_DIR)/game/weighted_emitter.c $(SRC_DIR)/game/point_particle.c ../scripts/verify-game-math-pools.py $(SRC_DIR)/game/child_emission.c include/game/event_payload.h include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_113D60.c.o: RETAIL_RODATA_SYMBOL := D_800A1350
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B8B60.c.o: RETAIL_RODATA_SYMBOL := D_800A7400
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EE710.c.o: RETAIL_RODATA_SYMBOL := D_800A01D0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10E240.c.o: RETAIL_RODATA_SYMBOL := D_800A1014
# Preserve the trail RNG multiply by zero and the retail floating-point lifetimes.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1028F0.c.o: RETAIL_PAIRED_FUNCTION := func_150D6730
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1028F0.c.o: RETAIL_PAIR_FLAGS := -Wo,-strictIEEE -Wo,-no_const_in_reg
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1028F0.c.o: RETAIL_RODATA_SYMBOL := D_800A0A3C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1DD500.c.o: RETAIL_RODATA_SYMBOL := D_800AA300
# Distance fade uses its preserved near/far literal pair.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10CD70.c.o: RETAIL_RODATA_SYMBOL := D_800A0FD0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10CD70.c.o: Makefile
# Paired child effects share the 1511.0f extent literal.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1228D0.c.o: RETAIL_RODATA_SYMBOL := D_800A1B50
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1228D0.c.o: private RETAIL_LITERAL_UNITS := surface_effect
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1228D0.c.o: private RETAIL_LITERAL_surface_effect := D_800A1B74
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1228D0.c.o: $(SRC_DIR)/game/surface_effect.c ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1228D0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124260.c.o: RETAIL_RODATA_SYMBOL := D_800A1BB0
# Fractional points use their two original adjacent coefficient literals.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_133190.c.o: RETAIL_RODATA_SYMBOL := D_800A2420
$(BUILD_DIR)/$(SRC_DIR)/game/generated_135D00.c.o: RETAIL_RODATA_SYMBOL := D_800A24A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_135D00.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_135D00.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_135780.c.o: RETAIL_RODATA_SYMBOL := D_800A2450
$(BUILD_DIR)/$(SRC_DIR)/game/generated_138520.c.o: private RETAIL_LITERAL_UNITS := viewport_renderer
$(BUILD_DIR)/$(SRC_DIR)/game/generated_138520.c.o: private RETAIL_LITERAL_viewport_renderer := jtbl_800A2C2C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_138520.c.o: $(SRC_DIR)/game/viewport_renderer.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_138520.c.o: RETAIL_RODATA_SYMBOL := D_800A2CC0
# Keep the linked actor's descriptor and matrix paths separate.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12FDD0.c.o: private RETAIL_BRANCH_FUNCTION := func_15102D90
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12FDD0.c.o: private RETAIL_BRANCH_FLAGS := -Wab,-noxbb

# Keep the resource sweep's retail frame and both call delay slots.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_13D350.c.o: private RETAIL_BRANCH_FUNCTION := func_15114A1C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_13D350.c.o: private RETAIL_BRANCH_FLAGS := -Wo,-no_r23,-noprecolor
$(BUILD_DIR)/$(SRC_DIR)/game/generated_13D350.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A2E00_game
# The map emitter and constructor share the same packet ABI.
$(BUILD_DIR)/$(SRC_DIR)/game_131F30.c.o: RETAIL_RODATA_SYMBOL := D_800A23F4
$(BUILD_DIR)/$(SRC_DIR)/game_131F30.c.o: RETAIL_EFFECT_POOL := 1
$(BUILD_DIR)/$(SRC_DIR)/game_131F30.c.o: ../scripts/verify-game-effect-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_131F30.c.o $(BUILD_DIR)/$(SRC_DIR)/game/generated_133190.c.o: include/game/map_trail.h
$(BUILD_DIR)/$(SRC_DIR)/game_981E0.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1048D0.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: include/game/actor_launch.h include/structs.h
# Actor-choice switch retains its original nine-entry pool.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_173D40.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A56E4_game
# Transition burst uses its six existing retail motion constants.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FA360.c.o: RETAIL_RODATA_SYMBOL := D_800A0760
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FC5F0.c.o: RETAIL_RODATA_SYMBOL := D_800A0860
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FC5F0.c.o: private RETAIL_LITERAL_UNITS := surface_emitter
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FC5F0.c.o: private RETAIL_LITERAL_surface_emitter := D_800A0848
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FC5F0.c.o: $(SRC_DIR)/game/surface_emitter.c
# Table debris emits its original three motion literals at one fixed anchor.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19E040.c.o: RETAIL_RODATA_SYMBOL := D_800A6F94
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19E040.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19E040.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1AC2F0.c.o: RETAIL_RODATA_SYMBOL := D_800A7280
# The preset classifiers use four contiguous original jump tables.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_175250.c.o: private RETAIL_PAIRED_FUNCTION := func_15147EB8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_175250.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_LITERAL_UNITS := semicircle_spray
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_LITERAL_semicircle_spray := D_800A7450
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: $(SRC_DIR)/game/semicircle_spray.c ../scripts/verify-game-math-pools.py include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_PAIRED_FUNCTION := func_151918BC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_BRANCH_FUNCTION := func_151904BC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: private RETAIL_BRANCH_FLAGS := -Wab,-no_branch_target
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BA1D0.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A7B7C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C0B10.c.o: private RETAIL_PAIRED_FUNCTION := func_15193660
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C0B10.c.o: private RETAIL_PAIR_FLAGS := -Wo,-noprecolor
# Selector point transform uses its preserved six-way retail jump table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11F780.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A192C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11FF10.c.o: RETAIL_RODATA_SYMBOL := D_800A196C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_14EE80.c.o: RETAIL_RODATA_SYMBOL := D_800A3420
$(BUILD_DIR)/$(SRC_DIR)/game/generated_11F780.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19E040.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_209B50.c.o: RETAIL_RODATA_SYMBOL := D_800AB528
# The primary object starts its initialized data at the chapter selector state.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: private RETAIL_DATA_SYMBOL := D_8008FF24
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: private RETAIL_ORDERED_FUNCTIONS := func_151DD9E4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: private RETAIL_LITERAL_UNITS := settings_menu chapter_settings_save
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: private RETAIL_LITERAL_chapter_settings_save := jtbl_800AB9BC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: private RETAIL_LITERAL_settings_menu := jtbl_800AB9EC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: $(SRC_DIR)/game/settings_menu.c $(SRC_DIR)/game/chapter_settings_save.c Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: RETAIL_RODATA_SYMBOL := jtbl_800AB960_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: RETAIL_PAIRED_FUNCTION := func_151E1744
$(BUILD_DIR)/$(SRC_DIR)/game/generated_20AE20.c.o: RETAIL_PAIR_FLAGS := -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game_33990.c.o: RETAIL_RODATA_SYMBOL := jtbl_80095A00_game
$(BUILD_DIR)/$(SRC_DIR)/game/entrypoint.c.o: RETAIL_RODATA_SYMBOL := jtbl_80095A30_game
$(BUILD_DIR)/$(SRC_DIR)/game_433F0.c.o: RETAIL_RODATA_SYMBOL := jtbl_800966C0_game
$(BUILD_DIR)/$(SRC_DIR)/game_A9D90.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009B690_game
# Use the floating constant profile only for the quad basis builder.
$(BUILD_DIR)/$(SRC_DIR)/game_169510.c.o: private QUAD_BASIS := -Wo,-no_const_in_reg
$(BUILD_DIR)/$(SRC_DIR)/game_169510.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_169510.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A5188_game
# Actor classification emits the original two-table pool at one fixed anchor.
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_LITERAL_wrap_radians := D_800A56A4
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: $(SRC_DIR)/game/translation_units/wrap_radians.c
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_LITERAL_world_bounds := D_800A56C4
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: $(SRC_DIR)/game/translation_units/world_bounds.c
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_LITERAL_UNITS := texture_resolver output_mode secondary_output wrap_radians world_bounds
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_LITERAL_texture_resolver := jtbl_800A562C_game
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_LITERAL_output_mode := jtbl_800A5648_game
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: private RETAIL_LITERAL_secondary_output := jtbl_800A565C_game
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: include/game/texture_source.h $(SRC_DIR)/game/translation_units/texture_resolver.c $(SRC_DIR)/game/translation_units/output_mode.c $(SRC_DIR)/game/translation_units/secondary_output.c
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A5218_game
$(BUILD_DIR)/$(SRC_DIR)/game_16EE20.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/libultra/gu/mtxutil2.c.o: OPT_FLAGS := -O3
$(BUILD_DIR)/$(SRC_DIR)/libultra/gu/guNormalize.c.o: OPT_FLAGS := -O3
$(BUILD_DIR)/$(SRC_DIR)/libultra/gu/guMtxIdentF.c.o: OPT_FLAGS := -O3
$(BUILD_DIR)/$(SRC_DIR)/game/generated_pfsinit2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21CAF0.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21CCB0.c.o: OPT_FLAGS := -O3
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21CE70.c.o: OPT_FLAGS := -O1
# func_160021FC's SDK-style switch emits the retail _Putfld jump table.
$(BUILD_DIR)/$(SRC_DIR)/debugger_257350.c.o: RETAIL_RODATA_SYMBOL := D_1600487C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contreaddata2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_sirawdma2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_gettime2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contpfs2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pfschecker2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pfsisplug2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/audio/func_151F27E0.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/audio/func_151F2890.c.o: OPT_FLAGS := -O1

# Bind the print conversion switch to the Init jump table.
$(BUILD_DIR)/$(SRC_DIR)/init_2070.c.o: private RETAIL_RODATA_SYMBOL := jtbl_8002BFA4_init

# Keep the BSS clear loop's address and cursor allocation local to this leaf.
$(BUILD_DIR)/$(SRC_DIR)/init_1420.c.o: private RETAIL_PAIRED_FUNCTION := func_10001420
$(BUILD_DIR)/$(SRC_DIR)/init_1420.c.o: private RETAIL_PAIR_FLAGS := -Wo,-no_const_in_reg,-nordstore

# __osDevMgrMain's message switch emits the retail device-manager jump table.
$(BUILD_DIR)/$(SRC_DIR)/init_2E50.c.o: RETAIL_RODATA_SYMBOL := jtbl_8002C080_init

# func_100049E0's message switch emits the retail scheduler jump table.
$(BUILD_DIR)/$(SRC_DIR)/init_49E0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8002C0A0_init

# func_10012020's mode switch emits the retail audio-environment jump table.
$(BUILD_DIR)/$(SRC_DIR)/init_11FA0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8002C410_init

$(BUILD_DIR)/$(SRC_DIR)/libultra/audio/%.o: OPT_FLAGS := -g

# __n_CSPHandleNextSeqEvent's switch emits the retail sequence-event jump table.
$(BUILD_DIR)/$(SRC_DIR)/libultra/audio/n_csplayer.c.o: RETAIL_RODATA_SYMBOL := jtbl_8002C460_init
$(BUILD_DIR)/$(SRC_DIR)/libultra/audio/n_csplayer.c.o: Makefile

# TODO: blindly move all of this into libultra/audio
$(BUILD_DIR)/$(SRC_DIR)/init_17F10.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_17F80.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_19B50.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_1AAE0.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_1C060.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_1E480.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_1E4A0.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_1E530.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_1E530.c.o: RETAIL_RODATA_SYMBOL := D_8002C7A0
$(BUILD_DIR)/$(SRC_DIR)/init_1FB40.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_20000.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_20000.c.o: RETAIL_RODATA_SYMBOL := jtbl_8002C7D0_init
$(BUILD_DIR)/$(SRC_DIR)/init_210C0.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_214F0.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_22040.c.o: OPT_FLAGS := -g
$(BUILD_DIR)/$(SRC_DIR)/init_22460.c.o: OPT_FLAGS := -g


$(BUILD_DIR)/$(SRC_DIR)/libultra/io/ai.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/aigetstat.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/aisetfreq.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/epirawdma.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pirawdma.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/sp.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/si.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/spsetpc.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/vigetcurrframebuf.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/vigetnextframebuf.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pigetcmdq.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pigetstat.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pigettype.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/pirawread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/siacs.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/sirawdma.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/sprawread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/sprawwrite.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/sprawdma.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/spgetstat.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/spsetstat.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/sptaskyielded.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/viblack.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/visetevent.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/visetmode.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/io/viswapbuf.c.o: OPT_FLAGS := -O1

$(BUILD_DIR)/$(SRC_DIR)/libultra/os/createmesgqueue.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/destroythread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/gettime.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/jammesg.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/piacs.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/recvmesg.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/sendmesg.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/seteventmesg.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/settimer.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/setthreadpri.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/startthread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/stopthread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/thread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/timerintr.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/virtualtophysical.c.o: OPT_FLAGS := -O1

# Stock libultra slices are compiled with the SDK's default -O1 profile.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_controller.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contpfs.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contramread.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contramread2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contramwrite.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contramwrite2.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_contreaddata.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_crc.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_pfschecker.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_pfsinit.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_pfsisplug.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_pidma.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_sethwinterrupt.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_leointerrupt.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_leodiskinit.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_vi.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_viswapcontext.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/game/generated_21C4F0.c.o: OPT_FLAGS := -O1

$(BUILD_DIR)/$(SRC_DIR)/libultra/libc/string.c.o: OPT_FLAGS := -O2
$(BUILD_DIR)/$(SRC_DIR)/libultra/libc/ldiv.c.o: OPT_FLAGS := -O2
$(BUILD_DIR)/$(SRC_DIR)/libultra/libc/lldiv.c.o: OPT_FLAGS := -O2

# These compiler-support routines are native 64-bit MIPS operations in retail.
$(BUILD_DIR)/$(SRC_DIR)/libultra/libc/__ull_rshift.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/libc/__ull_rshift.c.o: MIPSBIT := -mips3 -o32

$(BUILD_DIR)/$(SRC_DIR)/libultra/os/getthreadpri.c.o: OPT_FLAGS := -O1
$(BUILD_DIR)/$(SRC_DIR)/libultra/os/initialize.c.o: OPT_FLAGS := -O1

$(BUILD_DIR)/$(SRC_DIR)/init_3920.c.o: OPT_FLAGS := -O2

# Schedule the last diagonal store in the return delay slot. The fixed
# identity matrix also needs MIPS III for its eight doubleword clears.
$(BUILD_DIR)/$(SRC_DIR)/game_D5030.c.o: OPT_FLAGS := -O2 -Wo,-nordstore
$(BUILD_DIR)/$(SRC_DIR)/game_D5030.c.o: MIPSBIT := -mips3 -o32
$(BUILD_DIR)/$(SRC_DIR)/game_D5250.c.o: OPT_FLAGS := -O2

# This fixed-matrix leaf uses retail's eight 64-bit zero stores.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_D50C0.c.o: MIPSBIT := -mips3

# This fixed-translation leaf uses retail's eight 64-bit zero stores.
$(BUILD_DIR)/$(SRC_DIR)/game_D51B0.c.o: MIPSBIT := -mips3

# uses native 64-bit ops (func_150ADA20's PRNG step) - needs MIPS III, not
# the project-wide default MIPS II, or IDO emits __ll_lshift/__ull_rshift
# software-emulation calls instead of dsll/dsrl/daddiu/ld/sd.
$(BUILD_DIR)/$(SRC_DIR)/game_DAE50.c.o: MIPSBIT := -mips3

# Retail init_B1B0 keeps its short table loops rolled.
$(BUILD_DIR)/$(SRC_DIR)/init_B1B0.c.o: CFLAGS += -Wo,-loopunroll,0

# $(BUILD_DIR)/$(SRC_DIR)/game_14FF90.o: OPT_FLAGS := -O3

### Non-matching
ifeq ($(NON_MATCHING),1)
VERIFY :=
else
VERIFY := verify
endif

### Targets

default: all

all: dirs $(TARGET).bin $(VERIFY)

dirs:
	$(foreach dir,$(SRC_DIRS) $(ASM_DIRS) $(BIN_DIRS) ,$(shell mkdir -p build/$(dir)))

clean:
	rm -rf build

really-clean: clean
	rm -rf asm
	rm -rf bin
	rm -rf assets
	rm -rf $(BASENAME).*.ok
	rm -f *auto.txt
	rm -rf conker.us.bin conker.eu.bin conker.ects.bin conker.debug.bin

extract: $(BUILD_DIR)/splat

# sanity check base bin
check: $(BASENAME).$(VERSION).ok

# check built bin
verify: $(TARGET).ok

progress: $(VERIFY) progress.csv

# Byte-matching progress: how many C-converted functions compile to the
# exact retail bytes (progress.csv only counts conversion to C). Compares
# the linked ELF per function symbol against the pristine code image, so
# it works even while the rebuilt binary has layout drift. Use
# LIST=1 to print every non-exact function, smallest diff first.
match-progress: $(VERIFY) progress.csv $(TARGET).elf
	$(PYTHON) ../tools/match_progress.py progress.csv $(TARGET).elf \
		$(BASENAME).$(VERSION).bin --version $(VERSION) \
		--objdump $(CROSS)objdump $(if $(LIST),--list)

# replace original binaries
replace: $(VERIFY) $(TARGET).header.bin $(TARGET).boot.bin $(TARGET).init.bin $(TARGET_GAME_BIN) $(TARGET).debugger.bin
	cp $(TARGET).header.bin ../assets/header.$(VERSION).bin
	cp $(TARGET).boot.bin ../assets/boot.$(VERSION).bin
	cp $(TARGET).init.bin ../assets/init.$(VERSION).bin
	cp $(TARGET).debugger.bin ../assets/debugger.$(VERSION).bin
	cp $(TARGET_GAME_BIN) $(TARGET_ROOT_GAME_BIN)


### Recipes

$(BUILD_DIR)/$(LD_SCRIPT): $(LD_SCRIPT) $(BASENAME).$(VERSION).yaml ../tools/patch_generated_slice_ld.py $(O_FILES)
	$(CPP) -P -DBUILD_DIR=$(BUILD_DIR) -o $@ $<
	$(PYTHON) ../tools/patch_generated_slice_ld.py $@ $(VERSION)

$(TARGET).elf: $(O_FILES) $(BUILD_DIR)/$(LD_SCRIPT) $(GLOBAL_ASM_O_FILES)
	$(LD) $(LDFLAGS) -o $@

ifndef PERMUTER
$(UNPADDED_GLOBAL_ASM_O_FILES): $(BUILD_DIR)/%.c.o: %.c include/variables.h include/structs.h include/functions.h
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(LOOP_UNROLL) $(MIPSBIT) -o $@ $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@ \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc

ifeq ($(VERSION),us)
# Keep the HUD growth loop rolled without changing its neighbors.
$(BUILD_DIR)/$(SRC_DIR)/game_BC510.c.o: private HUD_UPDATE := -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game_BC510.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009DD4C_game
$(BUILD_DIR)/$(SRC_DIR)/game_BC510.c.o: Makefile $(SRC_DIR)/game/translation_units/hud_sprites.c include/game/hud_sprite.h
# Preserve the default profile for neighbors of the state 1 actor update.
$(BUILD_DIR)/$(SRC_DIR)/game_77AD0.c.o: \
		$(SRC_DIR)/game_77AD0.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py \
		retail_word_patches.us.csv include/variables.h include/structs.h include/functions.h \
		$(wildcard asm/nonmatchings/game_77AD0/*.s) Makefile
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(LOOP_UNROLL) $(MIPSBIT) -o $@.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Olimit 5000 -o $@.actor.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.actor.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	# Keep the input and swimming schedules separate from the actor dispatcher.
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(LOOP_UNROLL) -Wo,-noprecolor,-nordstore $(MIPSBIT) -o $@.input.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.input.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_77AD0 $@.padded.s \
		--word-patches retail_word_patches.us.csv --function-object func_1504B0FC=$@.input.compact \
		--function-object func_1504BE2C=$@.input.compact \
		--function-object func_1504CB98=$@.actor.compact
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.actor.compact $@.input.compact $@.padded.s

$(RETAIL_PAD_GLOBAL_ASM_O_FILES): $(BUILD_DIR)/%.c.o: %.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv include/variables.h include/structs.h include/functions.h
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(LOOP_UNROLL) $(MIPSBIT) -o $@.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(if $(RETAIL_LITERAL_UNITS),$(foreach unit,$(RETAIL_LITERAL_UNITS),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.$(unit).compact $(SRC_DIR)/game/$(unit).c &&) :)
	$(if $(RETAIL_POOL_CHECK),$(PYTHON) ../tools/$(RETAIL_POOL_CHECK) $@.compact $(literal_objects))
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) $(basename $(notdir $<)) $@.padded.s --word-patches retail_word_patches.us.csv $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL)) $(foreach fn,$(RETAIL_ORDERED_FUNCTIONS),--preserve-relocation-order $(fn)) $(foreach pair,$(RETAIL_SLOT_TAILS),--slot-tail $(pair)) $(literal_objects)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s $(foreach unit,$(RETAIL_LITERAL_UNITS),$@.$(unit).compact)
endif
endif

ifeq ($(VERSION),us)
.SECONDEXPANSION:
# Keep the point-color shader loops intact. Share the normal-unroll pass between light selection and replay.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: private RETAIL_LITERAL_UNITS := matrix_fixed matrix_integer
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: private RETAIL_LITERAL_matrix_fixed := D_800A6520
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: $(SRC_DIR)/game/matrix_fixed.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: private RETAIL_LITERAL_matrix_integer := D_800A6524
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: $(SRC_DIR)/game/matrix_integer.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: RETAIL_PRIMARY_FLAGS := -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_18A8F0.c.o: RETAIL_UNROLLED_FUNCTIONS := func_1515D914 func_1515E544

# Verify the retained 48-byte literal pool and complete record-renderer owner before padding.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_185560.c.o: private RETAIL_LITERAL_UNITS := paired_oscillations
$(BUILD_DIR)/$(SRC_DIR)/game/generated_185560.c.o: private RETAIL_LITERAL_paired_oscillations := D_800A6414
$(BUILD_DIR)/$(SRC_DIR)/game/generated_185560.c.o: $(SRC_DIR)/game/paired_oscillations.c include/game/oscillation.h include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_185560.c.o: RETAIL_POOL_CHECK := check_record_display_list_renderer_151582c8_pool.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_185560.c.o: ../tools/check_record_display_list_renderer_151582c8_pool.py ../tools/experiments/game_record_display_list_renderer_151582c8_manifest.json

# Verify both emitters' thirteen immutable literals and complete owner before padding.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_188440.c.o: RETAIL_POOL_CHECK := check_accumulator_burst_1515b21c_pool.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_188440.c.o: ../tools/check_accumulator_burst_1515b21c_pool.py ../tools/experiments/game_accumulator_burst_1515b21c_manifest.json

# Verify the projected bounds literal and complete owner before retaining retail data.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FB600.c.o: RETAIL_RODATA_SYMBOL := D_800A0800
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FB600.c.o: RETAIL_POOL_CHECK := check_framebuffer_bounds_150ce200_pool.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_FB600.c.o: ../tools/check_framebuffer_bounds_150ce200_pool.py ../tools/experiments/game_framebuffer_bounds_150ce200_pool_manifest.json

# Retain the visibility decoder loop export inside its complete C owner.
# The ray tracer shares one frame across its eight internal jump targets.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_D86A0.c.o: RETAIL_INTERNAL_LABELS := \
    --internal-label func_150ACB28=func_150AC9C0+0x168 \
    --internal-label func_150ACB50=func_150AC9C0+0x190 \
    --internal-label func_150ACBD8=func_150AC9C0+0x218 \
    --internal-label func_150ACBF8=func_150AC9C0+0x238 \
    --internal-label func_150ACE08=func_150AC9C0+0x448 \
    --internal-label func_150ACEC4=func_150AC9C0+0x504 \
    --internal-label func_150AD264=func_150AC9C0+0x8A4 \
    --internal-label func_150AD2F4=func_150AC9C0+0x934

# Keep the wave branches and lookup continuations in their enclosing functions.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_D4450.c.o: RETAIL_INTERNAL_LABELS := \
    --internal-label func_150A7068=func_150A6FA0+0xC8 \
    --internal-label func_150A7080=func_150A6FA0+0xE0 \
    --internal-label func_150A717C=func_150A70C0+0xBC \
    --internal-label func_150A72B4=func_150A71C8+0xEC \
    --internal-label func_150A745C=func_150A7360+0xFC \
    --internal-label func_150A74CC=func_150A7360+0x16C \
    --internal-label D_150A75BC=func_150A751C+0xA0 \
    --internal-label D_150A75F0=func_150A751C+0xD4 \
    --internal-label D_150A760C=func_150A751C+0xF0 \
    --internal-label D_150A7624=func_150A751C+0x108 \
    --internal-label D_150A763C=func_150A751C+0x120 \
    --internal-label D_150A7654=func_150A751C+0x138 \
    --internal-label func_150A769C=func_150A751C+0x180
# Keep the visibility decoder and prefix tree branches in their enclosing functions.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_45880.c.o: RETAIL_INTERNAL_LABELS := \
    --internal-label func_15018470=func_150183D0+0xA0 \
    --internal-label func_150184B8=func_150183D0+0xE8 \
    --internal-label func_150185D4=func_15018500+0xD4 \
    --internal-label func_1501863C=func_15018500+0x13C \
    --internal-label func_150186A0=func_15018500+0x1A0 \
    --internal-label func_150186B0=func_15018500+0x1B0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_D3040.c.o: RETAIL_INTERNAL_LABELS := --internal-label func_150A67D0=func_150A6760+0x70 \
    --internal-label func_150A5C88=func_150A5B90+0xF8 \
    --internal-label func_150A5FA4=func_150A5E44+0x160 \
    --internal-label func_150A60C4=func_150A5E44+0x280

# Keep impact constants local to the scatter loop without changing neighboring functions.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: RETAIL_PAIRED_FUNCTION := func_151AECA0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D92F0.c.o: RETAIL_PAIR_FLAGS := -Wo,-no_const_in_reg

# Limit the saved registers for the larger impact scatter without changing its neighbors.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1DD500.c.o: RETAIL_PAIRED_FUNCTION := func_151B03B8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1DD500.c.o: RETAIL_PAIR_FLAGS := -Wo,-rege,6

# Limit the trigger scan's register profile to its own function.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CDE80.c.o: RETAIL_PAIRED_FUNCTION := func_150A11C4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CDE80.c.o: RETAIL_PAIR_FLAGS := -Wo,-rege,7

$(BUILD_DIR)/$(SRC_DIR)/game/generated_D3D10.c.o: RETAIL_INTERNAL_LABELS := --internal-label func_150A6A5C=func_150A6860+0x1FC \
    --internal-label func_150A6E3C=func_150A6860+0x5DC \
    --internal-label func_150A6F2C=func_150A6860+0x6CC

# Original assembly bodies in generated slices still need retail function padding.
$(GLOBAL_ASM_GENERATED_SLICE_O_FILES): $(BUILD_DIR)/$(SRC_DIR)/game/generated_%.c.o: \
		$(SRC_DIR)/game/generated_%.c $$(call generated_slice_asm,$$*) $$(wildcard asm/nonmatchings/generated_$$*/*.s) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(CC) -c -32 $(CFLAGS) $(RETAIL_PRIMARY_FLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $(BUILD_DIR)/$<
	$(if $(RETAIL_UNROLLED_FUNCTIONS),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.unrolled.compact $(BUILD_DIR)/$<)
	$(if $(RETAIL_PAIRED_FUNCTION),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(RETAIL_PAIR_FLAGS) $(MIPSBIT) -o $@.paired.compact $(BUILD_DIR)/$<)
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(if $(RETAIL_POOL_CHECK),$(PYTHON) ../tools/$(RETAIL_POOL_CHECK) $@.compact)
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,$*) $@.padded.s --word-patches retail_word_patches.us.csv --filename $(basename $(notdir $<)) $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL)) $(RETAIL_INTERNAL_LABELS) $(foreach fn,$(RETAIL_UNROLLED_FUNCTIONS),--function-object $(fn)=$@.unrolled.compact) $(if $(RETAIL_PAIRED_FUNCTION),--function-object $(RETAIL_PAIRED_FUNCTION)=$@.paired.compact)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s $(if $(RETAIL_UNROLLED_FUNCTIONS),$@.unrolled.compact) $(if $(RETAIL_PAIRED_FUNCTION),$@.paired.compact)

# This owner's three float literals share one pinned 12-byte retail pool.
# Verify the compact pool before rebinding it; discard compiler alignment only.
ifeq ($(VERSION),us)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_108320.c.o: $(SRC_DIR)/game/generated_108320.c asm/108320.s ../tools/check_bouncing_effect_150db114_pool.py ../tools/experiments/game_bouncing_effect_150db114_manifest.json ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../tools/check_bouncing_effect_150db114_pool.py $@.compact --bind-assembly $@.bound.s
	$(AS) $(ASFLAGS) -o $@.bound.compact $@.bound.s
	$(PYTHON) ../tools/pad_generated_object.py $@.bound.compact asm/108320.s $@.s --word-patches retail_word_patches.us.csv --filename generated_108320
	$(AS) $(ASFLAGS) -o $@ $@.s
	$(RM) $@.compact $@.s $@.bound.compact $@.bound.s
endif

# This rate-driven emitter has one verified 0.01f literal and twelve zero alignment bytes.
# Bind only after checking the complete compact owner, ABI stub, pool and relocations.
ifeq ($(VERSION),us)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_116D40.c.o: $(SRC_DIR)/game/generated_116D40.c asm/116D40.s include/structs.h ../tools/check_rate_driven_emitter_150e9e34_pool.py ../tools/experiments/game_rate_driven_emitter_150e9e34_manifest.json ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../tools/check_rate_driven_emitter_150e9e34_pool.py $@.compact --bind-assembly $@.bound.s
	$(AS) $(ASFLAGS) -o $@.bound.compact $@.bound.s
	$(PYTHON) ../tools/pad_generated_object.py $@.bound.compact asm/116D40.s $@.padded.s --word-patches retail_word_patches.us.csv --filename generated_116D40
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	$(RM) $@.compact $@.padded.s $@.bound.compact $@.bound.s
endif

# This actor/ring callback has one verified 2500.0f literal and twelve zero alignment bytes.
# Bind only after checking the complete compact owner, all functions, pool and relocations.
ifeq ($(VERSION),us)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1C2C60.c.o: $(SRC_DIR)/game/generated_1C2C60.c asm/1C2C60.s include/structs.h ../tools/check_actor_ring_proximity_151987cc_pool.py ../tools/experiments/game_actor_ring_proximity_151987cc_manifest.json game_flamethrower_15198570_owner.json ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Wo,-nordstore -o $@.scan.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Wo,-noprecolor -o $@.preset.compact $<
	$(PYTHON) ../tools/check_actor_ring_proximity_151987cc_pool.py $@.compact --bind-assembly $@.bound.s --owner-manifest game_flamethrower_15198570_owner.json
	$(AS) $(ASFLAGS) -o $@.bound.compact $@.bound.s
	$(PYTHON) ../tools/pad_generated_object.py $@.bound.compact asm/1C2C60.s $@.padded.s --word-patches retail_word_patches.us.csv --filename generated_1C2C60 --function-object func_15195868=$@.scan.compact --function-object func_15196438=$@.preset.compact
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	$(RM) $@.compact $@.scan.compact $@.preset.compact $@.padded.s $@.bound.compact $@.bound.s
endif

# Rotate UV pairs two at a time. Keep the slot builder on its original profile.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C1D70.c.o: RETAIL_PAIRED_FUNCTION := func_15094AB8

RETAIL_PAIR_FLAGS := -Wo,-loopunroll,2

# Keep both neighboring camera helpers on their normal compiler profile.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_156160.c.o: RETAIL_PAIRED_FUNCTION := func_15128CB0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_156160.c.o: RETAIL_PAIR_FLAGS := -Wo,-rege,5

# Keep separate alpha-cache address pairs in the piece renderer.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A7260.c.o: RETAIL_PAIRED_FUNCTION := func_1517A3A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A7260.c.o: RETAIL_PAIR_FLAGS := -Wo,-no_const_in_reg

# Disable redundant-store optimization only for the grid and command text routines.
$(BUILD_DIR)/$(SRC_DIR)/game_16DC80.c.o: private RETAIL_RODATA_SYMBOL := D_800A51F8
$(BUILD_DIR)/$(SRC_DIR)/game_16DC80.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_16DC80.c.o: ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_16DC80.c.o: private RETAIL_PAIRED_FUNCTION := func_151412BC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_AD9B0.c.o: private RETAIL_PAIRED_FUNCTION := func_15080828
$(BUILD_DIR)/$(SRC_DIR)/game_16DC80.c.o $(BUILD_DIR)/$(SRC_DIR)/game/generated_AD9B0.c.o: private RETAIL_PAIR_FLAGS := -Wo,-nordstore

literal_objects = $(foreach unit,$(RETAIL_LITERAL_UNITS),--literal-object $(RETAIL_LITERAL_$(unit))=$@.$(unit).compact)

# viMgrMain's function-local retrace counter starts the discarded BSS section.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_vimgr.c.o: private RETAIL_BSS_SYMBOL := D_80037E30

# Only the type 46 updater needs the alternate snapshot schedule.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F2820.c.o: private RETAIL_PAIRED_FUNCTION := func_150C5568
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F2820.c.o: private RETAIL_PAIR_FLAGS := -Wab,-nosymregs

$(STANDARD_GENERATED_SLICE_O_FILES): $(BUILD_DIR)/$(SRC_DIR)/game/generated_%.c.o: \
		$(SRC_DIR)/game/generated_%.c $$(call generated_slice_asm,$$*) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(RETAIL_PRIMARY_FLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(if $(RETAIL_UNROLLED_FUNCTIONS),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.unrolled.compact $<)
	$(if $(RETAIL_PAIRED_FUNCTION),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(RETAIL_PAIR_FLAGS) $(MIPSBIT) -o $@.paired.compact $<)
	$(if $(RETAIL_BRANCH_FUNCTION),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(RETAIL_BRANCH_FLAGS) $(MIPSBIT) -o $@.branch.compact $<)
	$(if $(RETAIL_LITERAL_UNITS),$(foreach unit,$(RETAIL_LITERAL_UNITS),$(CC) -c -32 $(CFLAGS) $(RETAIL_PRIMARY_FLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.$(unit).compact $(SRC_DIR)/game/$(unit).c &&) :)
	$(if $(RETAIL_EFFECT_POOL),$(PYTHON) ../scripts/verify-game-effect-pools.py $(RETAIL_RODATA_SYMBOL) $@.compact)
	$(if $(RETAIL_POOL_CHECK),$(PYTHON) ../tools/$(RETAIL_POOL_CHECK) $@.compact $(literal_objects))
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,$*) $@.padded.s --word-patches retail_word_patches.us.csv --filename $(basename $(notdir $<)) $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL)) $(if $(RETAIL_BSS_SYMBOL),--bss-symbol $(RETAIL_BSS_SYMBOL)) $(if $(RETAIL_DATA_SYMBOL),--data-symbol $(RETAIL_DATA_SYMBOL)) $(foreach fn,$(RETAIL_UNROLLED_FUNCTIONS),--function-object $(fn)=$@.unrolled.compact) $(if $(RETAIL_PAIRED_FUNCTION),--function-object $(RETAIL_PAIRED_FUNCTION)=$@.paired.compact) $(foreach fn,$(RETAIL_ORDERED_FUNCTIONS),--preserve-relocation-order $(fn))$(if $(RETAIL_BRANCH_FUNCTION), --function-object $(RETAIL_BRANCH_FUNCTION)=$@.branch.compact) $(literal_objects)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s $(if $(RETAIL_UNROLLED_FUNCTIONS),$@.unrolled.compact) $(if $(RETAIL_PAIRED_FUNCTION),$@.paired.compact)$(if $(RETAIL_BRANCH_FUNCTION), $@.branch.compact) $(foreach unit,$(RETAIL_LITERAL_UNITS),$@.$(unit).compact)

# The recovered motion-target clamp changes IDO's floating-register state for
# a later matched routine. Select only this callback from the macro-enabled
# object while preserving every established neighbor from the base compile.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10CD70.c.o: \
		$(SRC_DIR)/game/generated_10CD70.c $$(call generated_slice_asm,10CD70) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -DRETAIL_FUNC_150DFCA8 $(MIPSBIT) -o $@.motion.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,10CD70) $@.padded.s \
		--function-object func_150DFCA8=$@.motion.compact --word-patches retail_word_patches.us.csv \
		--filename generated_10CD70 $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL))
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.motion.compact $@.padded.s

# Unroll only the vertex copy. Disable argument precoloring for the main
# loader so both cleanup paths load into v0 and pass the pointer in a0.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6A3D0.c.o: \
		$(SRC_DIR)/game/generated_6A3D0.c $$(call generated_slice_asm,6A3D0) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) -O2 -g3 $(MIPSBIT) -o $@.unrolled.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-noprecolor $(MIPSBIT) -o $@.loader.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,6A3D0) $@.padded.s \
		--function-object func_1503D804=$@.unrolled.compact \
		--function-object func_1503CF20=$@.loader.compact --word-patches retail_word_patches.us.csv --filename generated_6A3D0
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.unrolled.compact $@.loader.compact $@.padded.s

# Use the higher optimization limit only for the actor command dispatcher.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_90840.c.o: \
		$(SRC_DIR)/game/generated_90840.c $$(call generated_slice_asm,90840) $$(wildcard asm/nonmatchings/generated_90840/*.s asm/nonmatchings/game_90840/*.s) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Olimit 5000 -o $@.command.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.command.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.pending_action.compact $(SRC_DIR)/game/translation_units/pending_action.c
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.interaction_movement.compact $(SRC_DIR)/game/translation_units/interaction_movement.c
	$(PYTHON) ../scripts/verify-game-math-pools.py $@.compact $(literal_objects)
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,90840) $@.padded.s \
		--function-object func_15065A5C=$@.command.compact --word-patches retail_word_patches.us.csv --filename generated_90840 --rodata-symbol $(RETAIL_RODATA_SYMBOL) $(foreach fn,$(RETAIL_ORDERED_FUNCTIONS),--preserve-relocation-order $(fn)) $(literal_objects)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.command.compact $@.padded.s $@.pending_action.compact $@.interaction_movement.compact

# Preserve no-unroll neighbors; select only the route projection, cyclic weights,
# and mode-context initializer from the qualified normal-profile object.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: private RETAIL_LITERAL_UNITS := mode_context_init route_limit route_mode_code category_boundaries
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: private RETAIL_LITERAL_category_boundaries := D_8009D9C0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: private RETAIL_LITERAL_mode_context_init := jtbl_8009DA24_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: private RETAIL_LITERAL_route_limit := jtbl_8009DA94_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: private RETAIL_LITERAL_route_mode_code := jtbl_8009DB90_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_B3020.c.o: \
		$(SRC_DIR)/game/generated_B3020.c $(SRC_DIR)/game/translation_units/category_boundaries.c ../scripts/verify-category-boundaries.py ../scripts/verify-game-math-pools.py $(SRC_DIR)/game/translation_units/mode_context_init.c $(SRC_DIR)/game/translation_units/route_limit.c $(SRC_DIR)/game/translation_units/route_mode_code.c $$(call generated_slice_asm,B3020) $$(wildcard asm/nonmatchings/generated_B3020/*.s) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< > $(BUILD_DIR)/$<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(CC) -c -32 $(filter-out $(B3020_NO_UNROLL_FLAG),$(CFLAGS)) $(OPT_FLAGS) $(MIPSBIT) -o $@.normal.compact $(BUILD_DIR)/$<
	$(PYTHON) $(ASM_PROCESSOR_DIR)/asm_processor.py $(OPT_FLAGS) $< --post-process $@.normal.compact \
		--assembler "$(AS) $(ASFLAGS)" --asm-prelude include/asm_processor_prelude.inc
	$(foreach unit,$(RETAIL_LITERAL_UNITS),$(CC) -c -32 $(if $(filter mode_context_init,$(unit)),$(filter-out $(B3020_NO_UNROLL_FLAG),$(CFLAGS)),$(CFLAGS)) $(OPT_FLAGS) $(MIPSBIT) -o $@.$(unit).compact $(SRC_DIR)/game/translation_units/$(unit).c &&) :
	$(PYTHON) ../scripts/verify-category-boundaries.py --check-pool $@.category_boundaries.compact
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,B3020) $@.padded.s \
		--function-object func_150891E8=$@.normal.compact --function-object func_1508BC20=$@.normal.compact --function-object func_15086364=$@.normal.compact --word-patches retail_word_patches.us.csv --filename generated_B3020 $(literal_objects)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.normal.compact $@.padded.s $(foreach unit,$(RETAIL_LITERAL_UNITS),$@.$(unit).compact)

# Give the recovered actor-effects dispatcher its typed helper interface while
# preserving the unrecovered helper definitions in the original owner. The
# selector's compiler-emitted tables bind to their original Game-data pool.
# Shared layouts for the moving emitter and the two trail callbacks.
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: include/game/trail.h include/game/emitter.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_117490.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D6E80.c.o: include/game/trail_particle.inc
$(BUILD_DIR)/$(SRC_DIR)/game/generated_117490.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D6E80.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F3270.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F3BA0.c.o: include/game/trail.h include/game/emitter.h include/game/moving_particle.inc
# Keep the zero-width random multiplier in the joint particle path.
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_UNITS := actor_part_burst scaled_part_burst two_resource_burst impact_response impact_burst ground_splashes actor_point_burst default_part_burst four_part_burst paired_part_burst two_part_burst
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_default_part_burst := D_800A4920
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/default_part_burst.c
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_four_part_burst := D_800A4970
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/four_part_burst.c
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_paired_part_burst := D_800A4988
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/paired_part_burst.c
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_two_part_burst := D_800A49A0
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: $(SRC_DIR)/game/translation_units/two_part_burst.c
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_actor_part_burst := D_800A48C4
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_scaled_part_burst := D_800A4900
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: private RETAIL_LITERAL_two_resource_burst := D_800A4960
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A4350_game
$(BUILD_DIR)/$(SRC_DIR)/game_161520.c.o: \
		$(SRC_DIR)/game_161520.c $(SRC_DIR)/game/translation_units/161520_actor_point_effects.c \
		include/game/actor_parts.h include/structs.h \
		$(SRC_DIR)/game/translation_units/actor_part_burst.c \
		$(SRC_DIR)/game/translation_units/scaled_part_burst.c \
		$(SRC_DIR)/game/translation_units/two_resource_burst.c \
		$(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Wo,-strictIEEE -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Wo,-no_const_in_reg -o $@.effects.compact $(SRC_DIR)/game/translation_units/161520_actor_point_effects.c
	$(foreach unit,$(RETAIL_LITERAL_UNITS),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Wo,-strictIEEE -o $@.$(unit).compact $(SRC_DIR)/game/translation_units/$(unit).c &&) :
	$(PYTHON) ../tools/$(RETAIL_POOL_CHECK) $@.compact $(literal_objects)
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_161520 $@.padded.s \
		--function-object func_15138BC0=$@.effects.compact --function-object func_15138C80=$@.effects.compact --word-patches retail_word_patches.us.csv \
		--fixed-literal-patches func_15136404 --rodata-symbol $(RETAIL_RODATA_SYMBOL) $(literal_objects)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.effects.compact $@.padded.s $(foreach unit,$(RETAIL_LITERAL_UNITS),$@.$(unit).compact)

# Keep the factory and its forwarders in their established compiler contexts.
# Select both forwarders from the separately compiled wrapper object.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_10EF60.c.o: \
		$(SRC_DIR)/game/generated_10EF60.c $(SRC_DIR)/game/translation_units/10EF60_wrappers.c \
		$(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.wrappers.compact $(SRC_DIR)/game/translation_units/10EF60_wrappers.c
	# Only the quad update uses the shared count reload after emission.
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-norlodrstropt $(MIPSBIT) -o $@.paired.compact $<
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) generated_10EF60 $@.padded.s \
		--function-object func_150E2DB4=$@.wrappers.compact --function-object func_150E2EA4=$@.wrappers.compact \
		--function-object func_150E1D14=$@.paired.compact \
		--word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.wrappers.compact $@.paired.compact $@.padded.s

# This generated slice crosses an original object-profile boundary:
# func_151733D8 is the non-debug identity helper immediately before a -g3
# body. Compile both profiles and select only that helper from the -O2 object.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1A0790.c.o: \
		$(SRC_DIR)/game/generated_1A0790.c $$(call generated_slice_asm,1A0790) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) -O2 -g3 $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) -O2 $(MIPSBIT) -o $@.nodebug.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,1A0790) $@.padded.s \
		--function-object func_151733D8=$@.nodebug.compact --word-patches retail_word_patches.us.csv --filename generated_1A0790
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.nodebug.compact $@.padded.s

# Only the validator needs the -O2 branch schedule without -g3.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12D630.c.o: \
		$(SRC_DIR)/game/generated_12D630.c $$(call generated_slice_asm,12D630) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) -O2 $(MIPSBIT) -o $@.nodebug.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,12D630) $@.padded.s \
		--function-object func_151002BC=$@.nodebug.compact --word-patches retail_word_patches.us.csv --filename generated_12D630
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.nodebug.compact $@.padded.s

# The array end and base use different low addends for the same symbol.
$(BUILD_DIR)/src/game_305D0.c.o: private RETAIL_ORDERED_FUNCTION := func_150031EC

# Bind the local shutdown timer without rewriting its instruction addends.
$(BUILD_DIR)/src/init_50A0.c.o: private RETAIL_BSS_SYMBOL := D_8003BC20

RETAIL_LITERAL_DIR ?= $(SRC_DIR)/game/translation_units
$(RETAIL_PAD_PLAIN_O_FILES): $(BUILD_DIR)/%.c.o: %.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(if $(RETAIL_PAIRED_FUNCTION),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(RETAIL_PAIR_FLAGS) $(MIPSBIT) -o $@.paired.compact $<)
	$(if $(QUAD_BASIS),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(QUAD_BASIS) $(MIPSBIT) -o $@.basis.compact $<)
	$(if $(RETAIL_LITERAL_UNITS),$(foreach unit,$(RETAIL_LITERAL_UNITS),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.$(unit).compact $(RETAIL_LITERAL_DIR)/$(unit).c &&) :)
	$(if $(HUD_UPDATE),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(HUD_UPDATE) $(MIPSBIT) -o $@.hud.compact $<)
	$(if $(HUD_UPDATE),$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.sprites.compact $(SRC_DIR)/game/translation_units/hud_sprites.c)
	$(if $(HUD_UPDATE),$(PYTHON) ../scripts/verify-game-effect-pools.py D_8009DD20 $@.sprites.compact)
	$(if $(RETAIL_EFFECT_POOL),$(PYTHON) ../scripts/verify-game-effect-pools.py $(RETAIL_RODATA_SYMBOL) $@.compact)
	$(if $(RETAIL_POOL_CHECK),$(PYTHON) ../tools/$(RETAIL_POOL_CHECK) $@.compact $(literal_objects))
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) $(basename $(notdir $<)) $@.padded.s --word-patches retail_word_patches.us.csv $(if $(RETAIL_PAIRED_FUNCTION),--function-object $(RETAIL_PAIRED_FUNCTION)=$@.paired.compact) $(if $(QUAD_BASIS),--function-object func_1513D6FC=$@.basis.compact) $(if $(HUD_UPDATE),--function-object func_1508F9F4=$@.hud.compact --function-object func_15090630=$@.sprites.compact --function-rodata func_15090630=D_8009DD20) $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL)) $(foreach fn,$(RETAIL_ORDERED_FUNCTION) $(RETAIL_ORDERED_FUNCTIONS),--preserve-relocation-order $(fn)) $(foreach pair,$(RETAIL_SLOT_TAILS),--slot-tail $(pair)) $(if $(RETAIL_FINAL_ALIGNMENT),--retain-final-alignment) $(literal_objects) $(if $(RETAIL_BSS_SYMBOL),--bss-symbol $(RETAIL_BSS_SYMBOL))
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $(if $(RETAIL_PAIRED_FUNCTION),$@.paired.compact) $(if $(QUAD_BASIS),$@.basis.compact) $(if $(HUD_UPDATE),$@.hud.compact $@.sprites.compact) $@.padded.s $(foreach unit,$(RETAIL_LITERAL_UNITS),$@.$(unit).compact)

# Keep normal-profile neighbors; select the settings loader's scalar checksum
# and explicit four-byte groups from its no-unroll object.
$(BUILD_DIR)/$(SRC_DIR)/game_33990.c.o: \
        $(SRC_DIR)/game_33990.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-loopunroll,0 $(MIPSBIT) -o $@.nounroll.compact $<
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_33990 $@.padded.s \
		--function-object func_15007440=$@.nounroll.compact --word-patches retail_word_patches.us.csv --rodata-symbol $(RETAIL_RODATA_SYMBOL)
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.nounroll.compact $@.padded.s

# Preserve separate HI16 pairs for the row cursor array and its end.
$(BUILD_DIR)/$(SRC_DIR)/game_476D0.c.o: \
		$(SRC_DIR)/game_476D0.c ../scripts/verify-game-math-pools.py $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../scripts/verify-game-math-pools.py $@.compact
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_476D0 $@.padded.s \
		--rodata-symbol D_800968F4 --preserve-relocation-order func_1501A39C --word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s

# The recovered audio bootstrap perturbs IDO's translation-unit state for the
# already matched routines that follow it. Compile only that function from the
# macro-enabled object while preserving the owner object's established output.
$(BUILD_DIR)/$(SRC_DIR)/init_8F90.c.o: \
		$(SRC_DIR)/init_8F90.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -DRETAIL_FUNC_10008F90 $(MIPSBIT) -o $@.bootstrap.compact $<
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) init_8F90 $@.padded.s \
		--function-object func_10008F90=$@.bootstrap.compact --word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.bootstrap.compact $@.padded.s

# The codec's recovered retail bodies use -g, unlike the established O2
# neighbors in this splat owner. Select only the listed functions from -g.
CODEC_RETAIL_G_FUNCTIONS := func_151F3DE0 func_151F42E8 func_151F4F38 func_151F578C func_151F63C4 \
	func_151F6970 func_151F6B28 func_151F6FD0 func_151F78B4 func_151F7F60 func_151F8088 func_151F85C4 func_151F86B0
$(BUILD_DIR)/$(SRC_DIR)/game_221290.c.o: \
		$(SRC_DIR)/game_221290.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) -g $(MIPSBIT) -o $@.codec.compact $<
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_221290 $@.padded.s \
		$(foreach function,$(CODEC_RETAIL_G_FUNCTIONS),--function-object $(function)=$@.codec.compact) --word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.codec.compact $@.padded.s

# This Init slice contains one retail loop compiled without unrolling. Keep the
# established profile for neighboring functions and select only its compact
# body from the no-unroll object.
$(BUILD_DIR)/$(SRC_DIR)/init_EB00.c.o: \
		$(SRC_DIR)/init_EB00.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-loopunroll,0 $(MIPSBIT) -o $@.nounroll.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Wo,-no_const_in_reg -o $@.listener.compact $<
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) init_EB00 $@.padded.s \
		--function-object func_1000FEF0=$@.nounroll.compact \
		--function-object func_100114D0=$@.listener.compact --word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.nounroll.compact $@.listener.compact $@.padded.s

$(BUILD_DIR)/$(SRC_DIR)/debugger/debugger.c.o: retail_word_patches.us.csv
$(BUILD_DIR)/$(SRC_DIR)/debugger_257350.c.o: retail_word_patches.us.csv
endif

$(BUILD_DIR)/%.c.o: %.c
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@ $<

ifeq ($(VERSION),us)
# This retail owner starts eight bytes into a sixteen-byte boundary and owns
# exactly fourteen words. MIPS as's default trailing padding is not table data.
$(BUILD_DIR)/asm/data/236578.data.s.o: ASFLAGS += -no-pad-sections
$(BUILD_DIR)/asm/data/236578.data.s.o: Makefile
endif

$(BUILD_DIR)/%.s.o: %.s
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD_DIR)/%.bin.o: %.bin
	$(LD) -r -b binary -o $@ $<

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) $(OBJCOPYFLAGS) -O binary $< $@

# extract
$(BUILD_DIR)/splat: check $(BASENAME).$(VERSION).yaml
ifeq ($(VERSION),us)
	$(PYTHON) ../scripts/extract-us-code.py
else
	$(PYTHON) ../tools/n64splat/split.py $(BASENAME).$(VERSION).yaml
endif

%.ok: %.bin
	@echo "$$(cat $(BASENAME).$(VERSION).sha1)  $<" | sha1sum --check
	@touch $@

conker.$(VERSION).bin:
	make extract -C ..

# dump sections
$(TARGET).header.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .header $< $@

$(TARGET).boot.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .boot $< $@

$(TARGET).init.bin: $(TARGET).init.code.bin $(TARGET).init.data.bin
	cat $^ > $@

$(TARGET).init.code.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .init $< $@

$(TARGET).init.data.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .init_data $< $@

#ects only
$(TARGET).game.bin: $(TARGET).game.code.bin $(TARGET).game.data.bin
	cat $^ > $@

$(TARGET).game.code.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .game $< $@

$(TARGET).game.data.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .game_data $< $@

$(TARGET).debugger.bin: $(TARGET).debugger.code.bin $(TARGET).debugger.data.bin
	cat $^ > $@

$(TARGET).debugger.code.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .debugger $< $@

$(TARGET).debugger.data.bin: $(TARGET).elf
	$(OBJCOPY) -O binary --only-section .debugger_data $< $@

# split code section
$(SPLIT_DIR)/0000.bin: $(TARGET).game.code.bin
	mkdir -p $(SPLIT_DIR)
	$(SPLIT) $< $(SPLIT_DIR)/

# create offsets file
$(SPLIT_DIR)/offsets.bin: $(SPLIT_DIR)/0000.bin
	$(RZIPDIR) $(SPLIT_DIR) $(SPLIT_DIR) --offsets-file $@ $(COMPRESS_DIR_ARGS)

# concatenate compressed code blocks
$(TARGET).game.code.rzip.bin: $(TARGET).game.code.bin $(SPLIT_DIR)/offsets.bin
	cat $(SPLIT_DIR)/*.gz > $@

# compressed data section
$(TARGET).game.data.rzip.bin: $(TARGET).game.data.bin
	$(RZIP) $< $@

# create padding
$(TARGET).game.code.padding.bin:
	cp ../assets/game/code_padding.bin $@

$(TARGET).game.data.padding.bin: $(TARGET).game.data.rzip.bin
	dd if=/dev/zero of=$@ bs=1 count=$$(($(DATA_SECTION_LENGTH)-$$(wc -c <$<)))

$(TARGET).game.rzip.bin: $(SPLIT_DIR)/offsets.bin $(TARGET).game.code.rzip.bin $(TARGET).game.code.padding.bin $(TARGET).game.data.rzip.bin $(TARGET).game.data.padding.bin
	cat $^ > $@

progress.csv: progress.init.csv progress.game.csv progress.debugger.csv
	cat $^ > $@

progress.init.csv: $(TARGET).elf
	$(PYTHON) ../tools/progress.py . $(TARGET).map .init --version $(VERSION) > $@
progress.game.csv: $(TARGET).elf
	$(PYTHON) ../tools/progress.py . $(TARGET).map .game --version $(VERSION) > $@
progress.debugger.csv: $(TARGET).elf
	$(PYTHON) ../tools/progress.py . $(TARGET).map .debugger --version $(VERSION) > $@


# settings
.PHONY: all clean default
SHELL = /bin/bash -e -o pipefail
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CCD00.c.o: RETAIL_RODATA_SYMBOL := D_8009F4A0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CD860.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009F550
# Base and mode color tables share the same contiguous retail section.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_15D730.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A3800
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C98F0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009E440
$(BUILD_DIR)/$(SRC_DIR)/game_34F20.c.o: RETAIL_RODATA_SYMBOL := jtbl_80095A50_game
$(BUILD_DIR)/$(SRC_DIR)/game_2D4B0.c.o: RETAIL_RODATA_SYMBOL := D_80091A30
# Keep the column walker register allocation local to its own slice.
$(BUILD_DIR)/$(SRC_DIR)/game_1944C0.c.o: private RETAIL_PAIRED_FUNCTION := func_15169070
$(BUILD_DIR)/$(SRC_DIR)/game_1944C0.c.o: private RETAIL_PAIR_FLAGS := -Wo,-regr,8
$(BUILD_DIR)/$(SRC_DIR)/game_1944C0.c.o: Makefile

# Preserve the script heading selector's unsigned conversion sequence.
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: private RETAIL_PAIRED_FUNCTION := func_1507AA48
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: private RETAIL_PAIR_FLAGS := -Wab,-no_at_compression
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: private RETAIL_LITERAL_UNITS := packed_scale
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: private RETAIL_LITERAL_packed_scale := D_8009A144
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: $(SRC_DIR)/game/translation_units/packed_scale.c ../scripts/verify-game-math-pools.py Makefile
$(BUILD_DIR)/$(SRC_DIR)/game_A28B0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009A1E8_game

# Palette-state initializer: preserve both loops and direct address constants.
ifeq ($(VERSION),us)
$(BUILD_DIR)/$(SRC_DIR)/game_2DDF0.c.o: CFLAGS += -Wo,-loopunroll,0 -Wo,-no_const_in_reg
endif

ifeq ($(VERSION),us)
# The sorted insertion loop uses a no-unroll profile; retain the established
# compiler profile for every neighboring function in this generated slice.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_50D80.c.o: \
        $(SRC_DIR)/game/generated_50D80.c $$(call generated_slice_asm,50D80) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -Olimit 5000 -o $@.event.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-loopunroll,0 $(MIPSBIT) -o $@.nounroll.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,50D80) $@.padded.s \
		--function-object func_150241B4=$@.nounroll.compact --function-object func_1502460C=$@.event.compact --function-object func_150265CC=$@.event.compact --word-patches retail_word_patches.us.csv --filename generated_50D80 --rodata-symbol jtbl_80096B80_game
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.event.compact $@.compact $@.nounroll.compact $@.padded.s
endif

# Scene transitions retain their original seven-entry jump table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_49BE0.c.o: RETAIL_RODATA_SYMBOL := jtbl_800969A0_game

ifeq ($(VERSION),us)
# Use the retail float-constant profile only for the colored effect dispatcher.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12DAB0.c.o: $(SRC_DIR)/game/generated_12DAB0.c $$(call generated_slice_asm,12DAB0) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -DCBFD_COLORED_PRIMARY $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-no_const_in_reg $(MIPSBIT) -o $@.float.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,12DAB0) $@.padded.s --function-object func_151026BC=$@.float.compact --word-patches retail_word_patches.us.csv --filename generated_12DAB0 --rodata-symbol jtbl_800A2298_game
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.float.compact $@.padded.s
endif

ifeq ($(VERSION),us)
# Keep the seven-register text measurement profile local to this routine.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_6E770.c.o: $(SRC_DIR)/game/generated_6E770.c $$(call generated_slice_asm,6E770) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-rege,7 -Wo,-no_const_in_reg $(MIPSBIT) -o $@.measure.compact $<
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,6E770) $@.padded.s --function-object func_150428D4=$@.measure.compact --word-patches retail_word_patches.us.csv --filename generated_6E770 $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL))
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.measure.compact $@.padded.s

# Limit saved registers for the text-window constructor only.
# The tick has its own 32-entry switch table at jtbl_800A6CD8.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_197C20.c.o: $(SRC_DIR)/game/generated_197C20.c $(SRC_DIR)/game/translation_units/text_window_tick.c $$(call generated_slice_asm,197C20) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	# Preserve the multiline scan setup in the primary profile.
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wab,-nosymregs $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-rege,3 $(MIPSBIT) -o $@.window.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.tick.compact $(SRC_DIR)/game/translation_units/text_window_tick.c
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,197C20) $@.padded.s --function-object func_1516A7B0=$@.window.compact --literal-object jtbl_800A6CD8=$@.tick.compact --word-patches retail_word_patches.us.csv --filename generated_197C20 $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL))
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.window.compact $@.tick.compact $@.padded.s
endif

ifeq ($(VERSION),us)
$(BUILD_DIR)/$(SRC_DIR)/game_3BA70.c.o: $(SRC_DIR)/game_3BA70.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv include/variables.h include/structs.h include/functions.h Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_3BA70 $@.padded.s --word-patches retail_word_patches.us.csv $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL))
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s
endif

$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B0740.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A72F0

ifeq ($(VERSION),us)
# Verify the compiler pool before binding it to the retained retail block.
$(BUILD_DIR)/$(SRC_DIR)/game_EF410.c.o: RETAIL_RODATA_SYMBOL := D_800A02C0
$(BUILD_DIR)/$(SRC_DIR)/game_EF410.c.o: RETAIL_POOL_CHECK := check_motion_effect_150c2c00_pool.py --direct
$(BUILD_DIR)/$(SRC_DIR)/game_EF410.c.o: ../tools/check_motion_effect_150c2c00_pool.py ../tools/experiments/game_motion_effect_150c2c00_manifest.json
endif

# Audio command dispatch retains its original seven-entry table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBAF0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009F3D0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBAF0.c.o: Makefile
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C3E20.c.o: private RETAIL_ORDERED_FUNCTIONS := func_1509759C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_C3E20.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009DED0_game

ifeq ($(VERSION),us)
# Bind only the verified 0.407f literal to its retained retail data word.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F44D0.c.o: $(SRC_DIR)/game/generated_F44D0.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py ../tools/check_point_spray_150c71c0_pool.py ../tools/experiments/game_point_spray_150c71c0_manifest.json retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../tools/check_point_spray_150c71c0_pool.py $@.compact
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) generated_F44D0 $@.padded.s --word-patches retail_word_patches.us.csv --rodata-symbol D_800A0494
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s
endif

ifeq ($(VERSION),us)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F5800.c.o $(BUILD_DIR)/$(SRC_DIR)/game/generated_F8590.c.o: include/game/effect_motion.h
# Check the three ring literals before normalizing their retail bindings.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F5800.c.o: $(SRC_DIR)/game/generated_F5800.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py ../tools/check_ring_updater_150c8a68_pool.py ../tools/experiments/game_ring_updater_150c8a68_manifest.json retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../tools/check_ring_updater_150c8a68_pool.py $@.compact
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) generated_F5800 $@.padded.s --word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s
endif

# Ground-effect presets retain the original seventeen-entry switch table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BF090.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A811C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BF090.c.o: private RETAIL_LITERAL_UNITS := ground_contact_effect
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BF090.c.o: private RETAIL_LITERAL_ground_contact_effect := D_800A80FC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BF090.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1BF090.c.o: $(SRC_DIR)/game/ground_contact_effect.c include/game/ground_contact_effect.h ../scripts/verify-game-math-pools.py


ifeq ($(VERSION),us)
# Compile the ground effects together so both callers use the emitter's
# mixed float and integer argument types.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_111670.c.o: \
        $(SRC_DIR)/game/generated_111670.c $(SRC_DIR)/game/translation_units/111670_ground_scatter.c \
        $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) -Wo,-nordstore $(MIPSBIT) -o $@.paired.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.scatter.compact $(SRC_DIR)/game/translation_units/111670_ground_scatter.c
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) generated_111670 $@.padded.s \
		--function-object func_150E4CBC=$@.paired.compact \
		--function-object func_150E42F8=$@.scatter.compact \
		--function-object func_150E4550=$@.scatter.compact \
		--function-object func_150E4928=$@.scatter.compact \
		--function-object func_150E4E04=$@.scatter.compact \
		--function-object func_150E5558=$@.scatter.compact \
		--function-object func_150E5810=$@.scatter.compact --word-patches retail_word_patches.us.csv
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.paired.compact $@.scatter.compact $@.padded.s
endif


# Rebuild all users of the shared particle request descriptor together.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1B9F30.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_EEE70.c.o: include/effect_descriptor_1518ca80.h

ifeq ($(VERSION),us)
# Preserve this owner's established no-unroll neighbors. The coordinate-key
# window uses the retail four-record unrolled loop in its own selected object.
# Select the -O2 sequence catch-up prologue only for func_1501E2F8.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_49D30.c.o: $(SRC_DIR)/game/generated_49D30.c include/game/sequence_reset.h $(SRC_DIR)/game/translation_units/sequence_reset.c ../scripts/verify-game-math-pools.py $$(call generated_slice_asm,49D30) ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(CC) -c -32 $(CFLAGS) -O2 $(MIPSBIT) -o $@.catchup.compact $<
	$(CC) -c -32 $(CFLAGS) -O2 -g3 $(MIPSBIT) -o $@.unrolled.compact $<
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.sequence_reset.compact $(SRC_DIR)/game/translation_units/sequence_reset.c
	$(PYTHON) ../scripts/verify-game-math-pools.py $@.compact --literal-object D_800969C0=$@.sequence_reset.compact
	$(PYTHON) ../tools/pad_generated_object.py $@.compact $(call generated_slice_asm,49D30) $@.padded.s --function-object func_1501E2F8=$@.catchup.compact --function-object func_1501FFE8=$@.unrolled.compact --function-object func_15020878=$@.unrolled.compact --literal-object D_800969C0=$@.sequence_reset.compact --word-patches retail_word_patches.us.csv --filename generated_49D30 $(if $(RETAIL_RODATA_SYMBOL),--rodata-symbol $(RETAIL_RODATA_SYMBOL))
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.catchup.compact $@.sequence_reset.compact $@.compact $@.unrolled.compact $@.padded.s
endif

ifeq ($(VERSION),us)
# Mode 8 has one read-only 999.0f heading override sentinel.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_14F130.c.o: RETAIL_RODATA_SYMBOL := D_800A3448
$(BUILD_DIR)/$(SRC_DIR)/game/generated_14F130.c.o: RETAIL_POOL_CHECK := ../scripts/verify-mode8-heading.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_14F130.c.o: ../scripts/verify-mode8-heading.py

# Keep the camera angle scales at their original addresses.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_155C90.c.o: RETAIL_RODATA_SYMBOL := D_800A35B0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_155C90.c.o: RETAIL_POOL_CHECK := check_camera_angles_151287e0_pool.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_155C90.c.o: ../tools/check_camera_angles_151287e0_pool.py

$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: private RETAIL_LITERAL_UNITS := motion_ring motion_sampler height_fade ground_emitter
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: private RETAIL_LITERAL_motion_ring := D_800AAFC0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: private RETAIL_LITERAL_motion_sampler := D_800AAFC8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: private RETAIL_LITERAL_height_fade := D_800AAFE4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: private RETAIL_LITERAL_ground_emitter := D_800AAFFC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: $(SRC_DIR)/game/motion_ring.c $(SRC_DIR)/game/motion_sampler.c $(SRC_DIR)/game/height_fade.c $(SRC_DIR)/game/ground_emitter.c
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1FA770.c.o: include/game/motion_sampler.h include/game/height_result_71820.h include/structs.h

# Each translation unit starts its own constant pool at its retail address.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: private RETAIL_LITERAL_UNITS := $(RADIAL_LITERAL_UNITS)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: private RETAIL_LITERAL_radial_spray := D_800A5810
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: private RETAIL_LITERAL_effect_payload := D_800A5860
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: $(RADIAL_LITERAL_SOURCES) include/game/radial_spray.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: RETAIL_RODATA_SYMBOL := D_800A57B0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: RETAIL_POOL_CHECK := check_radial_burst_1514ab5c_pool.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_176A00.c.o: ../tools/check_radial_burst_1514ab5c_pool.py ../tools/experiments/game_radial_burst_1514ab5c_pool_manifest.json

# The two trail emitters each load 1.7f from adjacent retail words.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_17CAF0.c.o: RETAIL_RODATA_SYMBOL := D_800A5FF0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_17CAF0.c.o: RETAIL_POOL_CHECK := ../scripts/verify-trail-factories.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_17CAF0.c.o: ../scripts/verify-trail-factories.py

endif

ifeq ($(VERSION),us)
# Reuse only the verified six-entry interpreter switch; retain the normal profile.
$(BUILD_DIR)/$(SRC_DIR)/game_6D800.c.o: \
        $(SRC_DIR)/game_6D800.c $(RETAIL_LAYOUT) ../tools/pad_c_object.py ../tools/pad_generated_object.py retail_word_patches.us.csv Makefile \
        ../tools/check_display_list_interpreter_15040a78_pool.py ../tools/experiments/game_display_list_interpreter_15040a78_pool_manifest.json
	$(CC) -c -32 $(CFLAGS) $(OPT_FLAGS) $(MIPSBIT) -o $@.compact $<
	$(PYTHON) ../tools/check_display_list_interpreter_15040a78_pool.py $@.compact --with-validator
	$(PYTHON) ../tools/pad_c_object.py $@.compact $(RETAIL_LAYOUT) game_6D800 $@.padded.s --word-patches retail_word_patches.us.csv --rodata-symbol jtbl_80098A94_game
	$(AS) $(ASFLAGS) -o $@ $@.padded.s
	rm -f $@.compact $@.padded.s
endif

# Region particle parameter constants (-0.91f and 0.284f).
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1D2B10.c.o: RETAIL_RODATA_SYMBOL := D_800A8DA8
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: private RETAIL_PAIRED_FUNCTION := func_151BE850
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: private RETAIL_PAIR_FLAGS := -Wo,-rege,5
# The bound quad reads pool offset +4 at D_800AA8A4. The impact scale
# at offset zero has its own relocation to D_800AA7F4 in the patch table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: private RETAIL_LITERAL_UNITS := impact_spread bound_quad
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: private RETAIL_LITERAL_bound_quad := D_800AA8A4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: private RETAIL_LITERAL_impact_spread := D_800AA7F4
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: $(SRC_DIR)/game/bound_quad.c include/game/bound_quad.h ../scripts/verify-game-math-pools.py $(SRC_DIR)/game/impact_spread.c include/game/impact.h include/game/trail.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E37D0.c.o: private RETAIL_RODATA_SYMBOL := D_800AA470
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1E73B0.c.o: RETAIL_RODATA_SYMBOL := D_800AA914
# The surface trace advances 0.1f beyond each crossing.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1ED0F0.c.o: RETAIL_RODATA_SYMBOL := D_800AA9C4
# The attachment trail uses a single 1.1f scale constant.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1EF500.c.o: RETAIL_RODATA_SYMBOL := D_800AAA7C
# The burst pool skips the unused duplicate at D_800AAAD8 in the retail data.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F2730.c.o: private RETAIL_RODATA_SYMBOL := D_800AAACC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F2730.c.o: private RETAIL_POOL_CHECK := ../scripts/verify-game-endpoint-impact-burst.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F2730.c.o: ../scripts/verify-game-endpoint-impact-burst.py ../scripts/verify-game-math-pools.py
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F3780.c.o: CFLAGS += -Wo,-loopunroll,0
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F3780.c.o: RETAIL_RODATA_SYMBOL := D_800AAC04
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1EF500.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_200930.c.o: include/game/projectile_impact.h include/structs.h
# Keep the projectile trail constructor and both callers on the same ABI.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_124920.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_12C1E0.c.o \
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F3780.c.o: include/game/projectile_trail.h include/structs.h
# Callback 65 scales the attachment delta by 0.298f.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_1F4650.c.o: RETAIL_RODATA_SYMBOL := jtbl_800AADBC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_200930.c.o: RETAIL_RODATA_SYMBOL := D_800AB20C
# Callback 83 subtracts 0.6f of the horizontal motion.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_F15D0.c.o: RETAIL_RODATA_SYMBOL := D_800A03CC
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19F150.c.o: private RETAIL_PAIRED_FUNCTION := func_15171D4C
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19F150.c.o: private RETAIL_PAIR_FLAGS := -Wo,-no_const_in_reg
# Sound-record dispatch retains its original five-entry switch table.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_19F150.c.o: RETAIL_RODATA_SYMBOL := jtbl_800A7000_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBDB0.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009F480_game
# Each script switch has its own table base in the retail data section.
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBDB0.c.o: private RETAIL_LITERAL_UNITS := $(SCRIPT_RECORD_UNITS)
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBDB0.c.o: private RETAIL_LITERAL_script_record_query := jtbl_8009F43C_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBDB0.c.o: private RETAIL_LITERAL_script_record_update := jtbl_8009F3F0_game
$(BUILD_DIR)/$(SRC_DIR)/game/generated_CBDB0.c.o: $(SCRIPT_RECORD_SOURCES)

$(BUILD_DIR)/$(SRC_DIR)/game/generated_AC030.c.o: RETAIL_RODATA_SYMBOL := jtbl_8009BBFC_game

# Rebuild trail callers when the channel or surface interface changes.
ANGULAR_TRAIL_OWNERS := game/generated_126F60.c \
	game/generated_17CAF0.c \
	game/generated_1C1150.c \
	game/generated_1D6E80.c \
	game/generated_1D92F0.c \
	game/generated_1DD500.c \
	game/generated_203E20.c \
	game/generated_50D80.c \
	game/generated_DDB60.c \
	game/generated_EB340.c \
	game_161520.c \
	game_16EE20.c \
	game_2062D0.c
$(addprefix $(BUILD_DIR)/$(SRC_DIR)/,$(addsuffix .o,$(ANGULAR_TRAIL_OWNERS))): include/game/angular_trail.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_50D80.c.o: include/structs.h
$(BUILD_DIR)/$(SRC_DIR)/game/generated_203E20.c.o: include/game/height_result_71820.h
