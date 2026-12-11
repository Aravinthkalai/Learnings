import re
from copy import deepcopy
from datetime import datetime
from io import BytesIO
from pathlib import Path
from zipfile import ZipFile

from docx import Document
from docx.oxml import OxmlElement
from docx.oxml.ns import qn
from docx.shared import Pt, RGBColor
from docx.table import Table
from docx.text.paragraph import Paragraph
from lxml import etree
from pygments.lexer import bygroups, inherit
from pygments.lexers import CppLexer
from pygments.token import Comment, Keyword, Name, Number, Operator, String, Whitespace


ROOT = Path(__file__).resolve().parent
NOTES = ROOT / "Notes"
doc = Document(NOTES / "C++ Notes - Complete.docx")
BULLET = chr(0x25C9)


def require(condition, message):
    if not condition:
        raise SystemExit(message + " No revised file was saved.")


def once(text, old, new, where):
    require(text.count(old) == 1, f"{where}: expected code did not match")
    return text.replace(old, new, 1)


class WordCppLexer(CppLexer):
    tokens = {
        "macro": [
            (r'(include)([ \t]*)(<[^>\n]+>|"[^"\n]+")',
             bygroups(Comment.Preproc, Whitespace, Comment.PreprocFile)),
            inherit,
        ],
    }


lexer = WordCppLexer()


def run_with_style(p, text, properties):
    run = p.add_run(text)
    if properties is not None:
        run._r.insert(0, deepcopy(properties))
    return run


def plain(p, text):
    properties = p.runs[-1]._r.rPr if p.runs else None
    p.clear()
    run_with_style(p, text, properties)


def code_text(table):
    require(len(table.rows) == 1 and len(table.columns) == 1,
            "A code box is not a one-cell table")
    paragraphs = table.cell(0, 0).paragraphs
    require(len(paragraphs) == 1, "A code box has an unexpected paragraph layout")
    return paragraphs[0].text


def write_code(table, text):
    p = table.cell(0, 0).paragraphs[0]
    base = next((r._r.rPr for r in p.runs if r.text and r._r.rPr is not None), None)
    tokens = list(lexer.get_tokens_unprocessed(text))
    require("".join(value for _, _, value in tokens) == text,
            "Code colouring did not preserve the full text")
    names = {"std"} | {
        value for _, token, value in tokens
        if token in Name.Class or token in Name.Namespace
    }
    p.clear()
    for pos, token, value in tokens:
        shade = "202124"
        if token in String or token in Comment.PreprocFile:
            shade = "0A3069"
        elif token in Comment.Preproc or token in Keyword or token in Operator:
            shade = "CF222E"
        elif token in Comment:
            shade = "546275"
        elif token in Number:
            shade = "0550AE"
        elif token in Name and (
            value in names or token in Name.Function
            or text[pos + len(value):].lstrip().startswith("(")
        ):
            shade = "6639BA"
        run = run_with_style(p, value, base)
        run.font.name = "Consolas"
        run.font.size = Pt(10.5)
        run.font.color.rgb = RGBColor.from_string(shade)


groups = {}
current = []
for item in doc.iter_inner_content():
    if isinstance(item, Paragraph) and item.style.name in ("Heading 1", "Heading 2"):
        current = []
    if isinstance(item, Paragraph):
        match = re.fullmatch(r"(\d+)\..+\.cpp", item.text.strip(), re.I)
        if match:
            number = int(match[1])
            require(number not in groups, f"Duplicate program label {number}")
            current = groups[number] = []
    current.append(item)

require(list(groups) == list(range(1, 52)), "Program labels are not in the expected order")
require(sum(p.style.name == "Heading 1" for p in doc.paragraphs) == 3,
        "Expected three chapter headings")
require(sum(p.style.name == "Heading 2" for p in doc.paragraphs) == 51,
        "Expected 51 topic headings")
boxes = {n: [item for item in items if isinstance(item, Table)] for n, items in groups.items()}
require(all(boxes.values()), "At least one program has no code box")
for n, count in {12: 1, 15: 1, 16: 1, 18: 1, 28: 2, 30: 2, 33: 1,
                 40: 3, 41: 1, 42: 1, 44: 2, 45: 2}.items():
    require(len(boxes[n]) == count, f"Program {n}: unexpected number of code boxes")

original = {(n, i): code_text(t) for n, tables in boxes.items()
            for i, t in enumerate(tables, 1)}
updated = original.copy()


def change(n, i, old, new):
    updated[n, i] = once(updated[n, i], old, new, f"Program {n}, box {i}")


def header(text, name):
    if re.search(r"(?m)^\s*#\s*include\s*<" + re.escape(name) + r">", text):
        return text
    match = re.search(r"(?m)^[ \t]*#[ \t]*include[^\n]*\n", text)
    require(match is not None, f"Could not find an include line for <{name}>")
    return text[:match.end()] + f"#include <{name}>\n" + text[match.end():]


def sample(code, text):
    code = re.sub(r"/\*\s*Output(?:\d+|\b)[\s\S]*?\*/\s*$", "", code, count=1)
    return code.rstrip() + "\n\n/*\n" + text.strip("\n") + "\n*/"


def paragraphs(n):
    return [p for p in groups[n] if isinstance(p, Paragraph)]


def point(p, text, marker_style, text_style):
    prefix = BULLET + ("\t" if "\t" in p.text[:4] else "  ")
    p.clear()
    run_with_style(p, prefix, marker_style)
    run_with_style(p, text, text_style)


def lesson(n, lines):
    points = [p for p in paragraphs(n) if p.text.startswith(BULLET)]
    require(bool(points), f"Program {n}: How it works points not found")
    marker = points[0].runs[0]._r.rPr
    body = points[0].runs[-1]._r.rPr
    anchor = points[-1]
    for i, text in enumerate(lines):
        if i < len(points):
            p = points[i]
        else:
            node = deepcopy(anchor._p)
            anchor._p.addnext(node)
            p = anchor = Paragraph(node, anchor._parent)
        point(p, text, marker, body)
    for p in points[len(lines):]:
        p._p.getparent().remove(p._p)
    return anchor if len(lines) > len(points) else points[len(lines) - 1]


def note(n, text, append=False):
    items = paragraphs(n)
    matches = [i for i, p in enumerate(items) if p.text.strip() == "Note"]
    require(len(matches) == 1 and matches[0] + 1 < len(items),
            f"Program {n}: Note not found")
    p = items[matches[0] + 1]
    plain(p, p.text.rstrip() + " " + text if append else text)


# Chapter 1: initialise the member and show a fractional average.
change(12, 1, "int public_Test_variable;", "int public_Test_variable{0};")
change(12, 1, "avg = tot/3;", "avg = tot / 3.0f;")
updated[12, 1] = sample(updated[12, 1], """
Expected console (type Sample, then 70, 80 and 76):
Enter name :
Sample
Enter 3 marks :
70
80
76
Name : Sample
M1   : 70
M2   : 80
M3   : 76
Total : 226
Average : 75.3333
Before updating the public test variable using :: operator: 0
After updating the public test variable using :: operator: 20
""")
lesson(12, [
    "Declare display() inside student. Use student::display() to define it outside the class.",
    "The function still works on the current student object. Inside display(), student::public_Test_variable refers to this object's member, not a shared value.",
    "The member starts at 0. display() prints it, changes it to 20, and prints it again.",
    "Dividing by 3.0f keeps the decimal part. With marks 70, 80 and 76, the average is about 75.33.",
])
note(12, "The sample assumes valid marks are entered. Each student object has its own public_Test_variable.")

for n in (15, 16):
    change(n, 1, "math(math &x)", "math(const math &x)")
