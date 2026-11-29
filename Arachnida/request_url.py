import requests

MAX_HTML_SIZE = 10 * 1024 * 1024  # 10 MB limit for HTML content


def request_url(url):
    """
    Descarga una página web y devuelve su HTML como texto.

    Devuelve None (en lugar de cerrar el programa) si:
    - hay un error de conexión o se supera el tiempo de espera
    - el servidor responde con un código distinto de 200
    - el contenido no es HTML (imágenes, PDF, ZIP...)
    """
    print(f"URL: {url}")
    try:
        with requests.get(url, timeout=10, stream=True) as answer:
            print(f"Response status code: {answer.status_code}")
            # timeout=10: si la web no responde en 10 s, se abandona
            if answer.status_code != 200:
                print(f"Failed to retrieve URL: {url} "
                      f"({answer.status_code})")
                return None
            content_type = answer.headers.get("Content-Type", "")
            if "text/html" not in content_type:
                print(f"URL does not contain HTML content: {url}")
                return None
            data = b""
            for chunk in answer.iter_content(chunk_size=64 * 1024):
                data += chunk
                if len(data) > MAX_HTML_SIZE:  # 10 MB limit for HTML content
                    print(f"Skipped (too big): {url}")
                    return None
            if "charset=" in content_type.lower() and answer.encoding:
                encoding = answer.encoding
            else:
                encoding = "utf-8"
            final_url = answer.url
    except requests.RequestException as e:
        print(f"Error occurred while requesting URL: {url}")
        print(e)
        return None
    print(f"Successfully retrieved URL: {final_url}")
    try:
        html_content = data.decode(encoding, errors="replace")
    except LookupError:
        html_content = data.decode("utf-8", errors="replace")
    return html_content, final_url
