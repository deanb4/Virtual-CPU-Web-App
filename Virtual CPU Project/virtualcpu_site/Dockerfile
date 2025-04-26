# Use an official Python base image
FROM python:3.12-slim

# Install basic tools
RUN apt-get update && apt-get install -y \
    git \
    cmake \
    build-essential \
    nodejs \
    curl \
    && apt-get clean

# Install Emscripten
RUN git clone https://github.com/emscripten-core/emsdk.git /emsdk
WORKDIR /emsdk
RUN ./emsdk install latest && ./emsdk activate latest

# Set environment variables for Emscripten
ENV PATH="/emsdk:/emsdk/upstream/emscripten:${PATH}"
RUN bash -c "source /emsdk/emsdk_env.sh"

# Set working directory
WORKDIR /app

# Copy your Django project files into the container
COPY . .

# Install Python dependencies
RUN pip install --no-cache-dir Django

# Expose Django server port
EXPOSE 8000

# Run Django server
CMD ["bash", "-c", "source /emsdk/emsdk_env.sh && python manage.py runserver 0.0.0.0:8000"]
