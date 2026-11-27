main.dol split generator (used once to create config/GM2E8P/splits.txt).

1. With a sections-only splits.txt, run dtk (ninja) so build/GM2E8P/asm/auto_*.s exists.
2. python3 -I parse_asm.py <that asm dir> objs.pkl      (objects + relocation references)
3. python3 -I mksplits.py objs.pkl bounds.txt splits.txt report.txt

bounds.txt holds the hand-chosen .init/.text unit starts (SMB1 decomp file order, SDK/MSL/TRK
object names, string/__FILE__ evidence for the Sega files) plus overrides (PLACE, DATAUNIT,
DATA, RANGE). mksplits attributes every data symbol to the unit(s) whose code references it
(directly, via data->text references, or transitively through referencing data) with a monotone
DP over the link order; report.txt lists globals placed away from their only referencing unit.
