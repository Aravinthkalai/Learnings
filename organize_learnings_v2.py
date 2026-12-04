
from pathlib import Path
import shutil
import argparse

ROOT = Path(__file__).resolve().parent

# (Source path, Destination path)
MOVES = [
    # Communication protocols:
    # Keep the second document as the master.
    (
        "11_Communication_Protocols/Communication Protocols_2.docx",
        "11_Communication_Protocols/Communication_Protocols_Master.docx"
    ),
    (
        "11_Communication_Protocols/Communication Protocols.docx",
        "11_Communication_Protocols/Archive/Communication_Protocols_Old.docx"
    ),

    # BeagleBone Black comprehensive Embedded Linux notes.
    (
        "03_Embedded_Linux/Linux_Internals/Embedded_Linux_for_BBB_Notes_Claude_AI.docx",
        "03_Embedded_Linux/Board_Reference/BeagleBone_Black/Embedded_Linux_Complete_Study_Notes.docx"
    ),
    (
        "03_Embedded_Linux/Linux_Internals/Embedded_Linux_for_BBB_Notes_Claude_AI.pdf",
        "03_Embedded_Linux/Board_Reference/BeagleBone_Black/Embedded_Linux_Complete_Study_Notes.pdf"
    ),

    # BeagleBone Black boot process notes.
    (
        "03_Embedded_Linux/Bootloader_U_Boot/Embeded Linux Boot Process.docx",
        "03_Embedded_Linux/Bootloader_U_Boot/BeagleBone_Black/BeagleBone_Black_Boot_Process.docx"
    ),

    # Zephyr custom-board Device Tree notes.
    (
        "06_RTOS/Zephyr/Zephyr RTOS_mypc.docx",
        "06_RTOS/Zephyr/Device_Tree/Zephyr_Custom_Board_Device_Tree.docx"
    ),
]

NEW_FOLDERS = [
    "11_Communication_Protocols/Archive",

    "03_Embedded_Linux/Board_Reference",
    "03_Embedded_Linux/Board_Reference/BeagleBone_Black",
    "03_Embedded_Linux/Bootloader_U_Boot/BeagleBone_Black",

    "06_RTOS/Zephyr/Device_Tree",
    "06_RTOS/Zephyr/Examples",
    "06_RTOS/Zephyr/Installation",
]


def get_unique_destination(destination):
    """Prevent overwriting an existing file."""
    if not destination.exists():
        return destination

    counter = 2

    while True:
        candidate = destination.with_name(
            f"{destination.stem}_{counter}{destination.suffix}"
        )

        if not candidate.exists():
            return candidate

        counter += 1


def main():
    parser = argparse.ArgumentParser(
        description="Organise Learnings documents based on content."
    )

    parser.add_argument(
        "--apply",
        action="store_true",
        help="Apply the file movements."
    )

    args = parser.parse_args()

    print("\n========== LEARNINGS ORGANISER V2 ==========")
    print("Root:", ROOT)

    if args.apply:
        print("MODE: APPLY")
    else:
        print("MODE: PREVIEW")

    print("=" * 60)

    moved = 0
    missing = 0

    # Create folders only when applying.
    if args.apply:
        for folder in NEW_FOLDERS:
            (ROOT / folder).mkdir(parents=True, exist_ok=True)
            print("[FOLDER READY]", folder)

    for source_relative, destination_relative in MOVES:

        source = ROOT / source_relative
        destination = ROOT / destination_relative

        if not source.exists() or not source.is_file():
            print("\n[NOT FOUND]", source_relative)
            missing += 1
            continue

        destination = get_unique_destination(destination)

        print("\nFROM:", source.relative_to(ROOT))
        print("TO:  ", destination.relative_to(ROOT))

        if args.apply:
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.move(str(source), str(destination))
            print("[MOVED]")
        else:
            print("[PREVIEW]")

        moved += 1

    print("\n" + "=" * 60)
    print("Files planned/moved:", moved)
    print("Files missing:", missing)

    if args.apply:
        print("\nOrganisation completed.")
    else:
        print("\nNo files were changed.")
        print("Review the preview before applying.")
        print("\nTo execute:")
        print("python organize_learnings_v2.py --apply")


if __name__ == "__main__":
    main()
