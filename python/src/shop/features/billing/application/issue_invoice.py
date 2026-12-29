from typing import Protocol

from shop.features.billing.domain.invoice import Invoice
from shop.shared.events import OrderPlaced


class InvoiceRepository(Protocol):
    def save(self, invoice: Invoice) -> None: ...


def issue_invoice(invoices: InvoiceRepository, order: OrderPlaced) -> None:
    invoices.save(Invoice(order.order_id, order.total_cents))