lesson(15, [
    "math o(10,20); creates o using the constructor with two integers.",
    "math o1 = o; uses the copy constructor to create a new object. It does not assign to an object that already exists.",
    "The copy constructor takes const math&. It can read a const or non-const source without changing it.",
    "It copies a and b. Each object calculates its own c when add() runs, so both print 30.",
])
note(15, "For this example, const math original(10,20); followed by math copy = original; also works.")
lesson(16, [
    "math o1; calls the default constructor. It sets a and b to 0.",
    "math o2(10,20); calls the constructor with two integers.",
    "math o3(o2); calls the copy constructor. Its const math& parameter lets it copy from const objects too.",
    "The three add() calls print 0, 30 and 30.",
])
note(4, "Call pop_back() only when the string is not empty. In this example, push_back() adds a character before pop_back() runs.", append=True)

# Chapter 2: access modes, increment, virtual dispatch and references.
for n in (18, 19, 20):
    updated[n, 1] = re.sub(
        r"/\*son having[\s\S]*?\*/",
        "/* Public inheritance keeps public members public and protected members protected. */",
        updated[n, 1],
        count=1,
    )

anchor = lesson(18, [
    "son has one direct base class, father. With public inheritance, main() can call the public house() function on a son object.",
    "son adds car() as its own function. The object o calls house() first and car() next.",
    "The inheritance mode controls how base members can be reached through the derived class. A private base member still belongs to the base part of the object; the derived class cannot access it directly.",
])
access = doc.add_table(rows=4, cols=4)
access.style = "Table Grid"
rows = [
    ("Inheritance mode", "Base public", "Base protected", "Base private"),
    ("public", "Public", "Protected", "No direct access"),
    ("protected", "Protected", "Protected", "No direct access"),
    ("private", "Private", "Private", "No direct access"),
]
for i, row in enumerate(rows):
    for j, text in enumerate(row):
        cell = access.cell(i, j)
        cell.paragraphs[0].add_run(text).bold = i == 0
indent = boxes[18][0]._tbl.tblPr.find(qn("w:tblInd"))
if indent is not None:
    access._tbl.tblPr.insert_element_before(deepcopy(indent), "w:tblLook")
anchor._p.addnext(access._tbl)

require("void operator ++()" in original[28, 2] and
        "void operator ++(int)" in original[28, 2],
        "Program 28: increment example not found")
updated[28, 2] = """#include <iostream>

class box
{
    int x{0};

public:
    int value() const { return x; }

    box& operator++()
    {
        ++x;
        return *this;
    }

    box operator++(int)
    {
        box old = *this;
        ++x;
        return old;
    }
};

int main()
{
    box o;
    box& current = ++o;
    std::cout << "After prefix: " << current.value() << '\\n';

    box old = o++;
    std::cout << "Postfix kept: " << old.value() << '\\n';
    std::cout << "Current value: " << o.value() << '\\n';
}

/*
Expected output:
After prefix: 1
Postfix kept: 1
Current value: 2
*/"""
lesson(28, [
    "Example 1 shows two constructors. One box starts at 0 and the other starts at 20.",
    "In Example 2, ++o increases x first and returns the updated object by reference. current is another name for o.",
    "o++ saves a copy before increasing x. The returned copy still holds 1, while o now holds 2.",
    "The unused int parameter tells C++ that this overload is for postfix increment.",
])

change(30, 1, "derived1 d2;", "derived2 d2;")
updated[30, 1] = re.sub(
    r"/\*\s*If the keyword virtual is mentioned[\s\S]*?\*/",
    "// show() is not virtual, so a call through base* uses base::show().",
    updated[30, 1],
    count=1,
)
lesson(30, [
    "Example 1 uses a derived1 object and a derived2 object. Because show() is not virtual, both calls through base* run base::show().",
    "Example 2 makes show() virtual. The same kind of pointer now calls the version for the object it points to.",
])
note(30, "A virtual function does not disable the base implementation. If a derived class does not override it, the inherited implementation can still run.")

change(33, 1, "virtual void debit_credit() = 0;",
       "virtual void debit_credit() = 0;\n        virtual ~bank() = default;")
change(33, 1, "bank *o = new hdfc();\n    o->debit_credit();",
       "hdfc obj;\n    bank& o = obj;\n    o.debit_credit();")
lesson(33, [
    "bank declares debit_credit() as pure virtual. hdfc and IB each provide a version.",
    "main() creates a local hdfc object and uses it through a bank reference. The call runs the hdfc version.",
    "The local object is destroyed when main() ends. This example does not need new or delete.",
])
note(33, "The virtual destructor lets a derived object be destroyed correctly if it is ever deleted through a bank pointer. This example uses a reference and does not do that.")

note(40, "A value capture stores a copy in the lambda object. A reference capture uses the original variable. If the lambda runs after that local variable is gone, using the reference is invalid. This matters when you save a lambda for a callback.", append=True)

# Chapter 3: macro, character checks, exceptions and files.
change(41, 1, "#define rectangle(length, breadth) (length * breadth)",
       "#define rectangle(length, breadth) ((length) * (breadth))")
updated[41, 1] = updated[41, 1].replace(
    "/*Returns compiler version*/", "/* Reports the C++ standard mode. */")
note(41, "The parentheses make a call such as rectangle(2 + 3, 4) work as intended. For normal calculations, prefer a function or a constexpr function.", append=True)

text = updated[42, 1]
text, count = re.subn(
    r"(?m)^([ \t]*)if\(isalnum\(a\[i\]\)\)",
    r"\1const auto ch = static_cast<unsigned char>(a[i]);\n\1if(std::isalnum(ch))",
    text,
)
require(count == 1, "Program 42: first character check not found")
text, count = re.subn(
    r"\b(isalpha|isdigit|isupper|islower)\(a\[i\]\)",
    r"std::\1(ch)",
    text,
)
require(count == 4, "Program 42: expected four more character checks")
updated[42, 1] = text
note(42, "The <cctype> functions accept EOF or values representable as unsigned char. Cast a byte from a char array before the check so a negative signed char is not passed.", append=True)

text = updated[44, 2]
pattern = r"(?m)^[ \t]*if\s*\(x\s*==\s*1\s*&&\s*y\s*==\s*1\s*\)\s*\{\s*throw\s+1\.2;\s*\}[ \t]*\n"
matches = list(re.finditer(pattern, text))
require(len(matches) == 1, "Program 44: the double exception branch was not found")
m = matches[0]
text = text[:m.start()] + text[m.end():]
text = once(text, "    if(y == 1)", m[0] + "    if(y == 1)", "Program 44")
for a, b, result in [
    (25, 0, "Error No: 1 can't divide by zero"),
    (1, 1, "Error No: 1.2 one div by one is one"),
    (25, 1, "General catch handbler:"),
    (0, 5, "Error No: A Zero divide by anything is zero"),
    (25, 4, "6"),
]:
    pass
runs = [
    (25, 0, "Error No: 1 can't divide by zero"),
    (1, 1, "Error No: 1.2 one div by one is one"),
    (25, 1, "General catch handbler:"),
    (0, 5, "Error No: A Zero divide by anything is zero"),
    (25, 4, "6"),
]
updated[44, 2] = sample(text, "Expected console (C++17; each pair is a separate run):\n\n" +
    "\n\n".join(f"Enter A :\n{a}\nEnter B :\n{b}\nDiv : {result}" for a, b, result in runs))
lesson(44, [
    "In Example 1, enter 25 and 0. The program throws a string before dividing. The matching catch block prints the message.",
    "Example 2 checks x == 1 and y == 1 first. It throws a double, which goes to catch(double). Other cases with y == 1 throw a string and go to catch (...).",
    "If y is 0, it throws an int. If x is 0 and y is neither 0 nor 1, it throws a char. Otherwise it uses integer division.",
])
note(44, "In C++17 and later, Div : is printed before division() runs in Example 2. The primitive throws show how matching works. In application code, use types such as std::runtime_error for errors you want to catch as std::exception.")

