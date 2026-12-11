#!/usr/bin/env python
"""Single source of truth for the Meridian DMS database schema (tooling only).

Column spec string:  Name:type[:flag[:flag...]]
  types : id int money qty rate dt bool text sN (VARCHAR/TEXT(N))
  flags : null | uq | fk=TABLE | chk=A|B|C
Index spec: 'col1,col2' (non-unique) or '!col1,col2' (unique)
Tables are listed in dependency order (parents first).
"""

AUDIT = ['CreatedAt:dt', 'CreatedBy:s20', 'UpdatedAt:dt', 'UpdatedBy:s20']

# (name, group, columns, audit?, indexes)
T = []


def table(name, group, cols, audit=False, idx=None):
    T.append(dict(name=name, group=group, cols=cols + (AUDIT if audit else []), audit=audit, idx=idx or []))


# ------------------------------------------------------------------ reference
table('SCHEMA_VERSION', 'Reference', ['VersionId:id', 'VersionNo:s12', 'AppliedAt:dt', 'Notes:s100:null'])
table('WAREHOUSE', 'Reference', ['WarehouseId:id', 'Code:s10:uq', 'Name:s60', 'Address1:s60', 'City:s40',
                                 'Region:s20', 'PostalCode:s12', 'IsActive:bool'])
table('BIN_LOCATION', 'Reference', ['BinId:id', 'WarehouseId:int:fk=WAREHOUSE', 'Code:s20', 'Aisle:s4', 'Rack:s4',
                                    'Shelf:s4', 'IsActive:bool'], idx=['!WarehouseId,Code'])
table('UNIT_OF_MEASURE', 'Reference', ['UomId:id', 'Code:s6:uq', 'Description:s40'])
table('TAX_CODE', 'Reference', ['TaxCodeId:id', 'Code:s10:uq', 'Description:s40', 'Rate:rate', 'IsExempt:bool'])
table('PAYMENT_TERMS', 'Reference', ['TermsId:id', 'Code:s12:uq', 'Description:s40', 'DueDays:int', 'DiscountPct:rate',
                                     'DiscountDays:int'])
table('REASON_CODE', 'Reference', ['ReasonId:id', 'Code:s16:uq', 'Category:s12', 'Description:s60'])
table('FISCAL_PERIOD', 'Reference', ['PeriodId:id', 'PeriodNo:int', 'FiscalYear:int', 'StartDate:dt', 'EndDate:dt',
                                     'Status:s8:chk=OPEN|CLOSED'], idx=['!FiscalYear,PeriodNo'])
table('NUMBER_SEQUENCE', 'Reference', ['SeqId:id', 'SeqKey:s12:uq', 'Prefix:s6', 'NextValue:int', 'Padding:int'])
table('SYSTEM_PARAMETER', 'Reference', ['ParamId:id', 'Category:s20', 'ParamKey:s40:uq', 'ParamValue:s120',
                                        'DataType:s8:chk=STRING|INT|MONEY|BOOL|DATE', 'Description:s100'])
# ------------------------------------------------------------------ customers
table('CUSTOMER_GROUP', 'Customers', ['GroupId:id', 'Code:s12:uq', 'Name:s40', 'DiscountPct:rate'])
table('PRICE_LIST', 'Catalogue & pricing', ['PriceListId:id', 'Code:s12:uq', 'Name:s40', 'ValidFrom:dt:null',
                                            'ValidTo:dt:null', 'IsPromo:bool', 'IsActive:bool'])
table('CUSTOMER', 'Customers', ['CustomerId:id', 'CustomerCode:s10:uq', 'Name:s60', 'TradeName:s60:null',
                                'GroupId:int:fk=CUSTOMER_GROUP', 'Status:s10:chk=ACTIVE|ON_HOLD|INACTIVE',
                                'TaxExempt:bool', 'TaxCertNo:s20:null', 'BillAddr1:s60', 'BillAddr2:s60:null',
                                'BillCity:s40', 'BillRegion:s20', 'BillPostal:s12', 'BillCountry:s2', 'Phone:s20',
                                'Fax:s20:null', 'Email:s60', 'Website:s60:null', 'Salesperson:s30',
                                'PriceListId:int:fk=PRICE_LIST', 'TermsId:int:fk=PAYMENT_TERMS', 'CreditLimit:money',
                                'HoldReason:s60:null', 'Notes:s200:null'], audit=True,
      idx=['Name', 'GroupId', 'Status'])
