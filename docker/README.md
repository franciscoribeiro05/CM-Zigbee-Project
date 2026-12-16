# Docker: Mosquitto + Zigbee2MQTT + Home Assistant

Ficheiros para pôr o projeto a correr num PC Ubuntu com Docker. O guia completo está em [`guia-zigbee2mqtt-home-assistant.pdf`](../guia-zigbee2mqtt-home-assistant.pdf).

## Passos

1. Ligue só a pen coordenador e veja o caminho dela:

   ```bash
   ls -l /dev/serial/by-id/
   ```

2. Em `docker-compose.yml`, troque `SUBSTITUIR-PELO-SEU-DONGLE` por esse nome.
3. Crie a configuração do Zigbee2MQTT e as pastas de dados:

   ```bash
   mkdir -p homeassistant-config
   cp zigbee2mqtt-data/configuration.example.yaml zigbee2mqtt-data/configuration.yaml
   ```

4. Arranque:

   ```bash
   docker compose up -d
   docker compose logs -f --tail=50 zigbee2mqtt
   ```

## Endereços

| Porta | Serviço |
| --- | --- |
| 8080 | Frontend do Zigbee2MQTT |
| 8123 | Home Assistant |
| 1883 | MQTT (Mosquitto) |

## Notas

- No primeiro arranque, o Zigbee2MQTT gera as chaves da rede Zigbee e grava-as em `zigbee2mqtt-data/configuration.yaml`. Esse ficheiro (e o resto de `zigbee2mqtt-data/`) está no `.gitignore` e não deve ir para o GitHub. Guarde uma cópia privada.
- Não use `docker compose down -v`.
