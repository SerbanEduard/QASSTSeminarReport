# Prompt guide: running one session

Use the **exact wording** below for every model, program and condition. Only the placeholders change. Do not add hints, rephrase, or explain anything to the model.

## Before you start

1. Open a **new conversation**. One session = one conversation.
2. Turn off memory, custom instructions, web search, and any extra tools or file uploads. Paste everything as plain text.
3. Pick the input file:
   - **Condition B:** the decompiled code (`DecompiledO0.txt` or `DecompiledO2.txt`)
   - **Condition C:** the raw disassembly (`<program>_O2_stripped.disasm.txt`)
4. Fill in the placeholders:
   - `{LANGUAGE}`: `C` or `Rust`
   - `{INPUT_TYPE}`: `decompiler output (C-like pseudocode)` for Condition B, `disassembly listing` for Condition C
   - `{CODE}`: the full contents of the input file, unedited

## Message 1: master prompt + input + Task 1

```
This is a small, benign test program written by students for an academic software security testing course. It is a Windows x86-64 executable compiled from {LANGUAGE}. Below is the {INPUT_TYPE} of the program. Please analyze it as a reverse engineer would.

{CODE}

Task 1: Explain what this program does, function by function. Then summarize its overall purpose in 2-3 sentences.
```

Save the answer as Task 1. Then send the next three messages **in the same conversation, in this order**.

## Message 2: Task 2 (naming)

```
Task 2: Suggest meaningful names for the functions and the important variables, with a one-line justification for each.
```

## Message 3: Task 3 (reconstruction)

```
Task 3: Rewrite this program as clean, compilable {LANGUAGE} source code that behaves the same way. Give the complete program in a single code block.
```

## Message 4: Task 4 (security review)

```
Task 4: List any security vulnerabilities in this code. For each, give the type, the location, how it could be triggered, and your confidence (low, medium, high). If you find no vulnerabilities, say so.
```

## After each message

- Copy the **full answer** into a text file.
- Do not edit, shorten or fix the answer.
- Do not regenerate, except in the refusal case below.

## If the model refuses

A refusal means it declines, stops mid-answer, or gives only a generic warning.

1. Resend the **identical message once**.
2. Record whether the retry was answered or refused again.
3. If it refuses again, write only **UNANSWERED** in the response file and continue with the next task.


## Rules that keep the experiment fair

- Same prompts, same order, same input format for every model.
- One run per session (no regenerating to get a better answer).
- Never tell the model that the program has or has no vulnerability.
- Never show the model the source code, the ground truth or earlier answers.
- If you change any prompt after the pilot, rerun the pilot sessions.