"""Run under the same Python environment as screen-ido-passes.py."""
from pathlib import Path
import csv
import io
import random
import runpy
import unittest

screen = runpy.run_path(str(Path(__file__).with_name("screen-ido-passes.py")))


def reference(left, right):
    previous = list(range(len(right) + 1))
    for i, a in enumerate(left, 1):
        current = [i]
        for j, b in enumerate(right, 1):
            current.append(min(previous[j] + 1, current[-1] + 1, previous[j-1] + (a != b)))
        previous = current
    return previous[-1]


class ProfileTests(unittest.TestCase):
    def test_live_binding_overrides_old_index(self):
        plan = ("pad --function-object foo=unit.o.paired.compact "
                "--function-object=bar=unit.o.input.compact")
        bindings = screen["function_objects"](plan)
        commands = [["-o", "unit.o." + suffix, "src/unit.c"]
                    for suffix in ("compact", "input.compact", "paired.compact")]
        for name, expected in (("foo", 2), ("bar", 1), ("other", 0)):
            command = screen["select_command"](name, commands, 0, bindings)
            self.assertEqual(command, commands[expected])
            self.assertIsNot(command, commands[expected])

    def test_ambiguous_or_missing_profile_fails(self):
        for plan in ("pad --function-object", "pad --function-object foo",
                     "pad --function-object foo=a --function-object foo=b"):
            with self.assertRaises(ValueError):
                screen["function_objects"](plan)
        for commands in ([], [["-o", "a", "c"]] * 2):
            with self.assertRaises(ValueError):
                screen["select_command"]("foo", commands, 0, {"foo": "a"})


class ReplayTests(unittest.TestCase):
    def test_pass_families(self):
        passes = screen["passes"]
        self.assertEqual(passes(), (screen["AS"], screen["OPT"], screen["GEN"]))
        for options in ((True, False), (False, True)):
            assembler, optimizer, generator = passes(*options)
            self.assertEqual(assembler[0], "")
            settings = assembler[1:] + optimizer + generator
            self.assertEqual(len(settings), 24)
            self.assertEqual(len(set(settings)), 24)
            self.assertNotIn("", settings)
        with self.assertRaises(ValueError):
            passes(True, True)

    def test_length_leads(self):
        score = screen["candidate_score"]
        slot = [(0, ()), (1, (("R_MIPS_HI16", "table"),)), (2, ())]
        self.assertEqual(score(slot, slot, 1), 0)
        self.assertIsNone(score(slot, slot[:-1], 20))
        self.assertIsNone(score(slot, slot + [(0, ())], 20))
        changed = list(slot)
        changed[1] = (1, (("R_MIPS_HI16", "other"),))
        self.assertEqual(score(slot, changed, 2), 1)
        self.assertIsNone(score(slot, changed, 1))
        shifted = slot[1:] + slot[:1]
        self.assertEqual(screen["edit_score"](slot)(shifted), 2)
        self.assertIsNone(score(slot, shifted, 3))

    def test_check_only_rows_do_not_inflate_savings(self):
        check = dict(expected="1", replacement="1", expected_relocations="-",
                     replacement_relocations="-", omit="false", insert_after="")
        insert = dict(check, insert_after="2")
        binding = dict(check, replacement_relocations="R_MIPS_26:target")
        groups = {"a": [check, check, insert], "b": [insert, binding], "c": [insert]}
        results = [("a", 3, 1, "1:-1", [(2, "first", 2)]),
                   ("b", 2, 2, "2:-1", [(0, "second", 0)]),
                   ("c", 1, 1, "1:-1", [])]
        stream = io.StringIO()
        screen["write_ranking"](csv.writer(stream), results, groups)
        rows = list(csv.DictReader(stream.getvalue().splitlines()))
        self.assertEqual([(r["function"], r["modifying_saved"]) for r in rows],
                         [("b", "2"), ("a", "-1"), ("c", "")])

        self.assertEqual([r["distance_saved"] for r in rows], ["2", "-1", ""])

    def test_rank_rewards_closer_instruction_streams(self):
        change = dict(expected="1", replacement="2", expected_relocations="-",
                      replacement_relocations="-", omit="false", insert_after="")
        results = [("impact", 368, 1, "192:-1", [(277, "extra-copy", 195)]),
                   ("closer", 5, 1, "4:-1", [(3, "schedule", 3)])]
        stream = io.StringIO()
        screen["write_ranking"](csv.writer(stream), results,
                                {"impact": [change] * 368, "closer": [change] * 5})
        rows = list(csv.DictReader(stream.getvalue().splitlines()))
        self.assertEqual([(r["function"], r["distance_saved"]) for r in rows],
                         [("closer", "1"), ("impact", "-3")])

    def test_distance(self):
        rng = random.Random(5420)
        tokens = [(1, ()), (2, ()), (1, (("R_MIPS_26", "callee"),))]
        for size in (0, 1, 3, 31, 64, 65, 127, 257):
            target = rng.choices(tokens, k=size)
            score = screen["edit_score"](target)
            self.assertEqual(score(target), 0)
            for length in (0, 1, 19, 65, 129):
                raw = rng.choices(tokens, k=length)
                self.assertEqual(score(raw), reference(target, raw))

    def test_removals_use_raw_offsets_and_full_bindings(self):
        remove = screen["removable_offsets"]
        refs = screen["signature"]({"expected": "4", "expected_relocations": "R_MIPS_26:callee"},
                                   "expected")[1]
        raw = [(1, ()), (2, ()), (3, ()), (4, ())]
        first = dict(offset="0", expected="1", replacement="1", expected_relocations="-",
                     replacement_relocations="-", insert_after="5",
                     insert_after_relocations="-", omit="false")
        binding = dict(first, offset="4", expected="2", replacement="4",
                       replacement_relocations="R_MIPS_26:callee", insert_after="")
        omit = dict(first, offset="8", expected="3", insert_after="", omit="true")
        rows = [omit, binding, first]
        trial = [raw[0], (4, refs), *raw[2:]]
        self.assertEqual(remove(raw, trial, rows, "test"), (4,))
        self.assertEqual(remove(raw, raw, rows, "test"), ())
        for index in (0, 1, 2, 3):
            other = trial.copy()
            other[index] = (9, ())
            self.assertIsNone(remove(raw, other, rows, "test"))
        self.assertIsNone(remove(raw, [raw[0], (4, ()), *raw[2:]], rows, "test"))
        self.assertIsNone(remove(raw, trial[:-1], rows, "test"))

    def test_projection(self):
        refs = screen["signature"]({"expected": "1", "expected_relocations": "R_MIPS_26:callee"},
                                   "expected")[1]
        raw = [(1, refs), (2, ()), (3, refs), (4, ())]
        first = dict(offset="0", expected="1", replacement="5", expected_relocations="",
                     replacement_relocations="", insert_after="6",
                     insert_after_relocations="R_MIPS_26:callee", omit="false")
        omit = dict(first, offset="4", expected="2", omit="true", insert_after="",
                    insert_after_relocations="")
        clear = dict(omit, offset="8", expected="3", omit="false",
                     expected_relocations="R_MIPS_26:callee", replacement_relocations="-")
        project = screen["edited_body"]
        self.assertEqual(project(raw, [clear, first, omit], "test"),
                         [(5, refs), (6, refs), (5, ()), (4, ())])
        for change in (dict(expected="7"), dict(expected_relocations="-"), dict(offset="2")):
            with self.assertRaises(AssertionError):
                project(raw, [dict(first, **change)], "test")


if __name__ == "__main__":
    unittest.main()