require("ofstream o(" in original[45, 1] and "ifstream MyReadFile(" in original[45, 2],
        "Program 45: the file examples did not match")
private_values = set(re.findall(r"(?<!\d)\d{10}(?!\d)", original[45, 1] + "\n" + original[45, 2]))
require(bool(private_values), "Program 45: could not identify the old contact value")
updated[45, 1] = """#include <fstream>
#include <iostream>

int main()
{
    std::ofstream file("test.txt", std::ios::trunc);
    if (!file.is_open())
    {
        std::cerr << "Could not open test.txt for writing.\\n";
        return 1;
    }

    file << "Sample Student\\nSample City\\nTRAINING-001\\n";
    file.close();
    if (!file)
    {
        std::cerr << "Could not finish writing test.txt.\\n";
        return 1;
    }
}

/*
Expected result: test.txt contains three lines. No console output on success.
Sample Student
Sample City
TRAINING-001
*/"""
updated[45, 2] = """#include <fstream>
#include <iostream>
#include <string>

int main()
{
    std::ifstream file("test.txt");
    if (!file.is_open())
    {
        std::cerr << "Could not open test.txt for reading.\\n";
        return 1;
    }

    std::string line;
    while (std::getline(file, line))
    {
        std::cout << line << '\\n';
    }
    if (file.bad() || !file.eof())
    {
        std::cerr << "Could not finish reading test.txt.\\n";
        return 1;
    }
}

/*
Expected output after running the writing example:
Sample Student
Sample City
TRAINING-001
*/"""
lesson(45, [
    "Both examples use test.txt in the working folder. is_open() checks whether opening the file succeeded.",
    "Example 1 uses ios::trunc, which replaces old content. Use ios::app if you want to append instead. It explicitly closes the stream so it can also check for write or close errors.",
    "Example 2 reads one full line at a time. Reaching the end is normal. The check after the loop reports a read error instead of treating it as a normal end.",
    "A file stream closes automatically when it goes out of scope if it is still open. This is a simple example of RAII.",
])
note(45, "The examples use dummy data. Run the writing example in a test folder so it does not replace a file you need.")

for key, text in list(updated.items()):
    n, _ = key
    if n in {2, 3, 4, 10, 11, 12, 34, 35, 38, 44, 51}:
        code_only = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "", text)
        if re.search(r"\b(?:string|getline)\b", code_only):
            updated[key] = header(text, "string")
updated[43, 1] = header(updated[43, 1], "cstdlib")

for (n, i), text in updated.items():
    if text != original[n, i]:
        write_code(boxes[n][i - 1], text)

covers = [p for p in doc.paragraphs if p.text.strip().startswith("Complete Edition")]
require(len(covers) == 1, "Cover subtitle not found")
plain(covers[0], "51 Foundational C++ Examples  " + chr(8226) + "  3 Chapters")
doc.core_properties.title = "C++ Notes - Revised"

# Check before writing a new file. Do not print any contact value.
buf = BytesIO()
doc.save(buf)
with ZipFile(buf) as archive:
    for name in archive.namelist():
        if not name.startswith("word/") or not name.endswith(".xml"):
            continue
        raw = archive.read(name)
        tree = etree.fromstring(raw)
        joined = "".join(tree.itertext())
        require(not any(v.encode("ascii") in raw or v in joined for v in private_values),
                "Old contact data is still present in the Word XML")

out = NOTES / "C++ Notes - Revised.docx"
if out.exists():
    stamp = datetime.now().strftime("%Y%m%d-%H%M%S-%f")
    out = out.with_name(f"{out.stem} - {stamp}{out.suffix}")
with out.open("xb") as handle:
    handle.write(buf.getvalue())

print("Created:", out)
print("Checked: 3 chapters, 51 topics, and old contact data absent from Word text.")
print("C++ sample outputs are expected results, not compiler-verified results.")
