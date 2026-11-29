all: build

build:
	docker-compose up --build

down:
	docker-compose down

stop:
	docker-compose stop

clean:
	docker-compose down --rmi all --volumes --remove-orphans
	docker system prune -f

test:
	docker compose exec app cat /var/lib/tor/ft_onion/hostname