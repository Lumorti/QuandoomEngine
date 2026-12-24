# QuandoomEngine

This is the code used to generate the quantum circuit (QASM) file for running DOOM on a quantum computer. The main repository is found [here](https://github.com/Lumorti/Quandoom).

This contains the stuff to make two types of executable: **run** (the simulator) and **gen** (the code generating the circuit). For the simulator you need SDL, see the main repo for details. For the generator there aren't any non-standard dependencies, it's pure C++, baby. If you wanna use this code to try to make your own 3D quantum game, be my guest, I would love to see it. Or maybe better would be actually turn this into a more portable/versatile game engine to make it even easier for people to do stuff like this as a quantum circuit. For now I don't plan on working on anything like this, I have my PhD to finish, but I would love to see some active forks of this.

### Full and Partial

There are two versions of the circuit:
- **full** (`make full`, giving `gen_full` and `run_full`): everything happens in the circuit, including drawing the screen. This needs about 66k qubits, most of which are the pixels.
- **partial** (`make partial`, giving `gen_partial` and `run_partial`): the circuit only does the game logic (movement, collisions, enemies, shooting etc.), with the screen then being drawn classically based on the state of the qubits. This needs 320 qubits, and far fewer gates.

For example, to generate and then play the partial version:
```
make partial
./gen_partial
./run_partial quandoom_partial.qasm
```

The type is written at the top of each file, so the simulators will refuse to run the wrong one. Run these from this folder, since they need the sprites.

### File Structure

To summarize the structure (because it's still a bit spaghetti-y):
- gen.cpp contains the overall game logic and loop
- draw.cpp/h contains subroutines specific to drawing to the quantum screen
- binary.cpp/h contains subroutines allowing operators on the quantum registers (e.g. adding, comparison, etc.)
- registers.cpp/h contains subroutines handling the setup and manipulation of the quantum registers, as well as the ancillas, subreg, recording and garbage systems
- gates.cpp/h contains the lowest level routines going from something like cx(control, qubit) to an actual QASM instruction.
- globals.cpp/h contains settings, you should be safe to change these values within reason, but I make no promises
- levels.cpp/h contains the description of the level and all of the rooms within it, as well as subroutines for checking the level validity. Realistically this should have been automated from the WAD file, but there were a lot of reversible-specific things that I needed to change, the levels are far from one-to-one
- debug.cpp/h contains subroutines related to printing, debugging and optimising the resulting QASM file, as well as parallelisation
- logic.cpp/h contains the game logic, such as the movement, shooting, etc.
- circuit.cpp/h contains the compact storage for the gates, as well as the optimiser and the QASM writing
- simulator.h contains the core of the simulator (loading and running a circuit), without any graphics
- main.cpp contains the window and keyboard handling for the simulators
- renderer.cpp/h contains the classical drawing for the partial version, using the same integer maths as the circuit
- test/unit.cpp checks the arithmetic subroutines against normal integer maths (`make unit`, then `./unit`)
- test/check.cpp plays a circuit without graphics, so that the gameplay of two circuits can be compared (`make check`, see the top of the file). For full circuits it also checks that the classical drawing agrees

### Notes

Some things that have been pointed out to me or asked about, since the release:
- There are some MCMT instructions that technically aren't valid QASM, since I use a lot of "x qubit1 qubit2" to mean that we apply an x gate to qubit 1 and also simultaneously to qubit 2. But apparently that isn't in the OPENQASM 3 standard, despite it being physically valid. I cannot be bothered to change the code to make it specifically compliant, because conforming specifically to the QASM standard is not the aim of the project. The circuit is a valid quantum circuit, and that's what matters. Also, the file size would be huge if we have to split x q1 q2 q3 ... q10000 into 10000 different instructions. Also, simulation speed will be reduced, I deliberately compress things like static sprite draws into big x gates acting in parallel on many qubits.
- Yes, the sprites are all pre-scaled, as I didn't want to have to do nearest neighbour scaling inside the circuit. Likewise, the ray casting is also baked-in (i.e. pre-calculated for all sections in each room). It's not pretty, but it works and it keeps the circuit smaller.
- None of the original DOOM source code was used to make this. It's a rendering engine built from the ground up using reversible gates. It would have been a lot more effort to try to convert the non-reversible code directly.
- I'm aware that the addition subroutine and other binary operations are far from optimal. The circuit size could be reduced with optimization of these, it's true, but at some point I was so sick of dealing with binary operations that I just wanted to get to doing the "fun" game logic and sprite stuff.
