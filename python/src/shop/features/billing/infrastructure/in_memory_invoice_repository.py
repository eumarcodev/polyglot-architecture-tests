from shop.features.billing.domain.invoice import Invoice


class InMemoryInvoiceRepository:
    def __init__(self) -> None:
        self._invoices: dict[int, Invoice] = {}

    def save(self, invoice: Invoice) -> None:
        self._invoices[invoice.order_id] = invoice

    def find_by_order(self, order_id: int) -> Invoice | None:
        return self._invoices.get(order_id)
