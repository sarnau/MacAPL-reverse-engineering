# CODE 11 notes
## New bugs
- **CmdPageFormat** ($B0432): `PtrToXHand(header, gListingHeader, (signed char)(header[0]+1))`. A header of 127 characters or more gives a negative size, so the header isn't stored. The result is not checked.
