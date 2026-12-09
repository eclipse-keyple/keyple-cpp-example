/* ****************************************************************************
 * Copyright (c) 2026 Calypso Networks Association https://calypsonet.org/    *
 *                                                                            *
 * See the NOTICE file(s) distributed with this work for additional           *
 * information regarding copyright ownership.                                 *
 *                                                                            *
 * This program and the accompanying materials are made available under the   *
 * terms of the Eclipse Distribution License 1.0 which is available at        *
 * https://www.eclipse.org/org/documents/edl-v10.php                          *
 *                                                                            *
 * SPDX-License-Identifier: BSD-3-Clause                                      *
 ******************************************************************************/

#include <chrono>
#include <cstdint>
#include <exception>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "keyple/card/calypso/CalypsoExtensionService.hpp"
#include "keyple/card/calypso/crypto/pki/CertificateType.hpp"
#include "keyple/card/calypso/crypto/pki/PkiExtensionService.hpp"
#include "keyple/core/service/Plugin.hpp"
#include "keyple/core/service/SmartCardService.hpp"
#include "keyple/core/service/SmartCardServiceProvider.hpp"
#include "keyple/core/util/HexUtil.hpp"
#include "keyple/core/util/cpp/Logger.hpp"
#include "keyple/core/util/cpp/LoggerFactory.hpp"
#include "keyple/core/util/cpp/exception/IllegalStateException.hpp"
#include "keyple/plugin/pcsc/PcscCardCommunicationProtocol.hpp"
#include "keyple/plugin/pcsc/PcscPluginFactoryBuilder.hpp"
#include "keyple/plugin/pcsc/PcscReader.hpp"
#include "keypop/calypso/card/CalypsoCardApiFactory.hpp"
#include "keypop/calypso/card/card/CalypsoCard.hpp"
#include "keypop/calypso/card/card/CalypsoCardSelectionExtension.hpp"
#include "keypop/calypso/card/transaction/AsymmetricCryptoSecuritySetting.hpp"
#include "keypop/calypso/card/transaction/SecurePkiModeTransactionManager.hpp"
#include "keypop/calypso/card/transaction/spi/AsymmetricCryptoCardTransactionManagerFactory.hpp"
#include "keypop/reader/CardReader.hpp"
#include "keypop/reader/ChannelControl.hpp"
#include "keypop/reader/ReaderApiFactory.hpp"
#include "keypop/reader/selection/CardSelectionManager.hpp"
#include "keypop/reader/selection/CardSelectionResult.hpp"
#include "keypop/reader/selection/IsoCardSelector.hpp"
#include "keypop/reader/selection/spi/SmartCard.hpp"

#include "../common/ConfigurationUtil.hpp"

using keyple::card::calypso::CalypsoExtensionService;
using keyple::card::calypso::crypto::pki::CertificateType;
using keyple::card::calypso::crypto::pki::PkiExtensionService;
using keyple::core::service::Plugin;
using keyple::core::service::SmartCardService;
using keyple::core::service::SmartCardServiceProvider;
using keyple::core::util::HexUtil;
using keyple::core::util::cpp::Logger;
using keyple::core::util::cpp::LoggerFactory;
using keyple::core::util::cpp::exception::IllegalStateException;
using keyple::plugin::pcsc::PcscCardCommunicationProtocol;
using keyple::plugin::pcsc::PcscPluginFactoryBuilder;
using keyple::plugin::pcsc::PcscReader;
using keypop::calypso::card::CalypsoCardApiFactory;
using keypop::calypso::card::card::CalypsoCard;
using keypop::calypso::card::card::CalypsoCardSelectionExtension;
using keypop::calypso::card::transaction::AsymmetricCryptoSecuritySetting;
using keypop::calypso::card::transaction::SecurePkiModeTransactionManager;
using keypop::calypso::card::transaction::spi::
    AsymmetricCryptoCardTransactionManagerFactory;