table('CUSTOMER_SHIPTO', 'Customers', ['ShipToId:id', 'CustomerId:int:fk=CUSTOMER', 'Code:s10', 'Name:s60', 'Addr1:s60',
                                       'Addr2:s60:null', 'City:s40', 'Region:s20', 'Postal:s12', 'Country:s2',
                                       'Phone:s20:null', 'IsDefault:bool', 'IsActive:bool'], idx=['!CustomerId,Code'])
table('CUSTOMER_CONTACT', 'Customers', ['ContactId:id', 'CustomerId:int:fk=CUSTOMER', 'FullName:s60', 'JobTitle:s40:null',
                                        'Phone:s20', 'Email:s60', 'IsPrimary:bool'], idx=['CustomerId'])
# ------------------------------------------------------------------ suppliers / catalogue
table('SUPPLIER', 'Suppliers', ['SupplierId:id', 'SupplierCode:s10:uq', 'Name:s60', 'Status:s10:chk=ACTIVE|INACTIVE',
                                'LeadTimeDays:int', 'MinOrderValue:money', 'TermsId:int:fk=PAYMENT_TERMS',
                                'IsPreferred:bool', 'Addr1:s60', 'City:s40', 'Region:s20', 'Postal:s12', 'Country:s2',
                                'Phone:s20', 'Email:s60'], audit=True, idx=['Name'])
table('PRODUCT_CATEGORY', 'Catalogue & pricing', ['CategoryId:id', 'ParentId:int:null:fk=PRODUCT_CATEGORY', 'Code:s12:uq',
                                                  'Name:s60', 'CatLevel:int', 'SortOrder:int'], idx=['ParentId'])
table('PRODUCT', 'Catalogue & pricing', ['ProductId:id', 'Sku:s16:uq', 'Description:s60', 'LongDescription:s200:null',
                                         'CategoryId:int:fk=PRODUCT_CATEGORY',
                                         'Status:s12:chk=ACTIVE|DISCONTINUED|PHASE_OUT', 'BaseUomId:int:fk=UNIT_OF_MEASURE',
                                         'Weight:qty', 'Dimensions:s30:null', 'Barcode:s13:null', 'StdCost:money',
                                         'LastCost:money', 'ListPrice:money', 'TaxCodeId:int:fk=TAX_CODE',
                                         'ReorderPoint:qty', 'ReorderQty:qty',
                                         'PreferredSupplierId:int:null:fk=SUPPLIER'], audit=True,
      idx=['Description', 'CategoryId', 'Barcode'])
table('PRODUCT_UOM', 'Catalogue & pricing', ['ProductUomId:id', 'ProductId:int:fk=PRODUCT', 'UomId:int:fk=UNIT_OF_MEASURE',
                                             'ConversionFactor:qty', 'IsSalesUom:bool'], idx=['!ProductId,UomId'])
table('SUPPLIER_PRODUCT', 'Suppliers', ['SupplierProductId:id', 'SupplierId:int:fk=SUPPLIER', 'ProductId:int:fk=PRODUCT',
                                        'SupplierSku:s24', 'Cost:money', 'LeadTimeDays:int', 'Moq:qty',
                                        'IsPreferred:bool'], idx=['!SupplierId,ProductId', 'ProductId'])
table('PRICE_LIST_ITEM', 'Catalogue & pricing', ['ItemId:id', 'PriceListId:int:fk=PRICE_LIST', 'ProductId:int:fk=PRODUCT',
                                                 'UnitPrice:money'], idx=['!PriceListId,ProductId'])
table('DISCOUNT_RULE', 'Catalogue & pricing', ['RuleId:id', 'Name:s40', 'RuleType:s12:chk=QTY_BREAK|GROUP',
                                               'CategoryId:int:null:fk=PRODUCT_CATEGORY',
                                               'GroupId:int:null:fk=CUSTOMER_GROUP', 'MinQty:qty', 'DiscountPct:rate',
                                               'ValidFrom:dt:null', 'ValidTo:dt:null', 'IsActive:bool'])
