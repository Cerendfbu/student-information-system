FROM ubuntu:24.04

# Install required dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy application files
COPY src/ ./src/
COPY include/ ./include/
COPY database/schema.sql ./database/schema.sql
COPY Makefile .

# Build the application
RUN make

# Run the application
CMD ["./sis"]