FROM ubuntu:24.04

RUN apt-get update && apt-get install -y \
  nginx\
  tor\
  openssh-server 


COPY torrc /etc/tor/torrc
RUN mkdir -p /var/lib/tor/ft_onion
RUN chmod 700 /var/lib/tor/ft_onion
RUN chown debian-tor:debian-tor -R /var/lib/tor/ft_onion

COPY config/nginx.conf /etc/nginx/conf.d/default.conf
RUN rm -f /etc/nginx/sites-enabled/default

COPY src/ /var/www/html/

COPY sshd_config /etc/ssh/sshd_config
RUN mkdir -p /var/run/sshd
RUN useradd -m -s /bin/bash eavedillo
RUN echo 'eavedillo:password' | chpasswd

COPY start.sh /start.sh
RUN chmod +x /start.sh
CMD [ "/start.sh" ]