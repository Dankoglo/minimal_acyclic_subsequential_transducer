# Constructing and maintaining a minimal acyclic subsequential transducer

## This is my final project for Application of Finite-state Automata course (2024/2025)

### Description

In this project I have implemented the algorithm for direct construction of a minimal acyclic subsequential transducer from a finite two-sided dictionary. Along with that I have realized the algorithms for inserting and removing sets of pairs of words, so we can add/delete words to/from the transducer without reconstructing it and preserving its minimality.  

The corresponding articles which describe the algorithms for direct construction and insertion are:

- Stoyan Mihov, Denis Maurel, Direct Construction of Minimal Acyclic Subsequential Transducers, Implementation and Application of Automata, S. Yu, A. Pun (Eds.), Lecture Notes in Computer Science 2088, Springer 2001, pp 217-229.
- Wojciech Skut, Incremental Construction of Minimal Acyclic Sequential Transducers from Unsorted Data, In: Proceedings of the 20th International Conference on Computational Linguistics (COLING 2004), COLING, 2004, pp. 15–21.

### How to use

In order to compile the project just run `make` in your terminal. After that you will get `tr_build` executable file which should be run with a file (two-sided dictionary) as an argument, so the transducer can be constructed. Finally, if the transuder is constructed successfully the available commands to execute will be printed, so you can use them to manipulate the transducer.

### Remark

- C++ standard used: C++11  
- Operating system: Debian 11


