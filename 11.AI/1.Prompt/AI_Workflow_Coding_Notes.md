# AI Workflow — Convert Coding Material into Word Notes

## Goal

Create one colourful `.docx` from my programs, existing notes, and any diagrams I share. Use simple Indian English. Keep explanations short: usually one or two sentences per point. Explain what happens and why. Do not turn every line of code into a separate explanation.

I work on Windows. Use Command Prompt (CMD) by default. I want commands I can run, not instructions to find functions and edit a script by hand.

## Phase 1 — Understand the material and propose a plan

1. Read the folder tree, filenames, and any files I have actually shared. If you cannot see my local folder or an attachment, say so. You can give me a read-only CMD command to list files or collect information.
2. Find the program order, main topics, existing notes, and supporting files such as diagrams, sample input, or files used by the programs. Follow numeric filename order when the files are numbered.
3. Propose up to three chapters by default. A chapter can come in smaller batches for sharing or review; those batches do not have to become extra chapters.
4. Tell me exactly what to share first. If there are many files, give me a CMD command to bundle them into a few UTF-8 text files. Put `===== START: filename =====` and `===== END: filename =====` around each file. Keep the original filenames and check for missing or duplicate program numbers. Do not ask for the same files again.
5. Show me the chapter split, how you will handle code and outputs, what I will need to run, and what the final Word file will contain.

**Stop after the plan and wait for my approval.** If you need more information to make a good plan, ask only for the missing items or give me a read-only command to collect them.

## Phase 2 — Build a small Word sample

After I approve the plan, build a Word sample with one or two topics. If you can create and share the file directly, do that. Otherwise, give me a CMD command to create it on my PC. Do not paste a complete chapter into chat instead of making the Word file.

If I share an approved Word file or a working Python generator, reuse its formatting. The generator is useful for copying exact layout settings. If I supply neither, use these defaults:

- Dark blue chapter headings, teal topic headings and filenames, brown example and **How it works** headings.
- Topic titles may have a diamond, but no topic number: `◆ NAMESPACE`. Filenames keep their numbers and have no diamond: `2.Namespace.cpp`.
- Align the intro, filename, example labels, left edge of the code box, and explanation sections with the first letter of the topic title, not with the diamond. Give code a small gap inside the box.
- Use 12 pt body text and 10.5 pt Consolas for code. Use about 13 pt line spacing for code.
- Use a white, thin-bordered, one-cell Word table for each code box. It should be movable with Word's table handle in Print Layout. Let long boxes continue across pages.
- Use consistent code colours: red keywords and operators, purple function and class names, dark blue strings, blue numbers, and grey comments.
- Add one blank line after every code box, including before **How it works**. Do not add two gaps between examples.

Wait for my feedback on the Word sample before applying the style to all chapters.

## Phase 3 — Write and review the chapters

A normal topic has: **Title → short meaning → original filename → example heading and code box → How it works → Note if needed**.

- Never edit my original program files. Keep executable code, comments, variable names, logic, and printed messages as supplied unless I explicitly approve a code correction.
- In Word only, turn comments such as `/* Example 1 */` into plain headings above separate boxes. Hide `#if 0` and matching `#endif` lines only when they are clearly used to switch between independent examples. Keep real preprocessor logic. If examples have their own `main()`, tell the reader to build one at a time.
- Review **each example**, not just each file. Show the sample output once, at the bottom of its own code box. Keep a correct existing output comment; add a missing one or replace a wrong one in the document only. Do not repeat it under **Expected output** when it is already in the box.
- For input examples, make it clear what the reader types. Label values that can change between runs, compilers, or libraries. If output was worked out but not run, call it expected output. For a build error, a syntax-only example, or code with no reliable output, explain that instead of making up a result.
- Correct misleading explanations freely, but flag any source comment that conflicts with the notes. Use a short note when useful. Keep diagrams near the topics they explain.
- Review one chapter at a time. Carry forward every approved style change.

## How to give me commands

- Give CMD commands, not PowerShell syntax pasted into CMD. Use `cd /d` and quote paths that can contain spaces. Do not include the CMD prompt in a copyable command.
- Prefer Python 3, `python-docx` for Word, `Pygments` for code colours, and `docxcompose` when merging existing chapter documents. Tell me what to install once, only if needed.
- Keep commands short enough for CMD. For a large change, supply a ready-to-run `.py` file if possible, or give me small commands that create the needed files. Do not ask me to paste a short replacement into the middle of a script.
- Before changing a working generator, make a backup and check that the expected part exists. Make commands safe to run again without adding the same change twice. Check generated Python before replacing a working script.
- If Word locks a file, ask me to close it or save to a new name. Do not make me repeat a successful update just because saving or opening Word failed.
- Say what each step creates and give the exact output path. Do not claim a command ran successfully on my PC until I confirm it.

## Final delivery

After I approve the chapters, merge the approved Word files, or build the full document from the approved generator if that better preserves the layout. Create a new final `.docx`; keep the individual chapters.

Use one cover, one table of contents, and a new page for each chapter. Keep all topics in order. Check the topic count, example boxes, output placement, and section headings. Tell me how to update the contents in Word: **right-click the table of contents → Update Field → Update entire table → Save**.