# ------------------------------------------------------------------ inventory
table('STOCK_LEVEL', 'Inventory', ['StockLevelId:id', 'ProductId:int:fk=PRODUCT', 'WarehouseId:int:fk=WAREHOUSE',
                                   'BinId:int:null:fk=BIN_LOCATION', 'OnHand:qty', 'Allocated:qty', 'OnOrder:qty',
                                   'InTransit:qty', 'AvgCost:money', 'UpdatedAt:dt'], idx=['!ProductId,WarehouseId'])
table('STOCK_MOVEMENT', 'Inventory', ['MovementId:id', 'ProductId:int:fk=PRODUCT', 'WarehouseId:int:fk=WAREHOUSE',
                                      'BinId:int:null:fk=BIN_LOCATION',
                                      'MovementType:s16:chk=OPENING|RECEIPT|SHIPMENT|ADJUSTMENT|TRANSFER_OUT|TRANSFER_IN|RETURN',
                                      'Qty:qty', 'UnitCost:money', 'RefType:s12:null', 'RefId:int:null',
                                      'ReasonId:int:null:fk=REASON_CODE', 'PostedAt:dt', 'PostedBy:s20'],
      idx=['ProductId,PostedAt'])
table('STOCK_TAKE', 'Inventory', ['StockTakeId:id', 'WarehouseId:int:fk=WAREHOUSE', 'StartedAt:dt', 'CompletedAt:dt:null',
                                  'Status:s10:chk=OPEN|COUNTING|POSTED', 'Notes:s100:null', 'CreatedBy:s20'])
table('STOCK_TAKE_LINE', 'Inventory', ['StockTakeLineId:id', 'StockTakeId:int:fk=STOCK_TAKE',
                                       'ProductId:int:fk=PRODUCT', 'SystemQty:qty', 'CountedQty:qty', 'VarianceQty:qty'])
# ------------------------------------------------------------------ security (before orders: users reference warehouse)
table('APP_USER', 'Security & audit', ['UserId:id', 'UserName:s20:uq', 'FullName:s60', 'Email:s60', 'PasswordSalt:s16',
                                       'PasswordHash:s32', 'MustChange:bool', 'IsActive:bool', 'IsLocked:bool',
                                       'FailedLogins:int', 'LastLogin:dt:null',
                                       'DefaultWarehouseId:int:fk=WAREHOUSE'], audit=True)
table('APP_ROLE', 'Security & audit', ['RoleId:id', 'RoleCode:s20:uq', 'Description:s60'])
table('ROLE_PERMISSION', 'Security & audit', ['RolePermId:id', 'RoleId:int:fk=APP_ROLE', 'PermissionCode:s20'],
      idx=['!RoleId,PermissionCode'])
table('USER_ROLE', 'Security & audit', ['UserRoleId:id', 'UserId:int:fk=APP_USER', 'RoleId:int:fk=APP_ROLE'],
      idx=['!UserId,RoleId'])
table('LOGIN_HISTORY', 'Security & audit', ['LoginId:id', 'UserName:s20', 'AttemptedAt:dt', 'Success:bool',
                                            'Workstation:s20'], idx=['UserName,AttemptedAt'])
table('AUDIT_LOG', 'Security & audit', ['AuditId:id', 'EventAt:dt', 'UserName:s20', 'Workstation:s20', 'EventType:s24',
                                        'EntityType:s24', 'EntityKey:s24', 'Description:s120', 'BeforeText:s120:null',
                                        'AfterText:s120:null', 'Outcome:s8:chk=SUCCESS|FAILURE|DENIED',
                                        'CorrelationId:s24:null'], idx=['EventAt', 'UserName'])
# ------------------------------------------------------------------ sales
table('SALES_ORDER', 'Sales', ['OrderId:id', 'OrderNo:s12:uq', 'CustomerId:int:fk=CUSTOMER',
                               'ShipToId:int:fk=CUSTOMER_SHIPTO', 'WarehouseId:int:fk=WAREHOUSE', 'OrderDate:dt',
                               'RequiredDate:dt', 'CustRef:s30:null', 'TermsId:int:fk=PAYMENT_TERMS',
                               'Salesperson:s30',
                               'Status:s16:chk=QUOTE|OPEN|CONFIRMED|ALLOCATED|PICKED|SHIPPED|INVOICED|CLOSED|CANCELLED|ON_CREDIT_HOLD',
                               'SubTotal:money', 'TaxTotal:money', 'Total:money', 'Notes:s200:null',
                               'Source:s8:chk=MANUAL|EDI|QUOTE'], audit=True,
      idx=['CustomerId', 'Status', 'OrderDate'])
