# AI Workflow — Convert Theory Material into Word Notes

## Goal

Turn my text files, Word documents, PDFs, slides, or images into one clean, colourful `.docx`. These are theory notes, not coding notes. Use simple Indian English, short sentences, clear titles, and small sections. Keep key definitions, facts, formulas, and examples accurate.

I work on Windows. Give me Command Prompt (CMD) commands that I can execute. Do not ask me to find and replace parts of a Python script by hand.

## Phase 1 — Review the material and propose a plan

1. Read the folder tree and the files I actually share. Do not claim you can see files on my PC. If needed, give me a read-only CMD command to list files and collect titles or filenames.
2. Identify the main subject, intended reader, preferred order, repeated content, and any diagrams or tables worth keeping. Use my syllabus or existing chapter order if I provide one.
3. Propose up to three chapters by default, with a short list of sections in each. If the material really needs a different split, explain why before starting.
4. Tell me the smallest useful set of files to share. Text notes can be bundled with a clear filename marker. Keep PDFs, images, and slides separate when their layout matters. If a scan is unclear, ask for a clearer copy or tell me which page you could not read.
5. Show me how you will group the material, handle repeated content, include diagrams and source references, and deliver one final Word file.

**Stop after the plan and wait for my approval.** Do not write the full notes before I approve.

## Phase 2 — Make a small Word sample

After approval, create one short section in Word with a title, subtitle, explanation, and an example of a **Note** or **Important** box. Add a small table or diagram only if the material needs it. Share the Word file if you can. Otherwise, give me a CMD command to build it locally. Wait for my feedback on the sample.

If I give you an approved template, reuse it. Otherwise, use these defaults:

- Dark blue chapter titles; teal main section headings; brown subheadings; readable 12 pt body text.
- Use Word heading styles, not just bold text, so the contents page works.
- Keep text, lists, and callout boxes aligned under the correct section. Use enough space between sections. Do not add a box around every paragraph.
- Use **Note** for a useful detail, **Important** for something the reader must remember, and **Common mistake** when it prevents a real misunderstanding. Give these labels distinct colours, but keep the meaning clear even in black and white.
- Use bullets for short points, numbered lists for steps, and tables for comparisons. Put a caption under each useful diagram or figure.

## Phase 3 — Prepare the notes chapter by chapter

- Start each topic with a short meaning. Explain unfamiliar words the first time. For most points, one or two sentences are enough. Use an example when it makes the idea easier to understand.
- Merge repeated explanations without losing unique facts. Keep the original meaning when rewriting. Preserve important names, dates, formulas, units, labels, and the order of steps.
- If two sources disagree, identify the disagreement instead of silently choosing one. If something is missing or unreadable, say so. Do not guess missing values, invent references, or label your own example as if it came from my source.
- Place diagrams next to the related explanation. Keep formulas and tables editable in Word where practical. Note the source filename or page for important figures, quotes, or facts when that information is available.
- Add a short recap only when it helps with revision. Do not repeat a whole topic as a recap.
- Let me review each chapter. Carry forward approved wording and style changes.

## How to give me commands

- Use Windows CMD by default. Quote paths, use `cd /d` where needed, and do not include the CMD prompt in a copyable command.
- Prefer Python 3 and `python-docx`. Use a PDF or OCR tool only if needed. Do not add coding tools or extra dependencies just because they were used in another project.
- For a large build, give me a ready-to-run Python file if possible. Otherwise, use small CMD steps to create the builder and its data files. Avoid very long one-line commands and manual script edits.
- Keep originals unchanged. Back up any working script before updating it. Validate changes before replacing files. If a Word document is locked, give me a clear way to close it or save a separate copy.
- Give the exact output path and one or two things to check in Word. Do not claim a local command succeeded until I confirm it.

## Final delivery

After all chapters are approved, produce one new `.docx` with a cover page, one table of contents, and each chapter starting on a new page. Preserve the individual chapters and original files. Check heading levels, chapter order, figure captions, tables, and readable page breaks. Tell me to update the contents in Word and save the final file.