#!/bin/sh
# One-time VPS setup: sudo sh setup.sh   (run from the deploy/ folder)
# Installs MariaDB and the 32-bit runtime, creates the `omp` user, the
# database and /srv/testbench, opens 7777/udp, then installs the latest release.
set -eu
cd "$(dirname "$0")"
export DEBIAN_FRONTEND=noninteractive

dpkg --add-architecture i386
apt-get update -q
apt-get install -y -q mariadb-server unzip curl libc6:i386 libstdc++6:i386 libgcc-s1:i386 libatomic1:i386

# MariaDB needs these to start, even if a previous install was removed by hand.
mkdir -p /etc/mysql/conf.d /etc/mysql/mariadb.conf.d
systemctl enable --now mariadb

id omp >/dev/null 2>&1 || useradd --system --home /srv/testbench --shell /usr/sbin/nologin omp
mkdir -p /srv/testbench/releases /srv/testbench/shared/scriptfiles /srv/testbench/shared/logs
touch /srv/testbench/shared/log.txt
[ -f /srv/testbench/shared/bans.json ] || echo '[]' > /srv/testbench/shared/bans.json

# Database with its own user (never root).
if [ ! -f /srv/testbench/shared/mysql.ini ]; then
    dbpass=$(head -c 24 /dev/urandom | base64 | tr -d '/+=')
    mariadb -e "CREATE DATABASE IF NOT EXISTS basescript;
        CREATE USER IF NOT EXISTS 'testbench'@'localhost' IDENTIFIED BY '$dbpass';
        CREATE USER IF NOT EXISTS 'testbench'@'127.0.0.1' IDENTIFIED BY '$dbpass';
        ALTER USER 'testbench'@'localhost' IDENTIFIED BY '$dbpass';
        ALTER USER 'testbench'@'127.0.0.1' IDENTIFIED BY '$dbpass';
        GRANT ALL PRIVILEGES ON basescript.* TO 'testbench'@'localhost';
        GRANT ALL PRIVILEGES ON basescript.* TO 'testbench'@'127.0.0.1';"
    printf 'hostname = 127.0.0.1\nusername = testbench\npassword = %s\ndatabase = basescript\nserver_port = 3306\n' "$dbpass" > /srv/testbench/shared/mysql.ini
fi

# Settings only this server has. Edit freely; applied on every update.
if [ ! -f /srv/testbench/shared/config.local.json ]; then
    rconpass=$(head -c 18 /dev/urandom | base64 | tr -d '/+=')
    printf '{\n    "announce": true,\n    "rcon": { "enable": false, "password": "%s" }\n}\n' "$rconpass" > /srv/testbench/shared/config.local.json
fi

chown -R omp:omp /srv/testbench
chmod 750 /srv/testbench
chmod 600 /srv/testbench/shared/mysql.ini /srv/testbench/shared/config.local.json

install -m 755 testbench-update /usr/local/bin/testbench-update
install -m 644 testbench.service testbench-update.service testbench-update.timer /etc/systemd/system/
systemctl daemon-reload

ufw allow 7777/udp comment 'open.mp test bench' >/dev/null

/usr/local/bin/testbench-update --force
systemctl enable testbench.service testbench-update.timer
systemctl start testbench-update.timer
echo
echo "Done. Server: $(hostname -I | cut -d' ' -f1):7777"