table('SALES_ORDER_LINE', 'Sales', ['LineId:id', 'OrderId:int:fk=SALES_ORDER', 'LineNo:int', 'ProductId:int:fk=PRODUCT',
                                    'Description:s60', 'Qty:qty', 'UomId:int:fk=UNIT_OF_MEASURE', 'UnitPrice:money',
                                    'DiscountPct:rate', 'TaxCodeId:int:fk=TAX_CODE', 'LineTotal:money',
                                    'QtyAllocated:qty', 'QtyShipped:qty', 'LineStatus:s12'],
      idx=['!OrderId,LineNo', 'ProductId'])
table('ALLOCATION', 'Sales', ['AllocationId:id', 'LineId:int:fk=SALES_ORDER_LINE', 'WarehouseId:int:fk=WAREHOUSE',
                              'BinId:int:null:fk=BIN_LOCATION', 'Qty:qty', 'AllocatedAt:dt',
                              'Status:s10:chk=ACTIVE|PICKED|SHIPPED|RELEASED'], idx=['LineId'])
table('PICK_LIST', 'Sales', ['PickListId:id', 'PickNo:s12:uq', 'OrderId:int:fk=SALES_ORDER',
                             'WarehouseId:int:fk=WAREHOUSE', 'CreatedAt:dt', 'Status:s10:chk=OPEN|PICKED'])
table('PICK_LIST_LINE', 'Sales', ['PickLineId:id', 'PickListId:int:fk=PICK_LIST', 'LineId:int:fk=SALES_ORDER_LINE',
                                  'BinId:int:null:fk=BIN_LOCATION', 'QtyToPick:qty', 'QtyPicked:qty'])
table('SHIPMENT', 'Sales', ['ShipmentId:id', 'ShipmentNo:s12:uq', 'OrderId:int:fk=SALES_ORDER', 'ShipDate:dt',
                            'Carrier:s30', 'TrackingNo:s30:null', 'ShippedBy:s20'], idx=['OrderId'])
table('SHIPMENT_LINE', 'Sales', ['ShipLineId:id', 'ShipmentId:int:fk=SHIPMENT', 'LineId:int:fk=SALES_ORDER_LINE',
                                 'QtyShipped:qty'])
table('RETURN_AUTH', 'Sales', ['ReturnId:id', 'ReturnNo:s12:uq', 'OrderId:int:fk=SALES_ORDER',
                               'CustomerId:int:fk=CUSTOMER', 'ReasonId:int:fk=REASON_CODE',
                               'Status:s10:chk=OPEN|RECEIVED|CREDITED', 'CreatedAt:dt', 'Restock:bool',
                               'CreditNoteId:int:null'])
table('RETURN_AUTH_LINE', 'Sales', ['ReturnLineId:id', 'ReturnId:int:fk=RETURN_AUTH',
                                    'LineId:int:fk=SALES_ORDER_LINE', 'Qty:qty'])
# ------------------------------------------------------------------ purchasing
table('PURCHASE_ORDER', 'Purchasing', ['PoId:id', 'PoNo:s12:uq', 'SupplierId:int:fk=SUPPLIER',
                                       'WarehouseId:int:fk=WAREHOUSE', 'OrderDate:dt', 'ExpectedDate:dt',
                                       'Status:s20:chk=DRAFT|APPROVED|SENT|PARTIALLY_RECEIVED|RECEIVED|CLOSED|CANCELLED',
                                       'Total:money', 'ApprovedBy:s20:null', 'Notes:s200:null'], audit=True,
      idx=['SupplierId', 'Status'])
table('PURCHASE_ORDER_LINE', 'Purchasing', ['PoLineId:id', 'PoId:int:fk=PURCHASE_ORDER', 'LineNo:int',
                                            'ProductId:int:fk=PRODUCT', 'Qty:qty', 'UnitCost:money',
                                            'QtyReceived:qty'], idx=['!PoId,LineNo'])
table('GOODS_RECEIPT', 'Purchasing', ['ReceiptId:id', 'ReceiptNo:s12:uq', 'PoId:int:fk=PURCHASE_ORDER',
                                      'ReceivedAt:dt', 'ReceivedBy:s20'])