using keypop::reader::CardReader;
using keypop::reader::ChannelControl;
using keypop::reader::ReaderApiFactory;
using keypop::reader::selection::CardSelectionManager;
using keypop::reader::selection::CardSelectionResult;
using keypop::reader::selection::IsoCardSelector;
using keypop::reader::selection::spi::SmartCard;

/**
 * Handles the process of a Calypso card in PKI Mode using the PC/SC plugin
 * and the Calypso Card Extension Service.
 *
 * <p>This class demonstrates how to operate the card and data strong
 * authentication using the PKI mode.
 *
 * <p>Each operation is logged for tracking and debugging purposes. In case of
 * an error during the card authentication process, an IllegalStateException
 * is thrown and logged to the console.
 */
class Main_PkiModeSession_Pcsc { };
static std::unique_ptr<Logger> logger
    = LoggerFactory::getLogger(typeid(Main_PkiModeSession_Pcsc));

static const std::string PCA_PUBLIC_KEY_REFERENCE
    = "0BA000000291A0000101B0010000000000000000000000000000000002";
static const std::string PCA_PUBLIC_KEY
    = "C2494557ECE5979A497424833489CCCACF4DEE3FD7576A99C3999D8F468174E7"
      "6F393D4E5C3802AC6C3CB192EB687F5505D24EBA01FFC60D5752CE6910D50B4A"
      "DAC8C93159165109C3901FCA383A9F6603D576390FD59899A10873936D3A369B"
      "3EB8403ADFF476547B039ACC7DCB3C1FAF4F954E29A8C2E2AED7721272AF5CDC"
      "0A3B2994715261A4364EC1256D00004E084914DC4727349D715C3848D7C54AD5"
      "8DB0F6907549FED51D564E3A853D44F071A852AB536356C7974B16FC03E1FFE9"
      "DEE7527FBADDA5BC1116156DBFA5C13F06ACBBCDCEE3F9F4564034A8AD20F407"
      "32B2AB414891D940ED96DA6DA6E98F766A1CDBC7FD0C17A708BD5F68B816AA47";

/*
 * CA certificate, can be injected into the security settings to avoid reading
 * it from the card (see initSecuritySetting()).
 */
static const std::string CA_CERTIFICATE
    = "90010BA000000291A0000101B00100000000000000000000000000000000020B"
      "A000000291A00100024001000000000000000000AEC8E0EA0000000020240222"
      "00000000090100000000FF00000000000000000000000000000000000000AE0E"
      "22FC13DA303EDEC0B02E89FC5BCDD1CED8123BAD3877C2C68BDB162C5C63DF6F"
      "A9BE454ADD615D42D1FD4372A87F0368F0F2603C6CB12CFE3583891D2DA71185"
      "FC9E3EB9894BD60447CA88200ED35E42AB08EC8606E0782D6005AEE9D282EE1B"
      "98510E39D747C5070E383E8519720CD79F123B584E3DB31E05A6348369347EF0"
      "D8C4E38A4553C26B518F235E4459534A990C680F596A19DF87C08F8124B8EA64"
      "E1245A38BA31A2D400B36CEC7E72C5EE4EDD4C3FA7D2C8BB2A631609C341EF91"
      "87FF80D21CF417EBE9328D07CA64F4AA40250B285559041BC64D24F5CCCC90B0"
      "6C8EFFF0C80BADAB4D2D2ABBD21241490805A27AF1B41A282D67D61885CBDD23"
      "F87271ABD1989C954B3146AE38AE2581DEFE8D48840F9075B9430CDD8ECB1916";

/** AID: Keyple test kit profile 1, Application 2 */
static const std::string AID = "A000000291FF9101";

/* File identifiers */
static const std::uint8_t SFI_CONTRACT_LIST = 0x1E;
static const std::uint8_t SFI_CONTRACTS = 0x09;
static const int RECORD_SIZE = 29;

/* The plugin used to manage the readers. */
static std::shared_ptr<Plugin> plugin;
/* The reader used to communicate with the card. */
static std::shared_ptr<CardReader> cardReader;
/* The factory used to create the selection manager and card selectors. */
static std::shared_ptr<ReaderApiFactory> readerApiFactory;
/*
 * The Calypso factory used to create the selection extension and transaction
 * managers.
 */
