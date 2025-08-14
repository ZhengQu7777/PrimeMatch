# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Repository Overview

This repository contains research documentation for Prime Match, a privacy-preserving inventory matching system developed by J.P. Morgan and Bar-Ilan University. The system was published at USENIX Security 2023 and represents the first secure multiparty computation (MPC) solution running live in the financial world.

## Available Resources

### Research Paper
- **File**: `(Usenix 2024) Pirme Match.pdf` 
- **Content**: Complete research paper describing the Prime Match system
- **Key Topics**: 
  - Privacy-preserving inventory matching for financial trading
  - Secure multiparty computation protocols
  - Two-round secure linear comparison protocol
  - Bank-to-client and client-to-client matching protocols
  - Production deployment at J.P. Morgan

## System Architecture (from Paper)

### Core Functionalities
1. **Bank-to-Client Matching**: Two-party computation between bank and individual clients
2. **Client-to-Client Matching**: Three-party protocol with bank as intermediary
3. **Multi-Client Matching**: Supports multiple clients simultaneously

### Technical Components
- **Secure Minimum Protocol**: Core building block using only linear operations
- **Malicious Security**: Protection against adversarial clients
- **Browser-Based Implementation**: JavaScript client with WebAssembly for performance
- **Production Environment**: Integrated with bank's trading infrastructure

### Performance Characteristics
- Processes ~10 symbols per second
- Runs every 30 minutes in production
- Supports 1000-5000 symbols and 10-60 clients
- Uses commodity hardware

## Implementation Notes (from Paper)

### Key Technical Decisions
- Client module entirely browser-based (JavaScript + WebAssembly)
- Server implemented in Python with C cryptographic components
- Uses WebSockets for communication
- No preprocessing required
- No client-to-client direct communication

### Security Model
- Semi-honest bank assumption
- Malicious client protection
- No information leakage when no matches found
- Committed inputs during registration phase

## Research Context

This work addresses real-world financial privacy concerns where:
- Banks match buy/sell orders between clients
- Revealing order information could impact market prices
- Traditional axe lists leak trading intentions
- Privacy-preserving matching enables better internalization rates

## Development Environment

Since this repository contains only research documentation, there are no build commands, test suites, or development workflows. To work with Prime Match code, you would need to:

1. Reference the detailed protocols in Sections 4-5 of the paper
2. Implement based on the mathematical foundations provided
3. Follow the browser-based architecture described in Section 5
4. Consider the production challenges outlined in Appendix C

## Related Patents

The paper mentions joint patents:
- [3] Systems and methods for privacy-preserving inventory matching, filed Dec. 6, 2019
- [17] Privacy-preserving inventory matching with security against malicious adversaries, filed Jan. 28, 2021