table('GOODS_RECEIPT_LINE', 'Purchasing', ['ReceiptLineId:id', 'ReceiptId:int:fk=GOODS_RECEIPT',
                                           'PoLineId:int:fk=PURCHASE_ORDER_LINE', 'BinId:int:null:fk=BIN_LOCATION',
                                           'QtyReceived:qty'])
# ------------------------------------------------------------------ receivables
table('INVOICE', 'Receivables', ['InvoiceId:id', 'InvoiceNo:s12:uq', 'OrderId:int:null:fk=SALES_ORDER',
                                 'CustomerId:int:fk=CUSTOMER', 'InvoiceDate:dt', 'DueDate:dt',
                                 'PeriodId:int:fk=FISCAL_PERIOD', 'DocType:s8:chk=INVOICE|CREDIT', 'SubTotal:money',
                                 'TaxTotal:money', 'Total:money', 'AmountPaid:money',
                                 'Status:s10:chk=OPEN|PARTIAL|PAID', 'Exported:bool'], audit=True,
      idx=['CustomerId,DueDate', 'OrderId'])
table('INVOICE_LINE', 'Receivables', ['InvoiceLineId:id', 'InvoiceId:int:fk=INVOICE', 'LineNo:int',
                                      'ProductId:int:fk=PRODUCT', 'Description:s60', 'Qty:qty', 'UnitPrice:money',
                                      'DiscountPct:rate', 'TaxCodeId:int:fk=TAX_CODE', 'LineTotal:money'],
      idx=['!InvoiceId,LineNo'])
table('PAYMENT', 'Receivables', ['PaymentId:id', 'PaymentNo:s12:uq', 'CustomerId:int:fk=CUSTOMER', 'PaymentDate:dt',
                                 'Amount:money', 'Method:s8:chk=CHEQUE|EFT|CARD|CASH', 'Reference:s30',
                                 'Status:s10:chk=POSTED|REVERSED', 'UnappliedAmount:money'], audit=True,
      idx=['CustomerId'])
table('PAYMENT_ALLOCATION', 'Receivables', ['PayAllocId:id', 'PaymentId:int:fk=PAYMENT', 'InvoiceId:int:fk=INVOICE',
                                            'Amount:money'], idx=['PaymentId', 'InvoiceId'])
# ------------------------------------------------------------------ integration & jobs
table('EDI_BATCH', 'Integration & jobs', ['BatchId:id', 'FileName:s60', 'ReceivedAt:dt',
                                          'Status:s10:chk=RECEIVED|PROCESSED|ERRORS', 'MessageCount:int',
                                          'ErrorCount:int'])
table('EDI_MESSAGE', 'Integration & jobs', ['MessageId:id', 'BatchId:int:fk=EDI_BATCH', 'CustomerCode:s10',
                                            'CustomerRef:s30', 'Status:s10:chk=VALID|INVALID|ORDERED',
                                            'ErrorText:s100:null', 'OrderId:int:null', 'RawText:s200'])
table('JOB_SCHEDULE', 'Integration & jobs', ['JobId:id', 'JobName:s30:uq', 'JobType:s20', 'IntervalMinutes:int',
                                             'DailyTime:s5:null', 'IsEnabled:bool', 'LastRunAt:dt:null',
                                             'NextRunAt:dt:null'])
table('JOB_LOG', 'Integration & jobs', ['JobLogId:id', 'JobId:int:fk=JOB_SCHEDULE', 'StartedAt:dt', 'FinishedAt:dt:null',
                                        'Outcome:s8:chk=OK|ERROR|SKIPPED', 'Message:s120'], idx=['JobId,StartedAt'])
table('REORDER_SUGGESTION', 'Integration & jobs', ['SuggestionId:id', 'ProductId:int:fk=PRODUCT',
                                                   'SupplierId:int:fk=SUPPLIER', 'WarehouseId:int:fk=WAREHOUSE',
                                                   'SuggestedQty:qty', 'EstCost:money', 'CreatedAt:dt',
                                                   'Status:s10:chk=NEW|ORDERED|DISMISSED', 'PoId:int:null'])

# ---------------------------------------------------------------------- helpers


def parse_col(spec):
    parts = spec.split(':')
    c = dict(name=parts[0], type=parts[1], null=False, uq=False, fk=None, chk=None)
    for f in parts[2:]:
        if f == 'null':
            c['null'] = True
        elif f == 'uq':
            c['uq'] = True
        elif f.startswith('fk='):
            c['fk'] = f[3:]
        elif f.startswith('chk='):
            c['chk'] = f[4:].split('|')
    return c


