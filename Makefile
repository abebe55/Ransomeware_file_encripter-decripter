# Compiler
CC = gcc
CFLAGS = -Wall -O2

# Executables
ENCRYPT = encrypt
DECRYPT = decrypt
DETECT  = detect

# Python protector
PROTECTOR = protector_flex.py

# All C programs
all: $(ENCRYPT) $(DECRYPT) $(DETECT)

$(ENCRYPT): encrypt.c
	$(CC) $(CFLAGS) -o $@ $<

$(DECRYPT): decrypt.c
	$(CC) $(CFLAGS) -o $@ $<

$(DETECT): detect.c
	$(CC) $(CFLAGS) -o $@ $<

# Run protector
protector: $(PROTECTOR)
	@chmod +x $(PROTECTOR)
	@echo "Protector ready. Run as: ./protector_flex.py <file_or_directory>"

# Clean all binaries
clean:
	rm -f $(ENCRYPT) $(DECRYPT) $(DETECT)
