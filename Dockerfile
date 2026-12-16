FROM ubuntu:24.04

# Install required dependencies
RUN apt-get update && apt-get install -y \
    build-essential \
    libpqxx-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Copy application and test files
COPY src/ ./src/
COPY include/ ./include/
COPY tests/ ./tests/
COPY database/schema.sql ./database/schema.sql
COPY Makefile .

# Build the application
RUN make

# Create the log directory
RUN mkdir -p /app/logs

# Run the application
CMD ["./sis"]