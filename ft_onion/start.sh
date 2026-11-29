#!/bin/bash
/usr/sbin/sshd -D &
tor -f /etc/tor/torrc &
exec nginx -g "daemon off;"