static std::shared_ptr<CalypsoCardApiFactory> calypsoCardApiFactory;
/* The security settings for the card transaction. */
static std::shared_ptr<AsymmetricCryptoSecuritySetting>
    asymmetricCryptoSecuritySetting;

/**
 * Initializes the Keyple service.
 *
 * <p>Gets an instance of the smart card service, registers the PC/SC plugin,
 * and prepares the reader API factory for use.
 */
static void
initKeypleService() {
    std::shared_ptr<SmartCardService> smartCardService(
        SmartCardServiceProvider::getService());
    plugin = smartCardService->registerPlugin(
        PcscPluginFactoryBuilder::builder()->build());
    readerApiFactory = smartCardService->getReaderApiFactory();
}

/**
 * Initializes the card reader with specific configurations.
 *
 * <p>Prepares the card reader using a predefined set of configurations,
 * including the card reader name regex, ISO protocol, and sharing mode.
 */
static void
initCardReader() {
    cardReader = ConfigurationUtil::getReader(
        plugin,
        ConfigurationUtil::CARD_READER_NAME_REGEX,
        true,
        PcscReader::IsoProtocol::T1,
        PcscReader::SharingMode::SHARED,
        PcscCardCommunicationProtocol::ISO_14443_4.getName(),
        ConfigurationUtil::ISO_CARD_PROTOCOL);
}

/**
 * Initializes the Calypso card extension service.
 */
static void
initCalypsoCardExtensionService() {
    std::shared_ptr<CalypsoExtensionService> calypsoExtensionService(
        CalypsoExtensionService::getInstance());
    SmartCardServiceProvider::getService()->checkCardExtension(
        calypsoExtensionService);
    calypsoCardApiFactory = calypsoExtensionService->getCalypsoCardApiFactory();
}

/**
 * Initializes the security settings for the transaction.
 *
 * <p>The PKI extension is set in test mode, as the certificates of the Keyple
 * test kit are test certificates.
 */
static void
initSecuritySetting() {
    std::shared_ptr<PkiExtensionService> pkiExtensionService(
        PkiExtensionService::getInstance());
    pkiExtensionService->setTestMode();

    std::shared_ptr<AsymmetricCryptoCardTransactionManagerFactory>
        transactionManagerFactory(
            pkiExtensionService
                ->createAsymmetricCryptoCardTransactionManagerFactory());

    asymmetricCryptoSecuritySetting
        = calypsoCardApiFactory->createAsymmetricCryptoSecuritySetting(
            transactionManagerFactory);

    asymmetricCryptoSecuritySetting
        ->addPcaCertificate(pkiExtensionService->createPcaCertificate(
            HexUtil::toByteArray(PCA_PUBLIC_KEY_REFERENCE),
            HexUtil::toByteArray(PCA_PUBLIC_KEY)))
        /*
         * Uncomment the following lines to inject the CA certificate into the
         * parameters and avoid reading it from the card.
         */
        // .addCaCertificate(pkiExtensionService->createCaCertificate(
        //     HexUtil::toByteArray(CA_CERTIFICATE)))
        .addCaCertificateParser(pkiExtensionService->createCaCertificateParser(
            CertificateType::CALYPSO_LEGACY))
        .addCardCertificateParser(
            pkiExtensionService->createCardCertificateParser(
                CertificateType::CALYPSO_LEGACY));
}

/**
 * Selects the Calypso card for the transaction based on the specified
 * Application Identifier (AID).
 *
 * <p>Creates a card selection manager, prepares the selection using the
 * provided AID, and processes the card selection scenario.
 *
 * @param reader The reader used to communicate with the card.
 * @param aid The Application Identifier (AID) used to select the application
 * on the card.
 * @return The selected Calypso card ready for the transaction.
 * @throw IllegalStateException if the selection of the application identified
 * by the provided AID fails.
 */