def tables():
    out = []
    for t in T:
        cols = [parse_col(s) for s in t['cols']]
        out.append(dict(name=t['name'], group=t['group'], cols=cols, audit=t['audit'], idx=t['idx']))
    return out


def fk_list():
    res = []
    for t in tables():
        for c in t['cols']:
            if c['fk']:
                res.append((t['name'], c['name'], c['fk']))
    return res


# role -> permissions (shared by seed generator and config/permissions.ini)
PERMISSIONS = ['CUST_VIEW', 'CUST_EDIT', 'CUST_CREDIT', 'SUPP_VIEW', 'SUPP_EDIT', 'PROD_VIEW', 'PROD_EDIT', 'PRICE_EDIT',
               'STOCK_VIEW', 'STOCK_ADJUST', 'STOCK_TRANSFER', 'ORD_VIEW', 'ORD_EDIT', 'ORD_ALLOCATE', 'ORD_SHIP',
               'ORD_RETURN', 'PO_VIEW', 'PO_EDIT', 'PO_APPROVE', 'PO_RECEIVE', 'INV_VIEW', 'INV_POST', 'PAY_ENTER',
               'PAY_REVERSE', 'RPT_VIEW', 'RPT_EXPORT', 'ADMIN_REF', 'ADMIN_USER', 'AUDIT_VIEW', 'EDI_REVIEW',
               'JOB_ADMIN']

ROLES = [
    ('ORDER_CLERK', 'Order-entry clerk', ['CUST_VIEW', 'PROD_VIEW', 'STOCK_VIEW', 'ORD_VIEW', 'ORD_EDIT', 'INV_VIEW',
                                          'RPT_VIEW', 'EDI_REVIEW']),
    ('CUSTOMER_SERVICE', 'Customer-service representative', ['CUST_VIEW', 'CUST_EDIT', 'PROD_VIEW', 'STOCK_VIEW',
                                                              'ORD_VIEW', 'ORD_EDIT', 'ORD_RETURN', 'INV_VIEW',
                                                              'RPT_VIEW', 'EDI_REVIEW']),
    ('WAREHOUSE', 'Warehouse staff', ['PROD_VIEW', 'STOCK_VIEW', 'STOCK_ADJUST', 'STOCK_TRANSFER', 'ORD_VIEW',
                                      'ORD_ALLOCATE', 'ORD_SHIP', 'PO_VIEW', 'PO_RECEIVE', 'RPT_VIEW']),
    ('PURCHASING', 'Purchasing agent', ['SUPP_VIEW', 'SUPP_EDIT', 'PROD_VIEW', 'STOCK_VIEW', 'PO_VIEW', 'PO_EDIT',
                                        'PO_RECEIVE', 'RPT_VIEW', 'RPT_EXPORT']),
    ('CREDIT_CONTROL', 'Credit controller / receivables', ['CUST_VIEW', 'CUST_CREDIT', 'ORD_VIEW', 'INV_VIEW',
                                                            'INV_POST', 'PAY_ENTER', 'PAY_REVERSE', 'RPT_VIEW',
                                                            'RPT_EXPORT']),
    ('SALES_MANAGER', 'Sales manager', ['CUST_VIEW', 'CUST_EDIT', 'CUST_CREDIT', 'PROD_VIEW', 'PROD_EDIT',
                                        'PRICE_EDIT', 'STOCK_VIEW', 'ORD_VIEW', 'ORD_EDIT', 'ORD_ALLOCATE',
                                        'ORD_RETURN', 'PO_VIEW', 'PO_APPROVE', 'INV_VIEW', 'RPT_VIEW', 'RPT_EXPORT',
                                        'EDI_REVIEW']),
    ('AUDITOR', 'Auditor (read-only)', ['CUST_VIEW', 'SUPP_VIEW', 'PROD_VIEW', 'STOCK_VIEW', 'ORD_VIEW', 'PO_VIEW',
                                        'INV_VIEW', 'RPT_VIEW', 'RPT_EXPORT', 'AUDIT_VIEW']),
    ('SYSTEM_ADMIN', 'System administrator', list(PERMISSIONS)),
]
