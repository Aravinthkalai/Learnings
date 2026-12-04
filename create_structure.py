
#!/usr/bin/env python3

from pathlib import Path

ROOT = Path(__file__).resolve().parent

STRUCTURE = {
    "01_Programming": [
        "C_Programming",
        "Modern_CPP",
        "Python",
        "Shell_Scripting",
        "Linker_ELF",
    ],
    "02_Computer_Architecture": [
        "ARM_Architecture",
        "Memory_Management",
        "Interrupt_Controllers",
        "DMA_and_Cache",
    ],
    "03_Embedded_Linux": [
        "Linux_Internals",
        "Bootloader_U_Boot",
        "Device_Tree",
        "Kernel_Build",
        "Yocto",
        "Buildroot",
    ],
    "04_Linux_Device_Drivers": [
        "Driver_Model",
        "Character_Drivers",
        "Platform_Drivers",
        "Interrupts",
        "DMA",
        "Power_Management",
        "Driver_Subsystems",
    ],
    "05_Debugging_Testing": [
        "GDB",
        "JTAG_OpenOCD",
        "Kernel_Debugging",
        "Kernel_Testing",
    ],
    "06_RTOS": [
        "Zephyr",
        "FreeRTOS",
        "QNX",
        "RTOS_Concepts",
    ],
    "07_Virtualization": [
        "Hypervisor_Architecture",
        "KVM_QEMU",
        "Xen",
        "ARM_Virtualization",
    ],
    "08_Automotive": [
        "CAN_UDS",
        "Automotive_Ethernet",
        "SOME_IP",
        "AUTOSAR",
        "Functional_Safety",
    ],
    "09_Security_Boot": [
        "TrustZone",
        "Secure_Boot",
        "MCUboot",
        "Firmware_Update",
    ],
    "10_Projects_Labs": [
        "Linux_Driver_Labs",
        "ARM_QEMU_Labs",
        "Bootloader_Labs",
        "Automotive_Labs",
    ],
}


def create_readme(folder: Path, title: str):
    readme = folder / "README.md"

    if readme.exists():
        print(f"[SKIP] {readme.relative_to(ROOT)}")
        return

    content = f"""# {title}

## 1. Introduction

## 2. Architecture

## 3. Internal Working

## 4. Important Concepts

## 5. APIs and Data Structures

## 6. Practical Implementation

## 7. Code Examples

## 8. Debugging and Troubleshooting

## 9. Automotive Applications

## 10. Interview Questions

## 11. References

"""

    readme.write_text(content, encoding="utf-8")
    print(f"[CREATED] {readme.relative_to(ROOT)}")


def main():
    print(f"\nCreating learning structure in: {ROOT}\n")

    for category, topics in STRUCTURE.items():
        category_path = ROOT / category
        category_path.mkdir(parents=True, exist_ok=True)

        print(f"\n[ CATEGORY ] {category}")

        for topic in topics:
            topic_path = category_path / topic
            topic_path.mkdir(parents=True, exist_ok=True)

            create_readme(topic_path, topic.replace("_", " "))

    # Create root README without overwriting existing content
    root_readme = ROOT / "README.md"

    if not root_readme.exists():
        lines = [
            "# Embedded Systems and BSP Learning Repository",
            "",
            "Personal technical notes, practical exercises and references.",
            "",
            "## Learning Topics",
            "",
        ]

        for category, topics in STRUCTURE.items():
            lines.append(f"### {category.replace('_', ' ')}")
            lines.append("")

            for topic in topics:
                relative = f"{category}/{topic}/README.md"
                lines.append(f"- [{topic.replace('_', ' ')}]({relative})")

            lines.append("")

        root_readme.write_text("\n".join(lines), encoding="utf-8")
        print("\n[CREATED] README.md")
    else:
        print("\n[SKIP] Existing root README.md preserved")

    print("\n===================================")
    print("Learning folder structure created!")
    print("===================================")


if __name__ == "__main__":
    main()