static std::shared_ptr<CalypsoCard>
selectCard(std::shared_ptr<CardReader> reader, const std::string& aid) {
    std::shared_ptr<CardSelectionManager> cardSelectionManager(
        readerApiFactory->createCardSelectionManager());
    std::shared_ptr<IsoCardSelector> cardSelector(
        readerApiFactory->createIsoCardSelector());
    cardSelector->filterByDfName(aid);

    std::unique_ptr<CalypsoCardSelectionExtension>
        calypsoCardSelectionExtension(
            calypsoCardApiFactory->createCalypsoCardSelectionExtension());
    calypsoCardSelectionExtension->acceptInvalidatedCard();
    cardSelectionManager->prepareSelection(
        cardSelector, std::move(calypsoCardSelectionExtension));

    const std::shared_ptr<CardSelectionResult> selectionResult(
        cardSelectionManager->processCardSelectionScenario(reader));

    if (selectionResult->getActiveSmartCard() == nullptr) {
        throw IllegalStateException(
            "The selection of the application '" + aid + "' failed.");
    }

    const std::shared_ptr<SmartCard> card(
        selectionResult->getActiveSmartCard());

    return std::dynamic_pointer_cast<CalypsoCard>(card);
}

/**
 * Operates the transaction.
 *
 * <p>Specifying expected response lengths in read commands serves as a
 * protective measure for legacy cards.
 */
static void
processTransaction(
    SecurePkiModeTransactionManager& cardTransaction,
    const ChannelControl channelControl) {
    cardTransaction
        // .prepareGetData(GetDataTag::CA_CERTIFICATE)
        .prepareOpenSecureSession()
        .prepareReadRecords(SFI_CONTRACT_LIST, 1, 1, RECORD_SIZE)
        .prepareReadRecords(SFI_CONTRACTS, 1, 1, RECORD_SIZE)
        .prepareCloseSecureSession()
        .processCommands(channelControl);
}

static int
runExample() {
    Logger::setLoggerLevel(Logger::Level::logInfo);

    logger->info(
        "= UseCase Calypso #16: PKI Mode Session ==================\n");

    /* Initialize the context */
    initKeypleService();
    initCalypsoCardExtensionService();
    initCardReader();
    initSecuritySetting();

    /* Check the card presence */
    if (!cardReader->isCardPresent()) {
        throw IllegalStateException("No card is present in the reader.");
    }

    /* Select the card */
    std::shared_ptr<CalypsoCard> calypsoCard = selectCard(cardReader, AID);

    logger->info("= SmartCard = %\n", calypsoCard);

    if (!calypsoCard->isPkiModeSupported()) {
        throw IllegalStateException(
            "This Calypso card does not support the PKI mode.");
    }

    /* Performs file reads using the card transaction manager in PKI mode. */
    std::unique_ptr<SecurePkiModeTransactionManager> cardTransaction(
        calypsoCardApiFactory->createSecurePkiModeTransactionManager(
            cardReader, calypsoCard, asymmetricCryptoSecuritySetting));

    processTransaction(*cardTransaction, ChannelControl::KEEP_OPEN);

    /*
     * The transaction is done twice for performance measurement purpose
     * (avoids the "first load" effect).
     */
    logger->info(
        "============================== NEW TRANSACTION "
        "==============================\n");

    const auto timeStamp = std::chrono::steady_clock::now();

    calypsoCard = selectCard(cardReader, AID);

    cardTransaction
        = calypsoCardApiFactory->createSecurePkiModeTransactionManager(
            cardReader, calypsoCard, asymmetricCryptoSecuritySetting);

    processTransaction(*cardTransaction, ChannelControl::CLOSE_AFTER);

    const auto executionTime
        = std::chrono::duration_cast<std::chrono::milliseconds>(
              std::chrono::steady_clock::now() - timeStamp)
              .count();

    logger->info("Execution time: % ms\n", executionTime);

    logger->info(
        "The secure session has ended successfully, all read data have been "
        "authenticated.\n");

    logger->info("= #### End of the Calypso card processing.\n");

    return 0;
}

int
main() {
    try {
        return runExample();

    } catch (const std::exception& e) {
        logger->error("Example terminated on exception: %\n", e.what());
        return 1;
    }
}
