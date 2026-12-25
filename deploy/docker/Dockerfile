# Reproducible build & test environment for CycloTren (Firmware + WebUI + Docs)
FROM python:3.12-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    git \
    nodejs \
    curl \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt platformio

COPY . .

CMD ["bash", "-c", "node tests/integration/test_webui_contract.mjs && mkdocs build --strict"]
