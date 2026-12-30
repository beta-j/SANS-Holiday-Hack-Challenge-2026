# OBJECTIVE 8 -  Reversing Introduction #
| | |
|---|---|
| **Difficulty** | ❄️❄️ |
| **Category** | Reverse engineering (Ghidra) |
| **Tools** | Ghidra |
[Direct Link](https://reversing.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Poinsettia McMittens in the Grand Gallery is guarding a diagnostic program the dig crew pulled off a console. Find out what it's really checking, and what it's hiding.

#
## HINT: ##
<details>
  <summary>Hint provided for Objective 8</summary>
  
>-	Start where the program reads your input, then follow what it does with it. A hidden path usually sits behind a small piece of math: work out what happens to your number and what the result is compared against.

  
</details>

#  

## PROCEDURE : ##

We are presented with the **Ghidra Binary Analysis Learning Platform** - it looks like we're going to be guided through this objective step by step.

#### Step 1: Understand the Program Purpose ####
>First, let's understand for what system the program was compiled for. Use the 'Strings' tab to examine the embedded strings in the binary. What system was the program compiled for? Copy the whole string that indicates the system or compiler version.

The Strings tab shows us a lot of strings extracted from the binary.  One of the strings reads `GCC: (Ubuntu 9.4.0-1ubuntu1~20.04.2) 9.4.0` and this is the answer we're looking for.

### Step 2: Find the Entry Point ###
>In the 'Decompilation' tab, select and load the 'main' function. This is the program's entry point. Look at the decompiled code and identify which function handles the user's menu choice. What is the name of the function called from main that processes the user input? (Enter just the function name without parentheses)

Following the instructions, we can navigate to the 'Decompilation' tab and select `main` in the dropdown menu.  This loads the decompiled code for that function.  It's apparent that the `main` function displays a menu and waits for the user's input.  At the end of this function we see a line `func_choice(local_14);` - this appears to be calling a function `func_choice` to get the user's input.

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

Next we're looking at the decompiled pseudocode for `func_debug`.  It's very easy to spot the line that says `else if (local_10 == 2) { func_block_verification();}`.  SO the name of function that is called when option 2 is selected is `func_block_verification`.

### Step 7: Identify Buffer Sizes ###
>Now decompile func_block_verification. This function declares two character buffers. What is the size of the BIGGEST buffer? Enter just the number.

We keep following the trail our user's input follows and now we look at the decompiled pseudocode for `func_block_verification`:
```C
undefined4 func_block_verification(void)

{
  char local_28c [512];
  char local_8c [132];
  
  puts("Enter Blocks to verify:");
  fgets(local_28c,0x200,_stdin);
  strcpy(local_8c,local_28c);
  printf("Verifying block: %s\n",local_8c);
  sleep(1);
  puts("Block verification complete. Block is valid.");
  return 0;
}
```

The first two lines indicate the buffer sizes that we're looking for and the bigger of the two is **512 bytes**

### Step 8: Find the Unsafe Function ###
>In func_block_verification, there are two string-handling functions used. One reads input safely with bounds checking, the other copies data WITHOUT bounds checking. What is the name of the UNSAFE function that causes the buffer overflow?

In the next two lines of the function we can see that the program uses `fgets(local_28c,0x200,_stdin); to accept up to 511 characters in the adequately-sized `local_28c` buffer.  However the next line uses `strcpy(local_8c,local_28c)` to copy this value (which can potentially be up to 511 bytes) into the `local_8c` buffer which only has 132 bytes available.  This could potentially cause a buffer overflow scenario.

### Step 9: Understand the Vulnerability ###
>The vulnerability occurs because strcpy copies from a LARGER buffer to a SMALLER one. What is the size of the destination buffer that is being copied TO? Enter just the number.

We already know this from two steps ago: **132 bytes**



#
[<<< Previous Objective (07 - Holiday Hack Hero)](OBJECTIVE%2007%20-%20Holiday%20Hack%20Hero.md)|.........................................................| [Next Objective (09 - Buffer Overflow) >>>](OBJECTIVE%2009%20-%20Buffer%20Overflow.md)|
:-|--|-:

