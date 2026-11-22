# OBJECTIVE 8 -  Reversing Introduction #
Difficulty: ❄️❄️

[Direct Link](https://reversing.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Poinsettia McMittens in the Grand Gallery is guarding a diagnostic program the dig crew pulled off a console. Find out what it's really checking, and what it's hiding.

#
## HINTS: ##
<details>
  <summary>Hints provided for Objective 8</summary>
  
>-	Start where the program reads your input, then follow what it does with it. A hidden path usually sits behind a small piece of math: work out what happens to your number and what the result is compared against.
>-  H
  
</details>

#  

## PROCEDURE : ##

We are presented with the **Ghidra Binary Analysis Learning Platform** - it looks like we're going to be guided through this objective step by step.

#### Step 1: Understand the Program Purpose ####
>First, let's understand for what system the program was compiled for. Use the 'Strings' tab to examine the embedded strings in the binary. What system was the program compiled for? Copy the whole string that indicates the system or compiler version.

The Strings tab shows us a lot of strings extracted from the binary.  One of the strings reads `GCC: (Ubuntu 9.4.0-1ubuntu1~20.04.2) 9.4.0` and this is the answer we're looking for.

### Step 2: Find the Entry Point ###
>In the 'Decompilation' tab, select and load the 'main' function. This is the program's entry point. Look at the decompiled code and identify which function handles the user's menu choice. What is the name of the function called from main that processes the user input? (Enter just the function name without parentheses)

Following the instructions, we can navigate to the 'Decompilation' tab and select `main` in the dropdown menu.  This loads the decompiled code for that function.  It's apparent that the `main` function displays a menu and waits for the user's input.  At the end of this function we see a linel `func_choice(local_14);` - this appears to be calling a function `func_choice` to get the user's input.

### Step 3: Trace the Control Flow ###
>Now decompile the 'func_choice' function. Notice it performs a mathematical operation on the input. What mathematical operation is used? Look for the helper function it calls and examine what operation is performed.

Looking at the decompiled code for `func_choice` we can see that it takes the user's input and if it is not equal to `0` it passes it to another function called `func_math_operation` which in turn consists of a single line of code `return param_1 % 0x2a;`.  `0x2a` is hexadecimal for **42** and `%` is a *modulo operator* = that means that it performs a division and returns just the remainder.  So the function divides the user's input by 42, then returns the remainder and the answer for this step is **modulo**.

### Step 4: Secret Number ###
>What is the secret number that the program checks against to determine if the user gets access to the debug menu? Enter just the number in decimal format.

We know this one already from the previous step - it's **42**

### Step 5: Discover the Debug Path ###
> In func_choice, when the mathematical operation returns 0, a special function is called that provides additional options including block verification. What is the name of this function? (Enter just the function name without parentheses)

This step is pointing us at the following piece of code in `func_choice`:
```C
    iVar1 = func_math_operation(param_1);
    if (iVar1 == 0) {
      func_debug();
      iVar1 = 0;
    }
```
From this it's quite clear that if `iVar1 == 0` (i.e. if the user input is `42`) then the function calls another function called `func_debug`.

### Step 6: Find the Vulnerable Function ###
>Decompile the func_debug function and examine the menu options. One of the options leads to a 'Block Verification' feature. What function is called when option 2 is selected? (Enter just the function name without parentheses)



#
[<<< Previous Objective (07 - Hardware Hacking 101 - Part 2)](OBJECTIVE%2007%20-%20Hardware%20Hacking%20101%20(Part%202).md)|.........................................................| [Next Objective (09 - Drone Path) >>>](OBJECTIVE%2009%20-%20Drone%20Path.md)|
:-|--|-:

