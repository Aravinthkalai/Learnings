
from pathlib import Path
import shutil
import argparse

ROOT = Path(__file__).resolve().parent

# Source file -> Destination folder
RULES = {
    # Interview preparation
    "2100+ Embedded Firmware Interview Questions.pdf":
        "12_Interview_Preparation",

    # Communication protocols
    "Communication Protocols.docx":
        "11_Communication_Protocols",

    "01_Programming/C_Programming/Communication Protocols.docx":
        "11_Communication_Protocols",

    "I2C SPI theory.pptx":
        "11_Communication_Protocols/I2C_SPI",

    # Automotive
    "08_Automotive/Automotive embedded system.pptx":
        "08_Automotive/Automotive_Fundamentals",

    "08_Automotive/FlexRay.pptx":
        "08_Automotive/Automotive_Protocols",

    "08_Automotive/LIN.pptx":
        "08_Automotive/Automotive_Protocols",

    # Embedded Linux notes
    "03_Embedded_Linux/Bootloader_U_Boot/Embedded_Linux_for_BBB_Notes_Claude_AI.docx":
        "03_Embedded_Linux/Linux_Internals",

    "03_Embedded_Linux/Bootloader_U_Boot/Embedded_Linux_for_BBB_Notes_Claude_AI.pdf":
        "03_Embedded_Linux/Linux_Internals",

    # BeagleBone Black boot files
    "03_Embedded_Linux/Bootloader_U_Boot/Angstrom-systemd-image-eglibc-ipk-v2012.12-beagleboard.rootfs.tar.xz":
        "10_Projects_Labs/BeagleBone_Black_Labs/Boot_Files",

    "03_Embedded_Linux/Bootloader_U_Boot/MLO-beaglebone-2013.04":
        "10_Projects_Labs/BeagleBone_Black_Labs/Boot_Files",

    "03_Embedded_Linux/Bootloader_U_Boot/u-boot-beaglebone-2013.04-r0.img":
        "10_Projects_Labs/BeagleBone_Black_Labs/Boot_Files",

    "03_Embedded_Linux/Bootloader_U_Boot/uEnv.txt":
        "10_Projects_Labs/BeagleBone_Black_Labs/Boot_Files",

    # Automotive test logs
    "08_Automotive/CAN_UDS/Elop_40_Vflash_Log_file.csv":
        "10_Projects_Labs/Automotive_Labs/Test_Logs",
}

# Additional folders to create
NEW_FOLDERS = [
    "11_Communication_Protocols",
    "11_Communication_Protocols/I2C_SPI",
    "12_Interview_Preparation",
    "08_Automotive/Automotive_Fundamentals",
    "08_Automotive/Automotive_Protocols",
    "10_Projects_Labs/BeagleBone_Black_Labs",
    "10_Projects_Labs/BeagleBone_Black_Labs/Boot_Files",
    "10_Projects_Labs/Automotive_Labs/Test_Logs",
]


def unique_destination(destination):
    """Generate a new filename if the destination already exists."""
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
        description="Organise existing Learnings notes."
    )

    parser.add_argument(
        "--apply",
        action="store_true",
        help="Move files. Without this option, only preview."
    )

    args = parser.parse_args()

    print("\n========== LEARNINGS ORGANISER ==========")

    if args.apply:
        print("MODE: APPLY - Files will be moved")
    else:
        print("MODE: PREVIEW - No files will be moved")

    print("Root:", ROOT)
    print("=" * 60)

    # Create required folders
    if args.apply:
        for folder in NEW_FOLDERS:
            (ROOT / folder).mkdir(parents=True, exist_ok=True)

    moved = 0
    skipped = 0

    for source_relative, destination_relative in RULES.items():

        source = ROOT / source_relative
        destination_folder = ROOT / destination_relative

        if not source.exists() or not source.is_file():
            print(f"[NOT FOUND] {source_relative}")
            skipped += 1
            continue

        if source.name.startswith("~$"):
            print(f"[SKIPPED TEMP FILE] {source.name}")
            skipped += 1
            continue

        destination_folder.mkdir(parents=True, exist_ok=True)

        destination = unique_destination(
            destination_folder / source.name
        )

        print(f"\nFROM: {source.relative_to(ROOT)}")
        print(f"TO:   {destination.relative_to(ROOT)}")

        if args.apply:
            shutil.move(str(source), str(destination))
            print("[MOVED]")
        else:
            print("[PREVIEW]")

        moved += 1

    print("\n" + "=" * 60)
    print("Files planned/moved:", moved)
    print("Files skipped/not found:", skipped)

    if not args.apply:
        print("\nNo files were moved.")
        print("Review the preview before applying.")
        print("\nRun this command to execute:")
        print("python organize_learnings.py --apply")
    else:
        print("\nFolder organisation completed successfully.")


if __name__ == "__main__":
    main()
