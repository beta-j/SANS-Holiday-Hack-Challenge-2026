# OBJECTIVE 5 - DTMF #
| | |
|---|---|
| **Difficulty** | ❄️ |
| **Category** | Forensics — audio / DTMF |
| **Tools** | [Audacity](https://www.audacityteam.org/), [DTMF decoder](https://www.polar-electric.com/DTMF/Index.html) |
[Target File](https://github.com/beta-j/SANS-Holiday-Hack-Challenge-2026/blob/main/Assets/train_station.wav)

## OBJECTIVE : ##
>Shifty McShuffles on the Castle Approach has a [noisy train station recording](/Assets/train_station.wav) and a hunch there's a PIN hiding in it. Find the eight digits and enter them in your badge.
#  

## HINTS: ##
<details>
  <summary>Hints provided for Objective 5</summary>
  
>- Some evidence never shows up by ear, however loud you turn it. Audio tools can show you a recording, not just play it.
>-	Every keypad button sings two notes at once. Find the pairs, and a standard telephone table will tell you which button made them.
</details>

#  

## PROCEDURE : ##

I looked at the hints after having completed this objective and realised that the objective was probably meant to be solved using an audio frequency analyser - but I chose a slightly more rough-and-ready approach for this one.

First I loaded the .wav file in [Audacity](https://www.audacityteam.org/) and selected part of the .wav file that was only background noise and used it to get a noise profile.  Then I used the **Noise Reduction** effect to clean-up the section of audio where DTMF tones can be heard.  Finally I normalised that section which made the DTMF tones pop out nice and clearly.

Next I used an [old DTMF decoder program designed to run on Windows XP](https://www.polar-electric.com/DTMF/Index.html) (!) to listen to the cleaned audio and decode the DTMF tones:

<img width="649" height="460" alt="image" src="https://github.com/user-attachments/assets/aee8c433-3de6-4b7e-9a03-61731e02ff53" />


The final 8-digit PIN retrieved was **41662890**.




#
[<<< Previous Objective (04 - CLI Whetstone)](OBJECTIVE%2004-%20CLI%20Whetstone.md)|.........................................................| [Next Objective (06 - SARIF) >>>](OBJECTIVE%2006%20-%20SARIF.md)|
:-|--|-:
