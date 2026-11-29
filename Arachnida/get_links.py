from urllib.parse import urljoin, urlparse
import os
from my_parser import LinkParser

EXTENSIONS = {".jpg", ".jpeg", ".png", ".gif", ".bmp"}


def split_links(html, base_url):
    parser = LinkParser()
    parser.feed(html)

    images, pages = set(), set()
    for link in parser.links:
        # "/img/a.png" -> "https://web.com/img/a.png"
        full = urljoin(base_url, link)
        parsed = urlparse(full)
        # descarta mailto:, javascript:, data:...
        if parsed.scheme not in ("http", "https"):
            continue
        # ignora ?query y #fragmento
        ext = os.path.splitext(parsed.path)[1].lower()
        if ext in EXTENSIONS:
            images.add(full)
        else:
            pages.add(full.split("#")[0])
    return images, pages
